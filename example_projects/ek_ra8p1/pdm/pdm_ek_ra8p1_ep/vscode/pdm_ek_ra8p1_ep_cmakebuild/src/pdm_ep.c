/***********************************************************************************************************************
 * File Name    : pdm_ep.c
 * Description  : Contains data structures and functions used in pdm_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2025 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "pdm_ep.h"

/* Private function */
static pdm_buf_size_t pdm_calc_buffer_from_seconds(uint8_t seconds);

/* Global variables */
int32_t g_pcm32_buffer[ONE_SEC_FRAME_SAMPLE * 2] = {0};
int32_t g_record_buffer[RECORD_BUFFER_SAMPLE] BSP_PLACE_IN_SECTION (BSP_UNINIT_SECTION_PREFIX ".sdram") = {0};
pdm_buf_size_t g_buf_size = {RESET_VALUE, RESET_VALUE};
uint8_t g_pcm_bits = RESET_VALUE;
uint8_t g_recorded_seconds = RESET_VALUE;

/* Private variables */
static volatile bool s_b_stop_receive_data = false;
static volatile bool s_b_sound_detect = false;
static volatile pdm_error_t s_pdm_error = PDM_ERROR_NONE;
static volatile uint8_t s_total_record_seconds = RESET_VALUE;
static uint8_t s_pcm32_frame_idx = RESET_VALUE;
static pdm_sound_detection_setting_t s_sound_detection_setting;

/***********************************************************************************************************************
 * Function Name: pdm_open.
 * Description  : This function opens the PDM module and waits for the filter settling and microphone startup time.
 * Arguments    : None.
 * Return Value : FSP_SUCCESS                 Opened successfully.
 *                Any other error codes       Failed to open.
 **********************************************************************************************************************/
fsp_err_t pdm_open(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Initialize PDM module */
    err = R_PDM_Open(&g_pdm0_ctrl, &g_pdm0_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Wait for filter settling and startup time */
    R_BSP_SoftwareDelay(PDM2_FILTER_SETTLING_TIME_US + PDM_MIC_STARTUP_TIME_US, BSP_DELAY_UNITS_MICROSECONDS);

    /* Configure the sound detection range */
    s_sound_detection_setting.sound_detection_lower_limit = PDM_SDE_LOWER_LIMIT;
    s_sound_detection_setting.sound_detection_upper_limit = PDM_SDE_UPPER_LIMIT;

    /* Check configured PCM bits output data */
    g_pcm_bits = g_pdm0_cfg.pcm_width <= PDM_PCM_WIDTH_20_BITS_3_18 ? PCM_20BITS : PCM_16BITS;

    return err;
}
/***********************************************************************************************************************
 * End of function pdm_open.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: pdm_sound_detection_enable.
 * Description  : This function enables the sound detection with the configured sound detection range.
 * Arguments    : None.
 * Return Value : FSP_SUCCESS                 Enabled successfully.
 *                Any other error codes       Failed to enable.
 **********************************************************************************************************************/
fsp_err_t pdm_sound_detection_enable(void)
{
    return R_PDM_SoundDetectionEnable(&g_pdm0_ctrl, s_sound_detection_setting);
}
/***********************************************************************************************************************
 * End of function pdm_sound_detection_enable.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: pdm_sound_detection_disable.
 * Description  : This function disables the sound detection.
 * Arguments    : None.
 * Return Value : FSP_SUCCESS                 Disabled successfully.
 *                Any other error codes       Failed to disable.
 **********************************************************************************************************************/
fsp_err_t pdm_sound_detection_disable(void)
{
    return R_PDM_SoundDetectionDisable(&g_pdm0_ctrl);
}
/***********************************************************************************************************************
 * End of function pdm_sound_detection_disable.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: pdm_sound_detect_wait.
 * Description  : This function waits until a sound is detected, then clears the sound detection flag.
 * Arguments    : None.
 * Return Value : None.
 **********************************************************************************************************************/
void pdm_sound_detect_wait(void)
{
    /* Make sure the sound is detected before recording the audio */
    while (!s_b_sound_detect)
    {
        /* Do nothing */
    }

    /* Reset s_b_sound_detect flag */
    s_b_sound_detect = false;
}
/***********************************************************************************************************************
 * End of function pdm_sound_detect_wait.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: pdm_record_start.
 * Description  : This function calculates the size of the recorded audio and starts recording.
 * Arguments    : seconds                     Recording time in seconds.
 * Return Value : FSP_SUCCESS                 Started successfully.
 *                Any other error codes       Failed to start.
 **********************************************************************************************************************/
fsp_err_t pdm_record_start(uint8_t seconds)
{
    s_total_record_seconds = seconds;

    /* Calculate size of record audio */
    g_buf_size = pdm_calc_buffer_from_seconds(s_total_record_seconds);

    /* Start recording data */
    return R_PDM_Start(&g_pdm0_ctrl, g_pcm32_buffer, sizeof(g_pcm32_buffer), ONE_SEC_FRAME_SAMPLE);
}
/***********************************************************************************************************************
 * End of function pdm_record_start.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: pdm_record_wait.
 * Description  : This function waits until the desired data is fully recorded, then clears the record flag.
 * Arguments    : None.
 * Return Value : None.
 **********************************************************************************************************************/
void pdm_record_wait(void)
{
    /* Wait until the desired data is fully recorded */
    while (!s_b_stop_receive_data)
    {
        /* Do nothing */
    }

    /* Clear s_b_stop_receive_data flag */
    s_b_stop_receive_data = false;
}
/***********************************************************************************************************************
 * End of function pdm_record_wait.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: pdm_error_check.
 * Description  : This function checks the PDM errors that occurred while recording.
 * Arguments    : p_error                     Pointer to store the occurred PDM errors.
 * Return Value : FSP_SUCCESS                 No PDM error occurred.
 *                Any other error codes       At least one PDM error occurred.
 **********************************************************************************************************************/
fsp_err_t pdm_error_check(pdm_error_t * p_error)
{
    *p_error = s_pdm_error;

    if (PDM_ERROR_NONE != s_pdm_error)
    {
        return FSP_ERR_ASSERTION;
    }

    return FSP_SUCCESS;
}
/***********************************************************************************************************************
 * End of function pdm_error_check.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: pdm_record_stop.
 * Description  : This function stops recording.
 * Arguments    : None.
 * Return Value : FSP_SUCCESS                 Stopped successfully.
 *                Any other error codes       Failed to stop.
 **********************************************************************************************************************/
fsp_err_t pdm_record_stop(void)
{
    return R_PDM_Stop(&g_pdm0_ctrl);
}
/***********************************************************************************************************************
 * End of function pdm_record_stop.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: pdm_deinit.
 * Description  : This function closes the PDM module if it is opened.
 * Arguments    : None.
 * Return Value : None.
 **********************************************************************************************************************/
void pdm_deinit(void)
{
    if (g_pdm0_ctrl.open)
    {
        (void)R_PDM_Close(&g_pdm0_ctrl);
    }
}
/***********************************************************************************************************************
 * End of function pdm_deinit.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: pdm_calc_buffer_from_seconds.
 * Description  : This function is used to calculate the recorded buffer size.
 * Arguments    : seconds                     Recording time in seconds.
 * Return Value : Recorded buffer size (in samples and bytes).
 **********************************************************************************************************************/
static pdm_buf_size_t pdm_calc_buffer_from_seconds(uint8_t seconds)
{
    uint32_t raw = seconds * PDM_FS_HZ * PDM_CHANNELS;

    /* Protect against overflow prior to cast */
    raw = raw > UINT32_MAX ? UINT32_MAX : raw;

    /* Round to nearest sample and align up to the frame boundary */
    uint32_t samples = PDM_ALIGN_UP(raw, PDM_FRAME_SAMPLES);

    /* Calculate and round up the used bytes */
    uint32_t bytes = samples * ((g_pcm_bits + (8-1))/8U);

    pdm_buf_size_t out = {samples, bytes};

    return out;
}
/***********************************************************************************************************************
 * End of function pdm_calc_buffer_from_seconds.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: pdm_callback.
 * Description  : This function is used to handle PDM event.
 * Arguments    : p_args                      Pointer to PDM callback argument.
 * Return Value : None.
 **********************************************************************************************************************/
void pdm_callback(pdm_callback_args_t *p_args)
{
    uint32_t dst_offset = ONE_SEC_FRAME_SAMPLE * g_recorded_seconds;      /* Record buffer offset */
    uint32_t src_offset = s_pcm32_frame_idx * ONE_SEC_FRAME_SAMPLE;       /* Ping-pong buffer offset */

    int32_t *p_write = &g_record_buffer[dst_offset];
    int32_t *p_read = &g_pcm32_buffer[src_offset];

    switch (p_args->event)
    {
        case PDM_EVENT_DATA:
        {
            /* Check recording completion */
            if (g_recorded_seconds >= s_total_record_seconds)
            {
                g_recorded_seconds = RESET_VALUE;
                s_b_stop_receive_data = true;
                break;
            }

            /* Left-align data to MSB */
            for (uint32_t i = 0; i < ONE_SEC_FRAME_SAMPLE; i++)
            {
                *p_write++ = (*p_read++) << (32 - g_pcm_bits);
            }

            /* Update state */
            g_recorded_seconds++;
            s_pcm32_frame_idx ^= 1U;
            break;
        }

        case PDM_EVENT_SOUND_DETECTION:
        {
            s_b_sound_detect = true;
            break;
        }

        case PDM_EVENT_ERROR:
        {
            s_pdm_error = p_args->error;
            break;
        }

        default:
        {
            break;
        }
    }
}
/***********************************************************************************************************************
 * End of function pdm_callback.
 **********************************************************************************************************************/
