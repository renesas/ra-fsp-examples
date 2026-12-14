/***********************************************************************************************************************
 * File Name    : paud_example.c
 * Description  : USB peripheral audio (PAUD) example application: console output and event loop.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdio.h>
#include "console/uart_console.h"
#include "paud_ep.h"
#include "paud_example.h"

/* Private functions declarations */
static void paud_example_handle_error(fsp_err_t err, const char * p_err_str);
static const char * paud_example_failure_stage_name(paud_ep_failure_stage_t stage);
static int32_t paud_example_windows_volume_percent(uint32_t index, int32_t volume);
static void paud_example_print_notice(const paud_ep_info_t * p_info);

/***********************************************************************************************************************
 *  Function Name: paud_example_run
 *  Description  : Initializes the console and USB audio device, then reports USB events forever.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
void paud_example_run(void)
{
    fsp_err_t err = FSP_SUCCESS;
    fsp_pack_version_t version = {0};
    paud_ep_info_t info;
    char fsp_version[16];

    /* Initialize the UART console before any standard I/O */
    err = (fsp_err_t) uart_console_init();
    if (FSP_SUCCESS != err)
    {
        __asm("BKPT #0\n");
        return;
    }

    paud_ep_version_get(&version);
    (void) snprintf(fsp_version, sizeof(fsp_version), "%d.%d.%d", version.version_id_b.major,
                    version.version_id_b.minor, version.version_id_b.patch);
    printf(BANNER_INFO, EP_VERSION, fsp_version);
    printf(EP_INFO);

    /* Initialize audio control parameters */
    err = paud_ep_init();
    paud_example_handle_error(err, "paud_ep_init failed\r\n");

    printf("\r\nAudio control parameters initialized successfully\r\n");

    /* Open the USB peripheral */
    err = paud_ep_open();
    paud_example_handle_error(err, "paud_ep_open failed\r\n");

    printf("USB device opened successfully\r\n");
    printf("USB Audio Device is ready. Connect to host PC.\r\n\r\n");

    /* Main event processing loop */
    while (true)
    {
        err = paud_ep_event_get();
        paud_example_handle_error(err, "paud_ep_event_get failed\r\n");

        err = paud_ep_event_process(&info);
        paud_example_print_notice(&info);
        if (PAUD_EP_FAILURE_STAGE_NONE != info.failure_stage)
        {
            fprintf(stderr, "USB transfer %s: status=0x%x, requested=%u bytes\r\n",
                    paud_example_failure_stage_name(info.failure_stage),
                    (unsigned int) info.failure_status, (unsigned int) info.requested_size);
        }
        paud_example_handle_error(err, "paud_ep_event_process failed\r\n");
    }
}
/***********************************************************************************************************************
* End of function paud_example_run.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_example_handle_error
 *  Description  : Reports an application error, closes USB, and halts at a breakpoint.
 *  Arguments    : err            FSP error code.
 *                 p_err_str      Error message to print.
 *  Return Value : None.
 **********************************************************************************************************************/
static void paud_example_handle_error(fsp_err_t err, const char * p_err_str)
{
    if (FSP_SUCCESS != err)
    {
        fprintf(stderr, "%s", p_err_str);
        if (FSP_SUCCESS != paud_ep_close())
        {
            fprintf(stderr, "paud_ep_close failed\r\n");
        }
        fprintf(stderr, "Returned Error Code: 0x%x\r\n", (unsigned int) err);
        (void) uart_console_deinit();
        __asm("BKPT #0\n");
        while (true)
        {
            __NOP();
        }
    }
}
/***********************************************************************************************************************
* End of function paud_example_handle_error.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_example_failure_stage_name
 *  Description  : Returns the text label for a USB transfer failure stage.
 *  Arguments    : stage      Failed FSP transfer stage.
 *  Return Value : Stage label used by the console diagnostic.
 **********************************************************************************************************************/
static const char * paud_example_failure_stage_name(paud_ep_failure_stage_t stage)
{
    switch (stage)
    {
        case PAUD_EP_FAILURE_STAGE_SUBMIT_READ:
            return "submit-read";
        case PAUD_EP_FAILURE_STAGE_SUBMIT_WRITE:
            return "submit-write";
        case PAUD_EP_FAILURE_STAGE_READ_COMPLETE:
            return "read-complete";
        case PAUD_EP_FAILURE_STAGE_WRITE_COMPLETE:
            return "write-complete";
        case PAUD_EP_FAILURE_STAGE_EVENT_HANDLER:
        default:
            return "event-handler";
    }
}
/***********************************************************************************************************************
* End of function paud_example_failure_stage_name.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_example_windows_volume_percent
 *  Description  : Estimates the Windows Levels slider position from the received volume.
 *  Arguments    : index    Audio control index.
 *                 volume   Signed volume in 1/256 dB.
 *  Return Value : Estimated slider position in percent.
 **********************************************************************************************************************/
static int32_t paud_example_windows_volume_percent(uint32_t index, int32_t volume)
{
    /* Windows Levels 0/25/50/75/100: headphone -64/-20/-10/-4/0 dB, microphone -32/-9/0/9/32 dB. */
    static const int8_t db[2][5] = {{-64, -20, -10, -4, 0}, {-32, -9, 0, 9, 32}};
    const int8_t * curve = db[(0U == index) ? 0 : 1];

    if (volume <= ((int32_t) curve[0] * 256))
    {
        return 0;
    }
    for (int32_t i = 1; i < 5; i++)
    {
        int32_t upper = (int32_t) curve[i] * 256;
        if (volume <= upper)
        {
            int32_t lower = (int32_t) curve[i - 1] * 256;
            int32_t span = upper - lower;
            return ((i - 1) * 25) + (((volume - lower) * 25 + (span / 2)) / span);
        }
    }
    return 100;
}
/***********************************************************************************************************************
* End of function paud_example_windows_volume_percent.
**********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: paud_example_print_notice
 *  Description  : Prints the notice reported for one USB event.
 *  Arguments    : p_info         Notice reported by paud_ep_event_process.
 *  Return Value : None.
 **********************************************************************************************************************/
static void paud_example_print_notice(const paud_ep_info_t * p_info)
{
    switch (p_info->notice)
    {
        case PAUD_EP_NOTICE_CONFIGURED:
        {
            printf("\r\n***** USB Device Configured *****\r\n");
            printf("USB speed: %s, Audio Class %s\r\n",
                   (PAUD_EP_SPEED_HIGH == (paud_ep_speed_t) p_info->value) ? "High Speed" : "Full Speed",
                   (PAUD_EP_SPEED_HIGH == (paud_ep_speed_t) p_info->value) ? "2.0" : "1.0");
            printf("Device is ready for audio streaming\r\n\r\n");
            break;
        }

        case PAUD_EP_NOTICE_OUT_STREAM_START:
        {
            printf("\r\n***** Playback started (Headphones) *****\r\n");
            break;
        }

        case PAUD_EP_NOTICE_OUT_STREAM_STOP:
        {
            printf("\r\n***** Playback stopped (Headphones) *****\r\n");
            break;
        }

        case PAUD_EP_NOTICE_IN_STREAM_START:
        {
            printf("\r\n***** Recording started (Microphone) *****\r\n");
            break;
        }

        case PAUD_EP_NOTICE_IN_STREAM_STOP:
        {
            printf("\r\n***** Recording stopped (Microphone) *****\r\n");
            break;
        }

        case PAUD_EP_NOTICE_SUSPEND:
        {
            printf("\r\n[INFO] USB Suspended (low power mode)\r\n");
            break;
        }

        case PAUD_EP_NOTICE_RESUME:
        {
            printf("\r\n***** USB Device Resumed *****\r\n");
            break;
        }

        case PAUD_EP_NOTICE_DISCONNECT:
        {
            printf("\r\n***** USB Device Disconnected *****\r\n");
            printf("[INFO] Audio buffers cleared\r\n");
            break;
        }

        case PAUD_EP_NOTICE_VOLUME_SET:
        {
            int32_t percent = paud_example_windows_volume_percent(p_info->index, (int32_t) p_info->value);

            printf("%s volume set to: %d %%\r\n", (0U == p_info->index) ? "Headphone" : "Microphone",
                   (int) percent);
            break;
        }

        case PAUD_EP_NOTICE_MUTE_SET:
        {
            printf("%s\r\n", (0U != p_info->value) ? "Muted" : "Unmuted");
            break;
        }

        case PAUD_EP_NOTICE_CLOCK_SET:
        {
            printf("Clock Source [%u] sampling frequency set to: %u Hz\r\n", (unsigned int) p_info->index,
                   (unsigned int) p_info->value);
            break;
        }

        case PAUD_EP_NOTICE_SAMPLING_FREQ_SET:
        {
            printf("%s sampling frequency set to: %u Hz\r\n", (0U == p_info->index) ? "OUT" : "IN",
                   (unsigned int) p_info->value);
            break;
        }

        case PAUD_EP_NOTICE_EVENT_LOST:
        {
            fprintf(stderr, "USB event queue full, event dropped\r\n");
            break;
        }

        default:
        {
            /* No notice for this event */
            break;
        }
    }
}
/***********************************************************************************************************************
* End of function paud_example_print_notice.
**********************************************************************************************************************/
