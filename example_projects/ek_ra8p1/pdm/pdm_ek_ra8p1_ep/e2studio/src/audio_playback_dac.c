/***********************************************************************************************************************
 * File Name    : audio_playback_dac.c
 * Description  : Contains data structures and functions used in audio_playback_dac.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2025 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "audio_playback_dac.h"

#if (ENABLE_PLAYBACK == 1U)
/* Private variables */
static volatile bool s_b_playback_started = false;
static volatile bool s_b_audio_stop = false;
static volatile uint32_t s_sample_offset = RESET_VALUE;
static uint16_t s_playback_buffer[RECORD_BUFFER_SAMPLE] BSP_PLACE_IN_SECTION (BSP_UNINIT_SECTION_PREFIX ".sdram") = {0};

/* Private function */
static uint16_t pcm_to_dac12_with_gain(int32_t pcm_data, uint32_t gain_q15);

/***********************************************************************************************************************
 * Function Name: audio_playback_init.
 * Description  : This function initializes the modules used to playback audio.
 * Arguments    : None.
 * Return Value : FSP_SUCCESS                 Initialized successfully.
 *                Any other error codes       Failed to initialize.
 **********************************************************************************************************************/
fsp_err_t audio_playback_init(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Initialize the AGT */
    err = R_AGT_Open(&g_timer0_ctrl, &g_timer0_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Initialize the DMAC */
    err = R_DMAC_Open(&g_transfer0_ctrl, &g_transfer0_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Initialize the DAC */
    err = R_DAC_B_Open(&g_dac_b0_ctrl, &g_dac_b0_cfg);

    return err;
}
/***********************************************************************************************************************
 * End of function audio_playback_init.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: audio_playback_start.
 * Description  : This function starts the playback operation.
 * Arguments    : None.
 * Return Value : FSP_SUCCESS                 Started successfully.
 *                Any other error codes       Failed to start.
 **********************************************************************************************************************/
fsp_err_t audio_playback_start(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Set s_b_playback_started flag and clear s_b_audio_stop flag to start playing the audio */
    s_b_playback_started = true;
    s_b_audio_stop = false;

    /* Start DAC_B module */
    err = R_DAC_B_Start(&g_dac_b0_ctrl);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Start AGT to trigger DMAC with sample rate same as the record audio frequency */
    err = R_AGT_Start(&g_timer0_ctrl);

    return err;
}
/***********************************************************************************************************************
 * End of function audio_playback_start.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: audio_playback_stop.
 * Description  : This function stops the playback operation.
 * Arguments    : None.
 * Return Value : FSP_SUCCESS                 Stopped successfully.
 *                Any other error codes       Failed to stop.
 **********************************************************************************************************************/
fsp_err_t audio_playback_stop(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Set s_b_audio_stop flag to stop playing the audio */
    s_b_audio_stop = true;

    /* Stop DAC_B module */
    err = R_DAC_B_Stop(&g_dac_b0_ctrl);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Stop AGT module */
    err = R_AGT_Stop(&g_timer0_ctrl);

    return err;
}
/***********************************************************************************************************************
 * End of function audio_playback_stop.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: audio_playback_next.
 * Description  : This function transfers the next frame of the DAC data. It plays continuous audio until the audio
 *                is stopped.
 * Arguments    : p_replay                    Pointer to store whether the audio is replayed from the beginning.
 * Return Value : FSP_SUCCESS                 Operated successfully.
 *                Any other error codes       Failed to operate.
 **********************************************************************************************************************/
fsp_err_t audio_playback_next(bool * p_replay)
{
    fsp_err_t err = FSP_SUCCESS;

    *p_replay = false;

    if (s_b_playback_started && (!s_b_audio_stop))
    {
        /* Clear the s_b_playback_started flag */
        s_b_playback_started = false;

        /* Transfer DAC data from SDRAM to DAC register */
        err = R_DMAC_Reset(&g_transfer0_ctrl, &s_playback_buffer[s_sample_offset], (void *) DAC12_DATA_REG,
                           ONE_SEC_FRAME_SAMPLE);
        if (FSP_SUCCESS != err)
        {
            return err;
        }

        /* Replay the audio */
        if (s_sample_offset >= (g_buf_size.samples - ONE_SEC_FRAME_SAMPLE))
        {
            *p_replay = true;
            s_sample_offset = RESET_VALUE;
        }
    }

    return err;
}
/***********************************************************************************************************************
 * End of function audio_playback_next.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: audio_playback_deinit.
 * Description  : This function closes the modules used to playback audio if they are opened.
 * Arguments    : None.
 * Return Value : None.
 **********************************************************************************************************************/
void audio_playback_deinit(void)
{
    /* Close opened DMAC module */
    if (g_transfer0_ctrl.open)
    {
        (void)R_DMAC_Close(&g_transfer0_ctrl);
    }

    /* Close opened AGT module */
    if (g_timer0_ctrl.open)
    {
        (void)R_AGT_Close(&g_timer0_ctrl);
    }

    /* Close opened DAC_B module */
    if (g_dac_b0_ctrl.channel_opened)
    {
        (void)R_DAC_B_Close(&g_dac_b0_ctrl);
    }
}
/***********************************************************************************************************************
 * End of function audio_playback_deinit.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: pcm_to_dac12_with_gain.
 * Description  : This function converts PCM data to DAC 12-bit data.
 * Arguments    : pcm_data                    PCM value.
 *                gain_q15                    Gain value in Q15 format converted from volume percent.
 * Return Value : dac_val                     DAC value converted from PCM value.
 **********************************************************************************************************************/
static uint16_t pcm_to_dac12_with_gain(int32_t pcm_data, uint32_t gain_q15)
{
    /* Apply gain (Q15 format) */
    int64_t pcm_with_gain = ((int64_t)pcm_data * (int64_t)gain_q15) >> 15;

    /* Clamp to 32-bit signed range */
    if (pcm_with_gain < INT32_MIN)
    {
        pcm_with_gain = INT32_MIN;
    }
    if (pcm_with_gain > INT32_MAX)
    {
        pcm_with_gain = INT32_MAX;
    }

    int32_t dac_value = ((int32_t)pcm_with_gain >> 20) + 2048;

    /* Clamp to 12-bit DAC range */
    if (dac_value < 0)
    {
        return 0;
    }
    if (dac_value > DAC12_MAX)
    {
        return DAC12_MAX;
    }

    return (uint16_t)dac_value;
}
/***********************************************************************************************************************
 * End of function pcm_to_dac12_with_gain.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: convert_block_pcm_to_dac12.
 * Description  : This function converts the entire recorded data from PCM to DAC values.
 * Arguments    : samples                     Number of desired samples to be converted.
 *                volume_percent              Target playback volume percentage.
 * Return Value : None.
 **********************************************************************************************************************/
void convert_block_pcm_to_dac12(size_t samples, uint16_t volume_percent)
{
    /* Convert percentage to Q15 format with rounding */
    uint32_t gain_q15 = ((volume_percent * Q15_ONE + 50) / 100);

    for (size_t i = 0; i < samples; ++i)
    {
        /* Convert PCM data to DAC 12-bit data */
        s_playback_buffer[i] = pcm_to_dac12_with_gain(g_record_buffer[i], gain_q15);
    }
}
/***********************************************************************************************************************
 * End of function convert_block_pcm_to_dac12.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: transfer_callback.
 * Description  : This function controls the playback data transfer.
 * Arguments    : p_args                      Pointer to the transfer callback argument.
 * Return Value : None.
 **********************************************************************************************************************/
void transfer_callback(transfer_callback_args_t *p_args)
{
    if (NULL != p_args)
    {
        /* Continue playback operation */
        s_b_playback_started = true;

        /* Transfer next frame */
        s_sample_offset += ONE_SEC_FRAME_SAMPLE;
    }
}
/***********************************************************************************************************************
 * End of function transfer_callback.
 **********************************************************************************************************************/

#else
/***********************************************************************************************************************
 * Function Name: transfer_callback.
 * Description  : This function does nothing when the playback operation is disabled.
 * Arguments    : p_args                      Pointer to the transfer callback argument.
 * Return Value : None.
 **********************************************************************************************************************/
void transfer_callback(transfer_callback_args_t *p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);
}
/***********************************************************************************************************************
 * End of function transfer_callback.
 **********************************************************************************************************************/

#endif /* ENABLE_PLAYBACK */
