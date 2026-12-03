/***********************************************************************************************************************
 * File Name    : pdm_example_app.c
 * Description  : Example application layer for the PDM EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - hal_entry.c calls a single function: pdm_example_app_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pdm_ep.h"
#include "vox_wake_up.h"
#include "audio_playback_dac.h"
#include "pdm_example_app.h"
#include "console/uart_console.h"

/* Private functions */
static void user_input(char * buf, int len);
static void pdm_error_print(pdm_error_t error);
static void handle_error(fsp_err_t err, const char * err_str);
#if (ENABLE_PLAYBACK == 1U)
static void audio_playback_operation(void);
#endif /* ENABLE_PLAYBACK */

/***********************************************************************************************************************
 * Function Name: pdm_example_app_run.
 * Description  : Single entry-point for the PDM example application.
 * Arguments    : None.
 * Return Value : None.
 **********************************************************************************************************************/
void pdm_example_app_run(void)
{
    fsp_pack_version_t version = {RESET_VALUE};
    fsp_err_t err = FSP_SUCCESS;
    pdm_error_t pdm_error = PDM_ERROR_NONE;
    uint8_t total_record_seconds = RESET_VALUE;
    char input_buff[UART_CONSOLE_RX_BUFFER_SIZE + 1U] = {NULL_CHAR};

    uint32_t status = uart_console_init();
    if (FSP_SUCCESS != status)
    {
        return;     /* UART failed to open - cannot print anything */
    }

    /* Get FSP version information */
    R_FSP_VersionGet(&version);

    /* Example project information printed on the terminal */
    printf(BANNER_INFO, EP_VERSION, version.version_id_b.major, version.version_id_b.minor, version.version_id_b.patch);
    printf(EP_INFO);
    uart_console_flush();

#if (ENABLE_PLAYBACK == 1U)
    /* Initialize the required modules to play back recorded audio */
    err = audio_playback_init();
    handle_error(err, "audio_playback_init failed");
#endif /* ENABLE_PLAYBACK */

    /* Initialize PDM module */
    err = pdm_open();
    handle_error(err, "pdm_open failed");

    while (true)
    {
        printf(TIME_RECORD, PDM_DURATION_MAX_IN_SEC);

        while (!uart_console_has_char())
        {
            /* Do nothing */
        }

        /* Get recorded time from user input */
        user_input(input_buff, (int)sizeof(input_buff));
        total_record_seconds = (uint8_t)atoi(input_buff);

        if ((PDM_DURATION_MAX_IN_SEC < total_record_seconds) || (RESET_VALUE >= total_record_seconds))
        {
            printf("\r\nInvalid input");
            continue;
        }

        /* Enable sound detection */
        err = pdm_sound_detection_enable();
        handle_error(err, "pdm_sound_detection_enable failed");

#if (ENABLE_VOX_WAKEUP == 1U)
        printf("\r\n\r\nMCU entered LPM SW standby mode.");
#endif /* ENABLE_VOX_WAKEUP */

        printf("\r\n\r\nWaiting for sound detection to begin recording...");

#if (ENABLE_VOX_WAKEUP == 1U)
        /* Make sure the messages are sent before the MCU enters LPM SW standby mode */
        uart_console_flush();

        /* Perform VOX wake up operation from LPM SW standby mode by sound detection */
        err = vox_wake_up_operation();
        handle_error(err, "vox_wake_up_operation failed");

        printf(CTRL_TEXT_BRIGHT_GREEN "\r\n\r\nMCU returned to normal mode after sound detection." CTRL_RESET);
#endif /* ENABLE_VOX_WAKEUP */

        /* Make sure the sound is detected before recording the audio */
        pdm_sound_detect_wait();

        /* Disable sound detection */
        err = pdm_sound_detection_disable();
        handle_error(err, "pdm_sound_detection_disable failed");

        printf("\r\n\r\nStart recording for %d seconds ...", total_record_seconds);

        /* Start recording data */
        err = pdm_record_start(total_record_seconds);
        handle_error(err, "pdm_record_start failed");

        /* Wait until the desired data is fully recorded */
        pdm_record_wait();

        /* Handle all occurred error events */
        err = pdm_error_check(&pdm_error);
        if (FSP_SUCCESS != err)
        {
            pdm_error_print(pdm_error);
        }
        handle_error(err, "pdm_error_check failed");

        printf("\r\n\r\nRecorded successfully");

        /* Stop recording */
        err = pdm_record_stop();
        handle_error(err, "pdm_record_stop failed");

#if (ENABLE_PLAYBACK == 1U)
        /* Perform playback operation */
        audio_playback_operation();
#endif /* ENABLE_PLAYBACK */
    }
}
/***********************************************************************************************************************
 * End of function pdm_example_app_run.
 **********************************************************************************************************************/

#if (ENABLE_PLAYBACK == 1U)
/***********************************************************************************************************************
 * Function Name: audio_playback_operation.
 * Description  : This function plays back the recorded audio according to the user selection until the user selects
 *                to record new audio.
 * Arguments    : None.
 * Return Value : None.
 **********************************************************************************************************************/
static void audio_playback_operation(void)
{
    fsp_err_t err = FSP_SUCCESS;
    bool b_replay = false;
    bool b_exit = false;
    char input_buff[UART_CONSOLE_RX_BUFFER_SIZE + 1U] = {NULL_CHAR};

    /* Convert to DAC data */
    convert_block_pcm_to_dac12(g_buf_size.samples, PLAYBACK_VOLUME_PERCENT);

    /* Play back menu options */
    printf("\r\n" EP_MENU);

    while (!b_exit)
    {
        if (uart_console_has_char())
        {
            user_input(input_buff, (int)sizeof(input_buff));

            /* Process audio according to user input */
            switch (atoi(input_buff))
            {
                case PLAY_AUDIO:
                {
                    /* Start playing audio */
                    err = audio_playback_start();
                    handle_error(err, "audio_playback_start failed");

                    printf("\r\n\r\nAudio replay started (loop mode)");
                    printf("\r\nPlaying recorded audio...\r\n");
                    break;
                }

                case STOP_AUDIO:
                {
                    /* Stop playing audio */
                    err = audio_playback_stop();
                    handle_error(err, "audio_playback_stop failed");

                    printf("\r\nAudio replay stopped\r\n");
                    printf(EP_MENU);
                    break;
                }

                case RECORD_NEW_AUDIO:
                {
                    /* Force stop playing audio before recording the new audio */
                    err = audio_playback_stop();
                    handle_error(err, "audio_playback_stop failed");

                    /* Break the playback operation loop */
                    b_exit = true;
                    break;
                }

                default:
                {
                    printf("\r\n\r\nInvalid input entered\r\n");
                    break;
                }
            }
        }

        /* Play continuous audio until the user selects audio stop */
        err = audio_playback_next(&b_replay);
        handle_error(err, "audio_playback_next failed");

        if (b_replay)
        {
            printf("\r\nAudio replaying...\r\n");
        }
    }
}
/***********************************************************************************************************************
 * End of function audio_playback_operation.
 **********************************************************************************************************************/
#endif /* ENABLE_PLAYBACK */

/***********************************************************************************************************************
 * Function Name: user_input.
 * Description  : This function reads a line of user input from stdin and removes trailing newline characters.
 * Arguments    : buf                       Pointer to buffer where the input string is stored.
 *                len                       Maximum number of characters to read (buffer size).
 * Return Value : None.
 **********************************************************************************************************************/
static void user_input(char * buf, int len)
{
    fgets(buf, len, stdin);
    buf[strcspn(buf, "\r\n")] = '\0';
}
/***********************************************************************************************************************
 * End of function user_input.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: pdm_error_print.
 * Description  : This function prints the message of each occurred PDM error.
 * Arguments    : error                     PDM errors that occurred.
 * Return Value : None.
 **********************************************************************************************************************/
static void pdm_error_print(pdm_error_t error)
{
    if (error & PDM_ERROR_BUFFER_OVERWRITE)
    {
        printf("\r\n\r\n[ERR]: Buffer overwrite. Decrease PDM clock output");
    }

    if (error & PDM_ERROR_SHORT_CIRCUIT)
    {
        printf("\r\n\r\n[ERR]: Short circuit detected on PDM_DATAn pin. Please check microphone connection");
    }

    if (error & PDM_ERROR_OVERVOLTAGE_LOWER)
    {
        printf("\r\n\r\n[ERR]: Low voltage. Verify microphone output and threshold settings");
    }

    if (error & PDM_ERROR_OVERVOLTAGE_UPPER)
    {
        printf("\r\n\r\n[ERR]: High voltage. Verify microphone output and threshold settings");
    }
}
/***********************************************************************************************************************
 * End of function pdm_error_print.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: handle_error.
 * Description  : This function handles an error by printing error message and code, de-initializing the related
 *                modules, and entering a trap state.
 * Arguments    : err                       Error code.
 *                err_str                   Error message.
 * Return Value : None.
 **********************************************************************************************************************/
static void handle_error(fsp_err_t err, const char * err_str)
{
    if (FSP_SUCCESS != err)
    {
        printf("\r\n\r\n[ERR]: %s", err_str);
        printf("\r\nReturned Error Code: 0x%x", (unsigned int)err);
        uart_console_flush();
        pdm_deinit();
#if (ENABLE_PLAYBACK == 1U)
        audio_playback_deinit();
#endif /* ENABLE_PLAYBACK */
#if (ENABLE_VOX_WAKEUP == 1U)
        vox_wake_up_deinit();
#endif /* ENABLE_VOX_WAKEUP */
        __BKPT(0);
    }
}
/***********************************************************************************************************************
 * End of function handle_error.
 **********************************************************************************************************************/
