/***********************************************************************************************************************
 * File Name    : paud_ep.h
 * Description  : Public interface for the reusable USB peripheral audio (PAUD) device module.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef PAUD_EP_H_
#define PAUD_EP_H_

#include <stdbool.h>
#include <stdint.h>
#include "hal_data.h"
#include "r_usb_basic.h"
#include "r_usb_basic_api.h"
#include "r_usb_basic_cfg.h"

/* Volume unit of the USB Audio class: signed 16-bit, 1/256 dB per step (UAC1 and UAC2 Volume Control) */
#define PAUD_VOLUME_UNITS_PER_DB        (256)
#define PAUD_VOLUME_DB(db)              ((int16_t)((db) * PAUD_VOLUME_UNITS_PER_DB))

/* Volume ranges shared by Audio 1.0 and 2.0. OUT stream (Headphone): -64 dB to 0 dB, 1 dB steps, default -20 dB.
 * IN stream (Microphone): -32 dB to +32 dB, 1 dB steps, default 0 dB (the middle of the range). */
#define PAUD_VOL_OUT_MIN                PAUD_VOLUME_DB(-64)
#define PAUD_VOL_OUT_MAX                PAUD_VOLUME_DB(0)
#define PAUD_VOL_OUT_RES                ((uint16_t)PAUD_VOLUME_UNITS_PER_DB)
#define PAUD_VOL_OUT_DEFAULT            PAUD_VOLUME_DB(-20)
#define PAUD_VOL_IN_MIN                 PAUD_VOLUME_DB(-32)
#define PAUD_VOL_IN_MAX                 PAUD_VOLUME_DB(32)
#define PAUD_VOL_IN_RES                 ((uint16_t)PAUD_VOLUME_UNITS_PER_DB)
#define PAUD_VOL_IN_DEFAULT             PAUD_VOLUME_DB(0)

/* Macros for Audio 1.0 Feature Unit IDs and Endpoints */
#define A10_FU_ID_0                     (5U)
#define A10_FU_ID_1                     (8U)
#define A10_EP_ADDR_OUT                 (0x02U)
#define A10_EP_ADDR_IN                  (0x81U)

/* Macros for Audio 1.0 Mute Control (0 = unmuted) */
#define A10_MUTE_0                      (0U)
#define A10_MUTE_1                      (0U)

/* Macros for Audio 1.0 Volume Control - OUT Stream */
#define A10_VOL_0                       PAUD_VOL_OUT_DEFAULT
#define A10_VOL_MIN_0                   PAUD_VOL_OUT_MIN
#define A10_VOL_MAX_0                   PAUD_VOL_OUT_MAX
#define A10_VOL_RES_0                   PAUD_VOL_OUT_RES

/* Macros for Audio 1.0 Volume Control - IN Stream */
#define A10_VOL_1                       PAUD_VOL_IN_DEFAULT
#define A10_VOL_MIN_1                   PAUD_VOL_IN_MIN
#define A10_VOL_MAX_1                   PAUD_VOL_IN_MAX
#define A10_VOL_RES_1                   PAUD_VOL_IN_RES

/* Macros for Audio 2.0 Clock Source and Feature Unit IDs */
#define A20_CS_ID                       (0x10U)
#define A20_SAMPLING_FREQUENCY          (44100U)
#define A20_FU_ID_0                     (5U)
#define A20_FU_ID_1                     (8U)
#define A20_MUTE                        (0U)

/* Macros for Audio 2.0 Volume Control - OUT Stream */
#define A20_VOL_MIN_0                   PAUD_VOL_OUT_MIN
#define A20_VOL_MAX_0                   PAUD_VOL_OUT_MAX
#define A20_SET_VOL_0                   PAUD_VOL_OUT_DEFAULT
#define A20_VOL_RES_0                   PAUD_VOL_OUT_RES

/* Macros for Audio 2.0 Volume Control - IN Stream */
#define A20_VOL_MIN_1                   PAUD_VOL_IN_MIN
#define A20_VOL_MAX_1                   PAUD_VOL_IN_MAX
#define A20_SET_VOL_1                   PAUD_VOL_IN_DEFAULT
#define A20_VOL_RES_1                   PAUD_VOL_IN_RES

/* Macros for Interface and Alternate Settings */
#define ISO_OUT_IF_NO                   (0x0001U)
#define ISO_IN_IF_NO                    (0x0002U)
#define ISO_IF_ALT_1                    (0x0001U)
#define ISO_IF_ALT_0                    (0x0000U)

/* Macros for Isochronous Endpoint Packet Sizes (wMaxPacketSize of the descriptors). An IN packet carries 44 or 45
 * audio frames (176 or 180 bytes) at 44.1 kHz, so it never exceeds ISO_IN_MAX_PACKET_SIZE. */
#define ISO_OUT_MAX_PACKET_SIZE         (192U)
#define ISO_IN_MAX_PACKET_SIZE          (200U)

/* Macros for Application Buffer Size */
#define USB_PAUD_AUDIO_BUFFER_SIZE      (1024U * 192U)

/* Event reported to the caller after one USB event is processed */
typedef enum e_paud_ep_notice
{
    PAUD_EP_NOTICE_NONE = 0,           // Nothing to report
    PAUD_EP_NOTICE_CONFIGURED,         // USB device configured by the host (value = paud_ep_speed_t)
    PAUD_EP_NOTICE_OUT_STREAM_START,   // Host started the OUT (recording) stream
    PAUD_EP_NOTICE_OUT_STREAM_STOP,    // Host stopped the OUT stream
    PAUD_EP_NOTICE_IN_STREAM_START,    // Host started the IN (playback) stream
    PAUD_EP_NOTICE_IN_STREAM_STOP,     // Host stopped the IN stream
    PAUD_EP_NOTICE_SUSPEND,            // USB bus suspended
    PAUD_EP_NOTICE_RESUME,             // USB bus resumed
    PAUD_EP_NOTICE_DISCONNECT,         // USB cable detached, audio buffers cleared
    PAUD_EP_NOTICE_VOLUME_SET,         // Host set a volume (index = control, value = signed volume in 1/256 dB, cast of int32_t, range_min/range_max = control range)
    PAUD_EP_NOTICE_MUTE_SET,           // Host set a mute (index = control, value = 1 when muted)
    PAUD_EP_NOTICE_CLOCK_SET,          // Audio 2.0 clock source frequency set (index = control, value = Hz)
    PAUD_EP_NOTICE_SAMPLING_FREQ_SET,  // Audio 1.0 endpoint sampling frequency set (index = control, value = Hz)
    PAUD_EP_NOTICE_EVENT_LOST          // RTOS only: a USB event was dropped because the queue was full
} paud_ep_notice_t;

/* USB speed of the connection. It selects the Audio class version: Full Speed = Audio 1.0, High Speed = Audio 2.0 */
typedef enum e_paud_ep_speed
{
    PAUD_EP_SPEED_FULL = 0,
    PAUD_EP_SPEED_HIGH
} paud_ep_speed_t;

/* Transfer stage reported to the caller when an operation returns a non-success status */
typedef enum e_paud_ep_failure_stage
{
    PAUD_EP_FAILURE_STAGE_NONE = 0,
    PAUD_EP_FAILURE_STAGE_EVENT_HANDLER,
    PAUD_EP_FAILURE_STAGE_SUBMIT_READ,
    PAUD_EP_FAILURE_STAGE_SUBMIT_WRITE,
    PAUD_EP_FAILURE_STAGE_READ_COMPLETE,
    PAUD_EP_FAILURE_STAGE_WRITE_COMPLETE
} paud_ep_failure_stage_t;


/* Result of processing one USB event */
typedef struct st_paud_ep_info
{
    paud_ep_notice_t         notice;         // Reported event
    uint32_t                 index;          // Audio control index (0 = OUT stream, 1 = IN stream)
    uint32_t                 value;          // Notice-specific value
    int32_t                  range_min;      // VOLUME_SET only: control minimum in 1/256 dB (0 otherwise)
    int32_t                  range_max;      // VOLUME_SET only: control maximum in 1/256 dB (0 otherwise)
    paud_ep_failure_stage_t  failure_stage;  // FSP transfer stage, or NONE
    fsp_err_t                failure_status; // FSP status returned by that operation
    uint32_t                 requested_size; // Requested transfer size in bytes
} paud_ep_info_t;

#if (BSP_CFG_RTOS == 2)
extern QueueHandle_t g_queue;
#endif

/* Public functions declarations */
void      paud_ep_version_get(fsp_pack_version_t * p_version);
fsp_err_t paud_ep_init(void);
fsp_err_t paud_ep_open(void);
fsp_err_t paud_ep_close(void);
fsp_err_t paud_ep_event_get(void);
fsp_err_t paud_ep_event_process(paud_ep_info_t * p_info);

#if (BSP_CFG_RTOS == 2)
void usb_apl_callback(usb_event_info_t * p_event_info, usb_hdl_t handler, usb_onoff_t state);
#endif

#endif /* PAUD_EP_H_ */
