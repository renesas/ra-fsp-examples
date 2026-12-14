/***********************************************************************************************************************
 * File Name    : paud_ep.c
 * Description  : Reusable USB peripheral audio (PAUD) device module: USB events, streaming and class requests.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <string.h>
#include "paud_ep.h"

/* Number of audio controls (OUT and IN streams) */
#define AUDIO_CONTROL_COUNT             (2U)

/* Control value sizes */
#define VOLUME_RANGE_SIZE               (8U)
#define SAMPLING_FREQ_RANGE_SIZE        (14U)

/* Macros for USB request processing */
#define BMREQUESTTYPEDIR                (0x0080U)
#define VALUE_FF00H                     (0xFF00U)
#define VALUE_FFH                       (0xFFU)

/* Macro for clock source unit */
#define USB_PAUD_CLOCK_SOURCE_UNIT      (0x1000U)

/* Macro for Range data structure */
#define RANGE_DATA_TOP2BYTES            (0x0001U)

/* Consecutive failed isochronous completions (no completed packet in between) after which the pipe is treated as
 * unusable. A host stream stop (alternate setting 1 -> 0) ends the pending transfer with one failure by design. */
#define PAUD_EP_MAX_CONSECUTIVE_FAILURES (8U)

/* Isochronous IN packets are sent once per 1 ms: a Full Speed frame, or 8 High Speed microframes (bInterval 4) */
#define PAUD_PACKETS_PER_SECOND         (1000U)

/* Audio frame size: 2 channels x 16 bit */
#define PAUD_FRAME_SIZE                 (4U)

/* Largest IN packet at the fixed sampling frequency: 45 frames of 44.1 kHz audio per 1 ms */
#define PAUD_IN_PACKET_BYTES_MAX        ((((A20_SAMPLING_FREQUENCY) + PAUD_PACKETS_PER_SECOND - 1U) / \
                                          PAUD_PACKETS_PER_SECOND) * PAUD_FRAME_SIZE)

/* Keep live loop-back delay short while preserving received audio for repeated playback */
#define PAUD_LOOPBACK_PREFILL           (4U * PAUD_IN_PACKET_BYTES_MAX)
#define PAUD_LOOPBACK_MAX_FILL          (32U * PAUD_IN_PACKET_BYTES_MAX)

/* A failed isochronous completion held until the next event shows whether the host just stopped the stream */
typedef struct st_paud_ep_held_failure
{
    bool                    held;
    paud_ep_failure_stage_t stage;
    fsp_err_t               status;
    uint32_t                size;
} paud_ep_held_failure_t;

/* Private global variables */
static usb_paud_audio_control_group_t s_audio_control_group;   /* Group of the control set selected by the USB speed */
static usb_paud_audio_control_t       s_audio10_control[AUDIO_CONTROL_COUNT];   /* Audio 1.0 (Full Speed) */
static usb_paud_audio_control_t       s_audio20_control[AUDIO_CONTROL_COUNT];   /* Audio 2.0 (High Speed) */
static paud_ep_speed_t                s_speed = PAUD_EP_SPEED_HIGH;

/* Loop-back FIFO: OUT audio is written at the end, IN packets are read from the start */
static uint8_t  s_loop_buf[USB_PAUD_AUDIO_BUFFER_SIZE] = {0};
static uint32_t s_loop_read_index;
static uint32_t s_loop_fill;
static uint32_t s_loop_cursor;
static bool     s_loop_primed;
static bool     s_out_streaming;

_Alignas(4) static uint8_t s_rcv_buf[ISO_OUT_MAX_PACKET_SIZE] = {0};
_Alignas(4) static uint8_t s_in_pkt[ISO_IN_MAX_PACKET_SIZE] = {0};
static uint32_t s_in_pkt_size;
static uint32_t s_in_rate_acc;
static bool     s_usb_connected = false;
static uint32_t s_out_failures;
static uint32_t s_in_failures;
static paud_ep_held_failure_t s_out_held;
static paud_ep_held_failure_t s_in_held;

#if (BSP_CFG_RTOS == 2)
static usb_event_info_t * s_p_event = NULL;
static volatile bool      s_event_lost = false;
#else
static usb_event_info_t   s_event_info;
static usb_event_info_t * s_p_event = &s_event_info;
#endif

/* Destination of the asynchronous clock SET_CUR transfer (Audio 2.0) */
static uint32_t s_pending_clock_frequency;
static bool     s_pending_clock_set;

/* Destination of the asynchronous volume and mute SET_CUR transfers: the value is validated and applied, and the
 * host is notified, only when the request completes. */
static int16_t s_pending_volume;
static uint8_t s_pending_mute;
static bool    s_pending_volume_set;
static bool    s_pending_mute_set;

/* The range of each volume control must be a whole number of steps and hold its default value */
#define PAUD_VOLUME_RANGE_VALID(min, max, res, def) \
    (((((int32_t)(max) - (int32_t)(min)) % (int32_t)(res)) == 0) && \
     ((((int32_t)(def) - (int32_t)(min)) % (int32_t)(res)) == 0) && \
     ((int32_t)(def) >= (int32_t)(min)) && ((int32_t)(def) <= (int32_t)(max)))
_Static_assert(PAUD_VOLUME_RANGE_VALID(PAUD_VOL_OUT_MIN, PAUD_VOL_OUT_MAX, PAUD_VOL_OUT_RES, PAUD_VOL_OUT_DEFAULT),
               "OUT volume range must be a multiple of its resolution and contain its default");
_Static_assert(PAUD_VOLUME_RANGE_VALID(PAUD_VOL_IN_MIN, PAUD_VOL_IN_MAX, PAUD_VOL_IN_RES, PAUD_VOL_IN_DEFAULT),
               "IN volume range must be a multiple of its resolution and contain its default");
_Static_assert(0U == (USB_PAUD_AUDIO_BUFFER_SIZE % PAUD_FRAME_SIZE), "The loop-back FIFO must hold whole frames");
_Static_assert(PAUD_IN_PACKET_BYTES_MAX <= ISO_IN_MAX_PACKET_SIZE, "An IN packet must fit the endpoint packet size");
_Static_assert((PAUD_LOOPBACK_PREFILL < PAUD_LOOPBACK_MAX_FILL) &&
               (PAUD_LOOPBACK_MAX_FILL < USB_PAUD_AUDIO_BUFFER_SIZE),
               "The loop-back prefill must be below the skip threshold, which must fit the FIFO");

/* Private functions declarations */
static void      paud_ep_notify(paud_ep_info_t * p_info, paud_ep_notice_t notice, uint32_t index, uint32_t value);
static uint32_t  paud_ep_request_size(uint16_t request_length, uint32_t object_size, uint32_t protocol_size);
static fsp_err_t paud_ep_stall_request(void);
static fsp_err_t paud_ep_submit_read(void);
static fsp_err_t paud_ep_submit_write(uint32_t size);
static void      paud_ep_control_init(void);
static int16_t   paud_ep_volume_snap(const usb_paud_audio_control_t * p_control, int16_t requested);
static void      paud_ep_control_apply_set(usb_event_info_t * p_event_info, paud_ep_info_t * p_info);
static void      paud_ep_reset_audio_buffer(void);
static void      paud_ep_held_set(paud_ep_held_failure_t * p_held, paud_ep_failure_stage_t stage,
                                  fsp_err_t status, uint32_t size);
static void      paud_ep_held_release(paud_ep_info_t * p_info, paud_ep_held_failure_t * p_held);
static void      paud_ep_loopback_write(const uint8_t * p_data, uint32_t size);
static uint32_t  paud_ep_in_packet_build(void);
static fsp_err_t paud_ep_speed_select(void);
static fsp_err_t paud_ep_class_request(usb_event_info_t * p_event_info);
static fsp_err_t paud_ep_read_complete(usb_event_info_t * p_event_info, paud_ep_info_t * p_info);
static fsp_err_t paud_ep_write_complete(usb_event_info_t * p_event_info, paud_ep_info_t * p_info);
static fsp_err_t paud_ep_request_complete(usb_event_info_t * p_event_info, paud_ep_info_t * p_info);
static fsp_err_t paud_ep_audio20_request(usb_event_info_t * p_event_info);
static void      paud_ep_audio20_apply_clock_set(usb_event_info_t * p_event_info, paud_ep_info_t * p_info);
static fsp_err_t paud_ep_audio10_request(usb_event_info_t * p_event_info);
static fsp_err_t paud_ep_audio10_request_out(usb_event_info_t * p_event_info);
static fsp_err_t paud_ep_audio10_request_in(usb_event_info_t * p_event_info);

/***********************************************************************************************************************
 *  Function Name: paud_ep_version_get
 *  Description  : Returns the FSP pack version.
 *  Arguments    : p_version   Destination for the FSP pack version.
 *  Return Value : None.
 **********************************************************************************************************************/
void paud_ep_version_get(fsp_pack_version_t * p_version)
{
    R_FSP_VersionGet(p_version);
}
/***********************************************************************************************************************
* End of function paud_ep_version_get.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_init
 *  Description  : Initializes the audio control parameters of both USB Audio classes (1.0 and 2.0).
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS    Audio control parameters initialized.
 **********************************************************************************************************************/
fsp_err_t paud_ep_init(void)
{
    paud_ep_control_init();
    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function paud_ep_init.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_open
 *  Description  : Opens the USB peripheral.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS    USB opened.
 *                 Any other error code apart from FSP_SUCCESS returned by R_USB_Open.
 **********************************************************************************************************************/
fsp_err_t paud_ep_open(void)
{
    /* Preserve the HS device revision while retaining the FS descriptor cache revision. */
    g_basic0.p_cfg->p_usb_reg->p_device[12] =
        (USB_SPEED_HS == g_basic0.p_cfg->usb_speed) ? 0x01U : 0x02U;
    return R_USB_Open(g_basic0.p_ctrl, g_basic0.p_cfg);
}
/***********************************************************************************************************************
* End of function paud_ep_open.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_close
 *  Description  : Closes the USB peripheral.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS    USB closed.
 *                 Any other error code apart from FSP_SUCCESS returned by R_USB_Close.
 **********************************************************************************************************************/
fsp_err_t paud_ep_close(void)
{
    return R_USB_Close(g_basic0.p_ctrl);
}
/***********************************************************************************************************************
* End of function paud_ep_close.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_event_get
 *  Description  : Obtains the next USB event (bare-metal: polls the USB stack; RTOS: waits on the event queue).
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS    Event obtained, or no event pending (bare-metal).
 *                 Any other error code apart from FSP_SUCCESS.
 **********************************************************************************************************************/
fsp_err_t paud_ep_event_get(void)
{
#if (BSP_CFG_RTOS == 2)
    if (pdTRUE != xQueueReceive(g_queue, &s_p_event, portMAX_DELAY))
    {
        return FSP_ERR_ABORTED;
    }

    return FSP_SUCCESS;
#else
    return R_USB_EventGet(&s_event_info, &s_event_info.event);
#endif
}
/***********************************************************************************************************************
* End of function paud_ep_event_get.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_event_process
 *  Description  : Processes the USB event obtained by paud_ep_event_get and reports what the caller may display.
 *  Arguments    : p_info      Receives the notice for this event.
 *  Return Value : FSP_SUCCESS    Event handled successfully.
 *                 Any other error code apart from FSP_SUCCESS returned by the event handler or USB API.
 **********************************************************************************************************************/
fsp_err_t paud_ep_event_process(paud_ep_info_t * p_info)
{
    fsp_err_t err = FSP_SUCCESS;

    p_info->notice         = PAUD_EP_NOTICE_NONE;
    p_info->index          = 0U;
    p_info->value          = 0U;
    p_info->range_min      = 0;
    p_info->range_max      = 0;
    p_info->failure_stage  = PAUD_EP_FAILURE_STAGE_NONE;
    p_info->failure_status = FSP_SUCCESS;
    p_info->requested_size = 0U;

    switch (s_p_event->event)
    {
        case USB_STATUS_CONFIGURED:
        {
            err = paud_ep_speed_select();
            s_usb_connected = true;
            paud_ep_notify(p_info, PAUD_EP_NOTICE_CONFIGURED, 0U, (uint32_t) s_speed);
            break;
        }

        case USB_STATUS_READ_COMPLETE:
        {
            err = paud_ep_read_complete(s_p_event, p_info);
            break;
        }

        case USB_STATUS_WRITE_COMPLETE:
        {
            err = paud_ep_write_complete(s_p_event, p_info);
            break;
        }

        case USB_STATUS_REQUEST:
        {
            err = paud_ep_class_request(s_p_event);
            break;
        }

        case USB_STATUS_REQUEST_COMPLETE:
        {
            err = paud_ep_request_complete(s_p_event, p_info);
            break;
        }

        case USB_STATUS_DETACH:
        {
            s_usb_connected = false;
            paud_ep_reset_audio_buffer();
            paud_ep_notify(p_info, PAUD_EP_NOTICE_DISCONNECT, 0U, 0U);
            break;
        }

        case USB_STATUS_SUSPEND:
        {
            s_usb_connected = false;
            paud_ep_notify(p_info, PAUD_EP_NOTICE_SUSPEND, 0U, 0U);
            break;
        }

        case USB_STATUS_RESUME:
        {
            s_usb_connected = true;
            paud_ep_notify(p_info, PAUD_EP_NOTICE_RESUME, 0U, 0U);
            break;
        }

        default:
        {
            /* Unknown event - do nothing */
            break;
        }
    }


#if (BSP_CFG_RTOS == 2)
    /* Report a dropped event when this event has nothing else to report */
    if (s_event_lost && (PAUD_EP_NOTICE_NONE == p_info->notice))
    {
        s_event_lost = false;
        paud_ep_notify(p_info, PAUD_EP_NOTICE_EVENT_LOST, 0U, 0U);
    }
#endif

    if ((FSP_SUCCESS != err) && (PAUD_EP_FAILURE_STAGE_NONE == p_info->failure_stage))
    {
        p_info->failure_stage  = PAUD_EP_FAILURE_STAGE_EVENT_HANDLER;
        p_info->failure_status = err;
    }

    return err;
}
/***********************************************************************************************************************
* End of function paud_ep_event_process.
**********************************************************************************************************************/

#if (BSP_CFG_RTOS == 2)
/***********************************************************************************************************************
 *  Function Name: usb_apl_callback
 *  Description  : Queues USB events for the FreeRTOS application task.
 *  Arguments    : p_event_info   USB event information.
 *                 handler        USB handler, unused.
 *                 state          USB state, unused.
 *  Return Value : None.
 **********************************************************************************************************************/
void usb_apl_callback(usb_event_info_t * p_event_info, usb_hdl_t handler, usb_onoff_t state)
{
    FSP_PARAMETER_NOT_USED(handler);
    FSP_PARAMETER_NOT_USED(state);

    if (pdTRUE != xQueueSend(g_queue, (const void *)&p_event_info, (TickType_t) 0))
    {
        s_event_lost = true;
    }
}
/***********************************************************************************************************************
* End of function usb_apl_callback.
**********************************************************************************************************************/
#endif

/***********************************************************************************************************************
 *  Function Name: paud_ep_notify
 *  Description  : Records the notice reported to the caller.
 *  Arguments    : p_info      Notice destination.
 *                 notice      Notice identifier.
 *                 index       Audio control index.
 *                 value       Notice-specific value.
 *  Return Value : None.
 **********************************************************************************************************************/
static void paud_ep_notify(paud_ep_info_t * p_info, paud_ep_notice_t notice, uint32_t index, uint32_t value)
{
    p_info->notice = notice;
    p_info->index  = index;
    p_info->value  = value;
}
/***********************************************************************************************************************
* End of function paud_ep_notify.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_request_size
 *  Description  : Bounds a control transfer by the request, destination and protocol sizes.
 *  Arguments    : request_length   Length requested by the host.
 *                 object_size      Size of the device-side object.
 *                 protocol_size    Size defined by the audio class protocol.
 *  Return Value : Number of bytes to transfer.
 **********************************************************************************************************************/
static uint32_t paud_ep_request_size(uint16_t request_length, uint32_t object_size, uint32_t protocol_size)
{
    uint32_t size = (request_length < object_size) ? request_length : object_size;
    return (size < protocol_size) ? size : protocol_size;
}
/***********************************************************************************************************************
* End of function paud_ep_request_size.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_stall_request
 *  Description  : Stalls the current control request.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS    Request stalled.
 *                 Any other error code apart from FSP_SUCCESS returned by R_USB_PeriControlStatusSet.
 **********************************************************************************************************************/
static fsp_err_t paud_ep_stall_request(void)
{
    return R_USB_PeriControlStatusSet(g_basic0.p_ctrl, USB_SETUP_STATUS_STALL);
}
/***********************************************************************************************************************
* End of function paud_ep_stall_request.
**********************************************************************************************************************/

/* Only a controller transition explains a failed submission as a suspended or detached stream. */
static fsp_err_t paud_ep_submit_result(fsp_err_t err)
{
    usb_info_t info;
    if ((FSP_ERR_USB_FAILED == err) &&
        (FSP_SUCCESS == R_USB_InfoGet(g_basic0.p_ctrl, &info, 0U)) &&
        ((USB_STATUS_SUSPEND == info.device_status) || (USB_STATUS_DETACH == info.device_status) ||
         (USB_STATUS_DEFAULT == info.device_status) || (USB_STATUS_ADDRESS == info.device_status)))
    {
        s_usb_connected = false;
        return FSP_SUCCESS;
    }
    return err;
}

static fsp_err_t paud_ep_submit_read(void)
{
    return paud_ep_submit_result(R_USB_Read(g_basic0.p_ctrl, s_rcv_buf, ISO_OUT_MAX_PACKET_SIZE, USB_CLASS_PAUD));
}

static fsp_err_t paud_ep_submit_write(uint32_t size)
{
    return paud_ep_submit_result(R_USB_Write(g_basic0.p_ctrl, s_in_pkt, size, USB_CLASS_PAUD));
}

/***********************************************************************************************************************
 *  Function Name: paud_ep_control_init
 *  Description  : Initializes the audio control structures of both USB Audio classes. The USB speed selects the set.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void paud_ep_control_init(void)
{
    /* Audio 2.0 control parameters (High Speed) - OUT stream (Recording from Host) */
    s_audio20_control[0].cs_id = A20_CS_ID;
    s_audio20_control[0].sam_freq = A20_SAMPLING_FREQUENCY;
    s_audio20_control[0].fu_id = A20_FU_ID_0;
    s_audio20_control[0].mute = A20_MUTE;
    s_audio20_control[0].volume_min = A20_VOL_MIN_0;
    s_audio20_control[0].volume_max = A20_VOL_MAX_0;
    s_audio20_control[0].volume = A20_SET_VOL_0;
    s_audio20_control[0].volume_res = A20_VOL_RES_0;

    /* Audio 2.0 control parameters (High Speed) - IN stream (Playback to Host) */
    s_audio20_control[1].cs_id = A20_CS_ID;
    s_audio20_control[1].sam_freq = A20_SAMPLING_FREQUENCY;
    s_audio20_control[1].fu_id = A20_FU_ID_1;
    s_audio20_control[1].mute = A20_MUTE;
    s_audio20_control[1].volume_min = A20_VOL_MIN_1;
    s_audio20_control[1].volume_max = A20_VOL_MAX_1;
    s_audio20_control[1].volume = A20_SET_VOL_1;
    s_audio20_control[1].volume_res = A20_VOL_RES_1;

    /* Audio 1.0 control parameters (Full Speed) - OUT stream (Recording from Host) */
    s_audio10_control[0].sam_freq = A20_SAMPLING_FREQUENCY;
    s_audio10_control[0].fu_id = A10_FU_ID_0;
    s_audio10_control[0].mute = A10_MUTE_0;
    s_audio10_control[0].volume = A10_VOL_0;
    s_audio10_control[0].volume_min = A10_VOL_MIN_0;
    s_audio10_control[0].volume_max = A10_VOL_MAX_0;
    s_audio10_control[0].volume_res = A10_VOL_RES_0;
    s_audio10_control[0].ep_addr = A10_EP_ADDR_OUT;

    /* Audio 1.0 control parameters (Full Speed) - IN stream (Playback to Host) */
    s_audio10_control[1].sam_freq = A20_SAMPLING_FREQUENCY;
    s_audio10_control[1].fu_id = A10_FU_ID_1;
    s_audio10_control[1].mute = A10_MUTE_1;
    s_audio10_control[1].volume = A10_VOL_1;
    s_audio10_control[1].volume_min = A10_VOL_MIN_1;
    s_audio10_control[1].volume_max = A10_VOL_MAX_1;
    s_audio10_control[1].volume_res = A10_VOL_RES_1;
    s_audio10_control[1].ep_addr = A10_EP_ADDR_IN;

    /* Audio 2.0 is active until the USB speed is read when the device is configured */
    s_speed = PAUD_EP_SPEED_HIGH;
    s_audio_control_group.controls_nb = AUDIO_CONTROL_COUNT;
    s_audio_control_group.p_controls = &s_audio20_control[0];
}
/***********************************************************************************************************************
* End of function paud_ep_control_init.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_volume_snap
 *  Description  : Limits a host volume value to the control range and rounds it to the nearest resolution step.
 *  Arguments    : p_control   Control that holds the range (minimum, maximum and resolution, in 1/256 dB).
 *                 requested   Volume requested by the host, in 1/256 dB.
 *  Return Value : The volume to store, in 1/256 dB, inside [minimum, maximum] on the resolution grid.
 **********************************************************************************************************************/
static int16_t paud_ep_volume_snap(const usb_paud_audio_control_t * p_control, int16_t requested)
{
    int32_t minimum    = p_control->volume_min;
    int32_t maximum    = p_control->volume_max;
    int32_t resolution = (int32_t)p_control->volume_res;
    int32_t value      = requested;

    if (value < minimum)
    {
        value = minimum;
    }
    if (value > maximum)
    {
        value = maximum;
    }

    /* The grid starts at the minimum and ends at the maximum (checked at compile time), so rounding stays in range */
    value = minimum + ((((value - minimum) + (resolution / 2)) / resolution) * resolution);

    return (int16_t)value;
}
/***********************************************************************************************************************
* End of function paud_ep_volume_snap.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_control_apply_set
 *  Description  : Stores a completed volume or mute SET_CUR value and reports it. The volume is limited to the
 *                 control range first, so a later GET_CUR returns the stored (valid) value.
 *  Arguments    : p_event_info   USB request completion information.
 *                 p_info         Receives the notice for this event.
 *  Return Value : None.
 **********************************************************************************************************************/
static void paud_ep_control_apply_set(usb_event_info_t * p_event_info, paud_ep_info_t * p_info)
{
    uint32_t i;
    uint32_t unit_id = (uint32_t)(p_event_info->setup.request_index & VALUE_FF00H) >> 8;
    bool     apply_volume = s_pending_volume_set &&
                            (USB_PAUD_VOLUME_CONTROL == p_event_info->setup.request_value);
    bool     apply_mute   = s_pending_mute_set &&
                            (USB_PAUD_MUTE_CONTROL == p_event_info->setup.request_value);

    if ((USB_HOST_TO_DEV != (BMREQUESTTYPEDIR & p_event_info->setup.request_type)) ||
        (USB_PAUD_CUR != (p_event_info->setup.request_type & USB_BREQUEST)) ||
        (0U != (USB_ENDPOINT & p_event_info->setup.request_type)) ||
        (!apply_volume && !apply_mute))
    {
        return;
    }

    s_pending_volume_set = s_pending_volume_set && !apply_volume;
    s_pending_mute_set   = s_pending_mute_set && !apply_mute;
    if (USB_SETUP_STATUS_ACK != p_event_info->status)
    {
        return;
    }

    for (i = 0U; i < s_audio_control_group.controls_nb; i++)
    {
        if (unit_id != s_audio_control_group.p_controls[i].fu_id)
        {
            continue;
        }

        if (apply_volume)
        {
            s_audio_control_group.p_controls[i].volume =
                paud_ep_volume_snap(&s_audio_control_group.p_controls[i], s_pending_volume);
            paud_ep_notify(p_info, PAUD_EP_NOTICE_VOLUME_SET, i,
                           (uint32_t)(int32_t)s_audio_control_group.p_controls[i].volume);
            p_info->range_min = s_audio_control_group.p_controls[i].volume_min;
            p_info->range_max = s_audio_control_group.p_controls[i].volume_max;
        }
        else
        {
            s_audio_control_group.p_controls[i].mute = (0U != s_pending_mute) ? 1U : 0U;
            paud_ep_notify(p_info, PAUD_EP_NOTICE_MUTE_SET, i, s_audio_control_group.p_controls[i].mute);
        }
        return;
    }
}
/***********************************************************************************************************************
* End of function paud_ep_control_apply_set.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_reset_audio_buffer
 *  Description  : Empties the loop-back FIFO and drops any held transfer failure.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void paud_ep_reset_audio_buffer(void)
{
    s_loop_read_index = 0U;
    s_loop_cursor     = 0U;
    s_loop_fill       = 0U;
    s_loop_primed     = false;
    s_out_streaming   = false;
    s_out_held.held   = false;
    s_in_held.held    = false;
    s_out_failures    = 0U;
    s_in_failures     = 0U;
    s_in_rate_acc     = 0U;
    s_pending_clock_set  = false;
    s_pending_volume_set = false;
    s_pending_mute_set   = false;
}
/***********************************************************************************************************************
* End of function paud_ep_reset_audio_buffer.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_held_set
 *  Description  : Holds a failed isochronous completion. The host stream stop (alternate setting 1 -> 0) ends the
 *                 pending transfer with a failure before the SET_INTERFACE request completes, so the failure cannot
 *                 be judged when it arrives.
 *  Arguments    : p_held   Held failure of the stream.
 *                 stage    Transfer stage of the failure.
 *                 status   FSP status of the failed completion.
 *                 size     Requested transfer size in bytes.
 *  Return Value : None.
 **********************************************************************************************************************/
static void paud_ep_held_set(paud_ep_held_failure_t * p_held, paud_ep_failure_stage_t stage,
                             fsp_err_t status, uint32_t size)
{
    p_held->held   = true;
    p_held->stage  = stage;
    p_held->status = status;
    p_held->size   = size;
}
/***********************************************************************************************************************
* End of function paud_ep_held_set.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_held_release
 *  Description  : Reports a held failure. It is called on the next completion of the same stream, which means no
 *                 stream stop followed the failure, so it was a real transfer failure.
 *  Arguments    : p_info   Receives the failure for this event.
 *                 p_held   Held failure of the stream.
 *  Return Value : None.
 **********************************************************************************************************************/
static void paud_ep_held_release(paud_ep_info_t * p_info, paud_ep_held_failure_t * p_held)
{
    if (p_held->held)
    {
        p_held->held           = false;
        p_info->failure_stage  = p_held->stage;
        p_info->failure_status = p_held->status;
        p_info->requested_size = p_held->size;
    }
}
/***********************************************************************************************************************
* End of function paud_ep_held_release.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_loopback_write
 *  Description  : Appends received OUT audio to the loop-back FIFO. When nobody records, the oldest audio is dropped.
 *  Arguments    : p_data   Received audio data.
 *                 size     Size of the data in bytes.
 *  Return Value : None.
 **********************************************************************************************************************/
static void paud_ep_loopback_write(const uint8_t * p_data, uint32_t size)
{
    uint32_t write_index;
    uint32_t first;

    /* Keep whole frames so that both channels stay aligned */
    size -= size % PAUD_FRAME_SIZE;

    if (USB_PAUD_AUDIO_BUFFER_SIZE < (s_loop_fill + size))
    {
        uint32_t drop = (s_loop_fill + size) - USB_PAUD_AUDIO_BUFFER_SIZE;

        s_loop_read_index = (s_loop_read_index + drop) % USB_PAUD_AUDIO_BUFFER_SIZE;
        s_loop_cursor = (s_loop_cursor > drop) ? (s_loop_cursor - drop) : 0U;
        s_loop_fill      -= drop;
    }

    write_index = (s_loop_read_index + s_loop_fill) % USB_PAUD_AUDIO_BUFFER_SIZE;
    first       = ((USB_PAUD_AUDIO_BUFFER_SIZE - write_index) < size) ? (USB_PAUD_AUDIO_BUFFER_SIZE - write_index) : size;
    memcpy(&s_loop_buf[write_index], p_data, first);
    memcpy(&s_loop_buf[0], &p_data[first], size - first);
    s_loop_fill += size;
}
/***********************************************************************************************************************
* End of function paud_ep_loopback_write.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_in_packet_build
 *  Description  : Builds one 44/45-frame IN packet from received audio, repeating it after OUT streaming stops.
 *  Arguments    : None.
 *  Return Value : Packet size in bytes.
 **********************************************************************************************************************/
static uint32_t paud_ep_in_packet_build(void)
{
    uint32_t size;
    uint32_t written = 0U;

    s_in_rate_acc += A20_SAMPLING_FREQUENCY;
    size           = (s_in_rate_acc / PAUD_PACKETS_PER_SECOND) * PAUD_FRAME_SIZE;
    s_in_rate_acc %= PAUD_PACKETS_PER_SECOND;

    if (s_out_streaming && ((s_loop_fill - s_loop_cursor) > PAUD_LOOPBACK_MAX_FILL))
    {
        s_loop_cursor = s_loop_fill - PAUD_LOOPBACK_PREFILL;
    }

    if (!s_loop_primed &&
        ((s_out_streaming && ((s_loop_fill - s_loop_cursor) >= PAUD_LOOPBACK_PREFILL)) ||
         (!s_out_streaming && (0U != s_loop_fill))))
    {
        s_loop_primed = true;
    }

    while (s_loop_primed && (written < size))
    {
        uint32_t available = s_loop_fill - s_loop_cursor;
        uint32_t index;
        uint32_t count;

        if (0U == available)
        {
            if (s_out_streaming)
            {
                s_loop_primed = false;
                break;
            }
            s_loop_cursor = 0U;
            available = s_loop_fill;
        }

        index = (s_loop_read_index + s_loop_cursor) % USB_PAUD_AUDIO_BUFFER_SIZE;
        count = size - written;
        if (count > available)
        {
            count = available;
        }
        if (count > (USB_PAUD_AUDIO_BUFFER_SIZE - index))
        {
            count = USB_PAUD_AUDIO_BUFFER_SIZE - index;
        }
        memcpy(&s_in_pkt[written], &s_loop_buf[index], count);
        s_loop_cursor += count;
        written += count;
    }
    memset(&s_in_pkt[written], 0, size - written);

    s_in_pkt_size = size;
    return size;
}
/***********************************************************************************************************************
* End of function paud_ep_in_packet_build.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_speed_select
 *  Description  : Reads the USB speed of the connection and selects the Audio class version: High Speed uses
 *                 Audio 2.0, Full Speed uses Audio 1.0.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS    Speed read and control set selected.
 *                 Any other error code apart from FSP_SUCCESS returned by R_USB_InfoGet.
 **********************************************************************************************************************/
static fsp_err_t paud_ep_speed_select(void)
{
    usb_info_t usb_info;
    fsp_err_t  err = R_USB_InfoGet(g_basic0.p_ctrl, &usb_info, 0U);

    if (FSP_SUCCESS != err)
    {
        return err;
    }

    s_pending_clock_set  = false;
    s_pending_volume_set = false;
    s_pending_mute_set   = false;
    if (USB_SPEED_HS == usb_info.speed)
    {
        s_speed = PAUD_EP_SPEED_HIGH;
        s_audio_control_group.p_controls = &s_audio20_control[0];
    }
    else
    {
        s_speed = PAUD_EP_SPEED_FULL;
        s_audio_control_group.p_controls = &s_audio10_control[0];
    }

    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function paud_ep_speed_select.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_read_complete
 *  Description  : Loops received USB audio data back to the host and queues the next packet. A failed read is held
 *                 until the next event shows whether the host stopped the stream (expected, not reported).
 *  Arguments    : p_event_info   USB read completion information.
 *                 p_info         Receives the notice for this event.
 *  Return Value : FSP_SUCCESS    Read completed or one failed frame dropped and the next packet queued.
 *                 FSP_ERR_USB_FAILED  PAUD_EP_MAX_CONSECUTIVE_FAILURES reads failed in a row.
 *                 Any other error code apart from FSP_SUCCESS.
 **********************************************************************************************************************/
static fsp_err_t paud_ep_read_complete(usb_event_info_t * p_event_info, paud_ep_info_t * p_info)
{
    fsp_err_t err;
    bool      read_failed = ((FSP_SUCCESS != p_event_info->status) &&
                             (FSP_ERR_USB_SIZE_SHORT != p_event_info->status));
    if (!s_usb_connected)
    {
        return FSP_SUCCESS;
    }

    /* A failure held by the previous completion was not a stream stop: no SET_INTERFACE request followed it */
    paud_ep_held_release(p_info, &s_out_held);

    if (read_failed)
    {
        s_out_failures++;
        if (PAUD_EP_MAX_CONSECUTIVE_FAILURES <= s_out_failures)
        {
            p_info->failure_stage  = PAUD_EP_FAILURE_STAGE_READ_COMPLETE;
            p_info->failure_status = p_event_info->status;
            p_info->requested_size = ISO_OUT_MAX_PACKET_SIZE;
            return FSP_ERR_USB_FAILED;
        }

        paud_ep_held_set(&s_out_held, PAUD_EP_FAILURE_STAGE_READ_COMPLETE, p_event_info->status,
                         ISO_OUT_MAX_PACKET_SIZE);
    }
    else
    {
        s_out_failures = 0U;

        if (sizeof(s_rcv_buf) < p_event_info->data_size)
        {
            p_info->failure_stage  = PAUD_EP_FAILURE_STAGE_READ_COMPLETE;
            p_info->failure_status = FSP_ERR_INVALID_SIZE;
            p_info->requested_size = ISO_OUT_MAX_PACKET_SIZE;
            return FSP_ERR_INVALID_SIZE;
        }

        paud_ep_loopback_write(s_rcv_buf, p_event_info->data_size);
    }

    if (s_usb_connected)
    {
        err = paud_ep_submit_read();
        if (FSP_SUCCESS != err)
        {
            p_info->failure_stage  = PAUD_EP_FAILURE_STAGE_SUBMIT_READ;
            p_info->failure_status = err;
            p_info->requested_size = ISO_OUT_MAX_PACKET_SIZE;
            if (FSP_ERR_USB_BUSY == err)
            {
                return FSP_SUCCESS;
            }
        }
        return err;
    }

    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function paud_ep_read_complete.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_write_complete
 *  Description  : Queues the next USB audio packet after a completed write. A failed write is held until the next
 *                 event shows whether the host stopped the stream (expected, not reported).
 *  Arguments    : p_event_info   USB write completion information.
 *  Return Value : FSP_SUCCESS    Write completed or one failed frame dropped and the next packet queued.
 *                 FSP_ERR_USB_FAILED  PAUD_EP_MAX_CONSECUTIVE_FAILURES writes failed in a row.
 *                 Any other error code apart from FSP_SUCCESS.
 **********************************************************************************************************************/
static fsp_err_t paud_ep_write_complete(usb_event_info_t * p_event_info, paud_ep_info_t * p_info)
{
    fsp_err_t err;
    uint32_t  size;
    if (!s_usb_connected)
    {
        return FSP_SUCCESS;
    }

    /* A failure held by the previous completion was not a stream stop: no SET_INTERFACE request followed it */
    paud_ep_held_release(p_info, &s_in_held);

    if (FSP_SUCCESS != p_event_info->status)
    {
        s_in_failures++;
        if (PAUD_EP_MAX_CONSECUTIVE_FAILURES <= s_in_failures)
        {
            p_info->failure_stage  = PAUD_EP_FAILURE_STAGE_WRITE_COMPLETE;
            p_info->failure_status = p_event_info->status;
            p_info->requested_size = s_in_pkt_size;
            return FSP_ERR_USB_FAILED;
        }

        paud_ep_held_set(&s_in_held, PAUD_EP_FAILURE_STAGE_WRITE_COMPLETE, p_event_info->status, s_in_pkt_size);
    }
    else
    {
        s_in_failures = 0U;
    }

    if (s_usb_connected)
    {
        size = paud_ep_in_packet_build();
        err  = paud_ep_submit_write(size);
        if (FSP_SUCCESS != err)
        {
            p_info->failure_stage  = PAUD_EP_FAILURE_STAGE_SUBMIT_WRITE;
            p_info->failure_status = err;
            p_info->requested_size = size;
            if (FSP_ERR_USB_BUSY == err)
            {
                return FSP_SUCCESS;
            }
        }
        return err;
    }

    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function paud_ep_write_complete.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_class_request
 *  Description  : Dispatches the USB class request to its Audio class handler.
 *  Arguments    : p_event_info   USB request and transfer information.
 *  Return Value : FSP_SUCCESS    Request handled successfully.
 *                 Any other error code apart from FSP_SUCCESS returned by the USB control transfer API.
 **********************************************************************************************************************/
static fsp_err_t paud_ep_class_request(usb_event_info_t * p_event_info)
{
    if (PAUD_EP_SPEED_HIGH == s_speed)
    {
        return paud_ep_audio20_request(p_event_info);
    }

    return paud_ep_audio10_request(p_event_info);
}
/***********************************************************************************************************************
* End of function paud_ep_class_request.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_request_complete
 *  Description  : Applies completed control requests and starts or stops audio streaming for SET_INTERFACE.
 *  Arguments    : p_event_info   USB request and transfer information.
 *                 p_info         Receives the notice for this event.
 *  Return Value : FSP_SUCCESS    Request handled successfully.
 *                 Any other error code apart from FSP_SUCCESS returned by the USB transfer API.
 **********************************************************************************************************************/
static fsp_err_t paud_ep_request_complete(usb_event_info_t * p_event_info, paud_ep_info_t * p_info)
{
    fsp_err_t err = FSP_SUCCESS;
    uint32_t  size;

    if (PAUD_EP_SPEED_HIGH == s_speed)
    {
        paud_ep_audio20_apply_clock_set(p_event_info, p_info);
    }
    paud_ep_control_apply_set(p_event_info, p_info);
    if (USB_SETUP_STATUS_ACK != p_event_info->status)
    {
        return (fsp_err_t)p_event_info->status;
    }


    if (!(USB_HOST_TO_DEV & p_event_info->setup.request_type) &&
        !(USB_STANDARD & p_event_info->setup.request_type) &&
        (USB_SET_INTERFACE == (p_event_info->setup.request_type & USB_BREQUEST)))
    {
        if (ISO_OUT_IF_NO == p_event_info->setup.request_index)
        {
            /* Start or stop: the failure of the pending read that a stop causes is expected, so it is dropped */
            s_out_failures   = 0U;
            s_out_held.held  = false;
            s_out_streaming  = (ISO_IF_ALT_1 == p_event_info->setup.request_value);
            if (ISO_IF_ALT_1 == p_event_info->setup.request_value)
            {
                s_loop_read_index = 0U;
                s_loop_fill = 0U;
                s_loop_cursor = 0U;
                s_loop_primed = false;
                paud_ep_notify(p_info, PAUD_EP_NOTICE_OUT_STREAM_START, 0U, 0U);
                if (s_usb_connected)
                {
                    err = paud_ep_submit_read();
                    if (FSP_SUCCESS != err)
                    {
                        p_info->failure_stage  = PAUD_EP_FAILURE_STAGE_SUBMIT_READ;
                        p_info->failure_status = err;
                        p_info->requested_size = ISO_OUT_MAX_PACKET_SIZE;
                        if (FSP_ERR_USB_BUSY == err)
                        {
                            return FSP_SUCCESS;
                        }
                        return err;
                    }
                }
            }
            else if (ISO_IF_ALT_0 == p_event_info->setup.request_value)
            {
                paud_ep_notify(p_info, PAUD_EP_NOTICE_OUT_STREAM_STOP, 0U, 0U);
            }
        }

        if (ISO_IN_IF_NO == p_event_info->setup.request_index)
        {
            /* Start or stop: the failure of the pending write that a stop causes is expected, so it is dropped */
            s_in_failures   = 0U;
            s_in_held.held  = false;
            if (ISO_IF_ALT_1 == p_event_info->setup.request_value)
            {
                paud_ep_notify(p_info, PAUD_EP_NOTICE_IN_STREAM_START, 0U, 0U);
                s_in_rate_acc = 0U;
                s_loop_cursor = 0U;
                s_loop_primed = false;
                if (s_usb_connected)
                {
                    size = paud_ep_in_packet_build();
                    err  = paud_ep_submit_write(size);
                    if (FSP_SUCCESS != err)
                    {
                        p_info->failure_stage  = PAUD_EP_FAILURE_STAGE_SUBMIT_WRITE;
                        p_info->failure_status = err;
                        p_info->requested_size = size;
                        if (FSP_ERR_USB_BUSY == err)
                        {
                            return FSP_SUCCESS;
                        }
                        return err;
                    }
                }
            }
            else if (ISO_IF_ALT_0 == p_event_info->setup.request_value)
            {
                paud_ep_notify(p_info, PAUD_EP_NOTICE_IN_STREAM_STOP, 0U, 0U);
            }
        }
    }

    return err;
}
/***********************************************************************************************************************
* End of function paud_ep_request_complete.
**********************************************************************************************************************/


/***********************************************************************************************************************
 *  Function Name: paud_ep_audio20_request
 *  Description  : Processes an Audio 2.0 class request (clock, volume and mute SET/GET, volume and clock RANGE).
 *  Arguments    : p_event_info   USB request and transfer information.
 *  Return Value : FSP_SUCCESS    Request handled successfully.
 *                 Any other error code apart from FSP_SUCCESS returned by the USB control transfer API.
 **********************************************************************************************************************/
static fsp_err_t paud_ep_audio20_request(usb_event_info_t * p_event_info)
{
    fsp_err_t err;
    uint32_t i;
    uint32_t unit_id;
    uint32_t request_length = p_event_info->setup.request_length;
    static uint8_t volume_range[VOLUME_RANGE_SIZE];
    static uint8_t smpl_freq_range[SAMPLING_FREQ_RANGE_SIZE];

    if (USB_HOST_TO_DEV == (BMREQUESTTYPEDIR & p_event_info->setup.request_type))
    {
        if (USB_PAUD_CUR != (p_event_info->setup.request_type & USB_BREQUEST))
        {
            return paud_ep_stall_request();
        }

        unit_id = (uint32_t)(p_event_info->setup.request_index & VALUE_FF00H) >> 8;
        if ((USB_PAUD_CLOCK_FREQUENCY_CONTROL == p_event_info->setup.request_value) &&
            (USB_PAUD_CLOCK_SOURCE_UNIT == p_event_info->setup.request_index))
        {
            if (4U != request_length)
            {
                return paud_ep_stall_request();
            }

            /* The clock value is applied when the request completes */
            err = R_USB_PeriControlDataGet(g_basic0.p_ctrl, (uint8_t *)&s_pending_clock_frequency, 4U);
            if (FSP_SUCCESS != err)
            {
                return err;
            }
            s_pending_clock_set = true;
            return FSP_SUCCESS;
        }

        for (i = 0U; i < s_audio_control_group.controls_nb; i++)
        {
            if (unit_id != s_audio_control_group.p_controls[i].fu_id)
            {
                continue;
            }
            if (USB_PAUD_VOLUME_CONTROL == p_event_info->setup.request_value)
            {
                if (2U != request_length)
                {
                    return paud_ep_stall_request();
                }

                /* The volume is validated and stored when the request completes */
                err = R_USB_PeriControlDataGet(g_basic0.p_ctrl, (uint8_t *)&s_pending_volume, 2U);
                if (FSP_SUCCESS != err)
                {
                    return err;
                }
                s_pending_volume_set = true;
                return FSP_SUCCESS;
            }
            if (USB_PAUD_MUTE_CONTROL == p_event_info->setup.request_value)
            {
                if (1U != request_length)
                {
                    return paud_ep_stall_request();
                }

                /* The mute is stored when the request completes */
                err = R_USB_PeriControlDataGet(g_basic0.p_ctrl, (uint8_t *)&s_pending_mute, 1U);
                if (FSP_SUCCESS != err)
                {
                    return err;
                }
                s_pending_mute_set = true;
                return FSP_SUCCESS;
            }
        }
        return paud_ep_stall_request();
    }

    if (!(USB_DEV_TO_HOST & p_event_info->setup.request_type))
    {
        return paud_ep_stall_request();
    }

    unit_id = (uint32_t)(p_event_info->setup.request_index & VALUE_FF00H) >> 8;
    if (USB_PAUD_CUR == (p_event_info->setup.request_type & USB_BREQUEST))
    {
        for (i = 0U; i < s_audio_control_group.controls_nb; i++)
        {
            if ((USB_PAUD_CLOCK_FREQUENCY_CONTROL == p_event_info->setup.request_value) &&
                (USB_PAUD_CLOCK_SOURCE_UNIT == p_event_info->setup.request_index) &&
                (unit_id == s_audio_control_group.p_controls[i].cs_id))
            {
                uint32_t size = paud_ep_request_size((uint16_t)request_length,
                                                     sizeof(s_audio_control_group.p_controls[i].sam_freq), 4U);
                return R_USB_PeriControlDataSet(g_basic0.p_ctrl,
                                                (uint8_t *)&s_audio_control_group.p_controls[i].sam_freq, size);
            }
            if (unit_id != s_audio_control_group.p_controls[i].fu_id)
            {
                continue;
            }
            if (USB_PAUD_VOLUME_CONTROL == p_event_info->setup.request_value)
            {
                uint32_t size = paud_ep_request_size((uint16_t)request_length,
                                                     sizeof(s_audio_control_group.p_controls[i].volume), 2U);
                return R_USB_PeriControlDataSet(g_basic0.p_ctrl,
                                                (uint8_t *)&s_audio_control_group.p_controls[i].volume, size);
            }
            if (USB_PAUD_MUTE_CONTROL == p_event_info->setup.request_value)
            {
                uint32_t size = paud_ep_request_size((uint16_t)request_length,
                                                     sizeof(s_audio_control_group.p_controls[i].mute), 1U);
                return R_USB_PeriControlDataSet(g_basic0.p_ctrl,
                                                (uint8_t *)&s_audio_control_group.p_controls[i].mute, size);
            }
        }
        return FSP_SUCCESS;
    }

    if (USB_PAUD_RANGE != (p_event_info->setup.request_type & USB_BREQUEST))
    {
        return paud_ep_stall_request();
    }

    for (i = 0U; i < s_audio_control_group.controls_nb; i++)
    {
        if ((USB_PAUD_VOLUME_CONTROL == p_event_info->setup.request_value) &&
            (unit_id == s_audio_control_group.p_controls[i].fu_id))
        {
            uint16_t vol_min_u = (uint16_t)s_audio_control_group.p_controls[i].volume_min;
            uint16_t vol_max_u = (uint16_t)s_audio_control_group.p_controls[i].volume_max;
            uint16_t vol_res_u = (uint16_t)s_audio_control_group.p_controls[i].volume_res;
            volume_range[0] = (uint8_t)(RANGE_DATA_TOP2BYTES & VALUE_FFH);
            volume_range[1] = (uint8_t)((RANGE_DATA_TOP2BYTES >> 8) & VALUE_FFH);
            volume_range[2] = (uint8_t)(vol_min_u & 0xFFU);
            volume_range[3] = (uint8_t)(vol_min_u >> 8);
            volume_range[4] = (uint8_t)(vol_max_u & 0xFFU);
            volume_range[5] = (uint8_t)(vol_max_u >> 8);
            volume_range[6] = (uint8_t)(vol_res_u & 0xFFU);
            volume_range[7] = (uint8_t)(vol_res_u >> 8);
            uint32_t size = paud_ep_request_size((uint16_t)request_length, sizeof(volume_range),
                                                 VOLUME_RANGE_SIZE);
            return R_USB_PeriControlDataSet(g_basic0.p_ctrl, volume_range, size);
        }

        if ((USB_PAUD_CLOCK_FREQUENCY_CONTROL == p_event_info->setup.request_value) &&
            (USB_PAUD_CLOCK_SOURCE_UNIT == p_event_info->setup.request_index) &&
            (unit_id == s_audio_control_group.p_controls[i].cs_id))
        {
            uint32_t frequency = s_audio_control_group.p_controls[i].sam_freq;
            smpl_freq_range[0] = (uint8_t)(RANGE_DATA_TOP2BYTES & VALUE_FFH);
            smpl_freq_range[1] = (uint8_t)((RANGE_DATA_TOP2BYTES >> 8) & VALUE_FFH);
            smpl_freq_range[2] = (uint8_t)frequency;
            smpl_freq_range[3] = (uint8_t)(frequency >> 8);
            smpl_freq_range[4] = (uint8_t)(frequency >> 16);
            smpl_freq_range[5] = (uint8_t)(frequency >> 24);
            memcpy(&smpl_freq_range[6], &smpl_freq_range[2], 4U);
            memset(&smpl_freq_range[10], 0, 4U);
            uint32_t size = paud_ep_request_size((uint16_t)request_length, sizeof(smpl_freq_range),
                                                 SAMPLING_FREQ_RANGE_SIZE);
            return R_USB_PeriControlDataSet(g_basic0.p_ctrl, smpl_freq_range, size);
        }
    }

    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function paud_ep_audio20_request.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_audio20_apply_clock_set
 *  Description  : Applies the pending clock SET_CUR value after its successful completion.
 *  Arguments    : p_event_info   USB request completion information.
 *                 p_info         Receives the notice for this event.
 *  Return Value : None.
 **********************************************************************************************************************/
static void paud_ep_audio20_apply_clock_set(usb_event_info_t * p_event_info, paud_ep_info_t * p_info)
{
    uint32_t i;

    if (!s_pending_clock_set ||
        (USB_PAUD_CLOCK_FREQUENCY_CONTROL != p_event_info->setup.request_value) ||
        (USB_PAUD_CLOCK_SOURCE_UNIT != p_event_info->setup.request_index) ||
        (USB_PAUD_CUR != (p_event_info->setup.request_type & USB_BREQUEST)))
    {
        return;
    }

    s_pending_clock_set = false;
    if (USB_SETUP_STATUS_ACK != p_event_info->status)
    {
        return;
    }

    for (i = 0U; i < s_audio_control_group.controls_nb; i++)
    {
        if ((uint32_t)(p_event_info->setup.request_index >> 8) == s_audio_control_group.p_controls[i].cs_id)
        {
            /* Keep the fixed 44100 Hz rate when the host requests a clock update */
            if (0U == s_audio_control_group.p_controls[i].sam_freq)
            {
                s_audio_control_group.p_controls[i].sam_freq = s_pending_clock_frequency;
                paud_ep_notify(p_info, PAUD_EP_NOTICE_CLOCK_SET, i, s_pending_clock_frequency);
            }
        }
    }
}
/***********************************************************************************************************************
* End of function paud_ep_audio20_apply_clock_set.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_audio10_request
 *  Description  : Dispatches an Audio 1.0 class request by data direction.
 *  Arguments    : p_event_info   USB request and transfer information.
 *  Return Value : FSP_SUCCESS    Request handled successfully.
 *                 Any other error code apart from FSP_SUCCESS returned by the USB control transfer API.
 **********************************************************************************************************************/
static fsp_err_t paud_ep_audio10_request(usb_event_info_t * p_event_info)
{
    if (USB_HOST_TO_DEV == (BMREQUESTTYPEDIR & p_event_info->setup.request_type))
    {
        return paud_ep_audio10_request_out(p_event_info);
    }

    if (USB_DEV_TO_HOST & p_event_info->setup.request_type)
    {
        return paud_ep_audio10_request_in(p_event_info);
    }

    return paud_ep_stall_request();
}
/***********************************************************************************************************************
* End of function paud_ep_audio10_request.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_audio10_request_out
 *  Description  : Handles an Audio 1.0 class control request sent by the USB host (SET_CUR).
 *  Arguments    : p_event_info   USB request and transfer information.
 *  Return Value : FSP_SUCCESS    Request handled successfully.
 *                 Any other error code apart from FSP_SUCCESS returned by the USB control transfer API.
 **********************************************************************************************************************/
static fsp_err_t paud_ep_audio10_request_out(usb_event_info_t * p_event_info)
{
    fsp_err_t err;
    uint32_t i;
    uint32_t unit_id;
    uint16_t request_length = p_event_info->setup.request_length;

    if (USB_PAUD_SET_CUR != (p_event_info->setup.request_type & USB_BREQUEST))
    {
        return paud_ep_stall_request();
    }

    /* Only master Feature Unit controls on AudioControl interface 0 are supported. */
    if (((p_event_info->setup.request_type & 0x1FU) != 0x01U) ||
        (0U != (p_event_info->setup.request_index & 0x00FFU)))
    {
        return paud_ep_stall_request();
    }

    unit_id = (uint32_t)(p_event_info->setup.request_index & VALUE_FF00H) >> 8;
    for (i = 0U; i < s_audio_control_group.controls_nb; i++)
    {
        if (unit_id != s_audio_control_group.p_controls[i].fu_id)
        {
            continue;
        }
        if (USB_PAUD_MUTE_CONTROL == p_event_info->setup.request_value)
        {
            if (1U != request_length)
            {
                return paud_ep_stall_request();
            }

            /* The mute is stored when the request completes */
            err = R_USB_PeriControlDataGet(g_basic0.p_ctrl, (uint8_t *)&s_pending_mute, 1U);
            if (FSP_SUCCESS != err)
            {
                return err;
            }
            s_pending_mute_set = true;
            return FSP_SUCCESS;
        }
        if (USB_PAUD_VOLUME_CONTROL == p_event_info->setup.request_value)
        {
            if (2U != request_length)
            {
                return paud_ep_stall_request();
            }

            /* The volume is validated and stored when the request completes */
            err = R_USB_PeriControlDataGet(g_basic0.p_ctrl, (uint8_t *)&s_pending_volume, 2U);
            if (FSP_SUCCESS != err)
            {
                return err;
            }
            s_pending_volume_set = true;
            return FSP_SUCCESS;
        }
    }

    return paud_ep_stall_request();
}
/***********************************************************************************************************************
* End of function paud_ep_audio10_request_out.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_ep_audio10_request_in
 *  Description  : Handles an Audio 1.0 class control request sent to the USB host (GET_CUR/MIN/MAX/RES).
 *  Arguments    : p_event_info   USB request and transfer information.
 *  Return Value : FSP_SUCCESS    Request handled successfully.
 *                 Any other error code apart from FSP_SUCCESS returned by the USB control transfer API.
 **********************************************************************************************************************/
static fsp_err_t paud_ep_audio10_request_in(usb_event_info_t * p_event_info)
{
    uint32_t i;
    uint32_t unit_id;
    uint32_t size;
    uint16_t request_length = p_event_info->setup.request_length;

    if (((p_event_info->setup.request_type & 0x1FU) != 0x01U) ||
        (0U != (p_event_info->setup.request_index & 0x00FFU)))
    {
        return paud_ep_stall_request();
    }

    unit_id = (uint32_t)(p_event_info->setup.request_index & VALUE_FF00H) >> 8;
    for (i = 0U; i < s_audio_control_group.controls_nb; i++)
    {
        if (unit_id != s_audio_control_group.p_controls[i].fu_id)
        {
            continue;
        }

        if (USB_PAUD_GET_CUR == (p_event_info->setup.request_type & USB_BREQUEST))
        {
            if (USB_PAUD_MUTE_CONTROL == p_event_info->setup.request_value)
            {
                size = paud_ep_request_size(request_length, sizeof(s_audio_control_group.p_controls[i].mute), 1U);
                return R_USB_PeriControlDataSet(g_basic0.p_ctrl,
                                                (uint8_t *)&s_audio_control_group.p_controls[i].mute, size);
            }
            if (USB_PAUD_VOLUME_CONTROL == p_event_info->setup.request_value)
            {
                size = paud_ep_request_size(request_length, sizeof(s_audio_control_group.p_controls[i].volume), 2U);
                return R_USB_PeriControlDataSet(g_basic0.p_ctrl,
                                                (uint8_t *)&s_audio_control_group.p_controls[i].volume, size);
            }
        }
        else if (USB_PAUD_GET_MIN == (p_event_info->setup.request_type & USB_BREQUEST) &&
                 USB_PAUD_VOLUME_CONTROL == p_event_info->setup.request_value)
        {
            size = paud_ep_request_size(request_length, sizeof(s_audio_control_group.p_controls[i].volume_min), 2U);
            return R_USB_PeriControlDataSet(g_basic0.p_ctrl,
                                            (uint8_t *)&s_audio_control_group.p_controls[i].volume_min, size);
        }
        else if (USB_PAUD_GET_MAX == (p_event_info->setup.request_type & USB_BREQUEST) &&
                 USB_PAUD_VOLUME_CONTROL == p_event_info->setup.request_value)
        {
            size = paud_ep_request_size(request_length, sizeof(s_audio_control_group.p_controls[i].volume_max), 2U);
            return R_USB_PeriControlDataSet(g_basic0.p_ctrl,
                                            (uint8_t *)&s_audio_control_group.p_controls[i].volume_max, size);
        }
        else if (USB_PAUD_GET_RES == (p_event_info->setup.request_type & USB_BREQUEST) &&
                 USB_PAUD_VOLUME_CONTROL == p_event_info->setup.request_value)
        {
            size = paud_ep_request_size(request_length, sizeof(s_audio_control_group.p_controls[i].volume_res), 2U);
            return R_USB_PeriControlDataSet(g_basic0.p_ctrl,
                                            (uint8_t *)&s_audio_control_group.p_controls[i].volume_res, size);
        }
    }

    return paud_ep_stall_request();
}
/***********************************************************************************************************************
* End of function paud_ep_audio10_request_in.
**********************************************************************************************************************/
