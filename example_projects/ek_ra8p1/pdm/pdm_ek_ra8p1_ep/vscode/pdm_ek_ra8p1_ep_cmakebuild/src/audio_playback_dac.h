/***********************************************************************************************************************
 * File Name    : audio_playback_dac.h
 * Description  : Contains data structures and functions used in audio_playback_dac.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2025 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "pdm_ep.h"

#if (ENABLE_PLAYBACK == 1U)
#ifndef AUDIO_PLAYBACK_DAC_H_
#define AUDIO_PLAYBACK_DAC_H_

/* Enumeration for audio control selections */
typedef enum e_audio_control
{
    PLAY_AUDIO = 1,
    STOP_AUDIO,
    RECORD_NEW_AUDIO
} audio_control_t;

/* Macros for DAC limits and audio volume control */
#define DAC12_MAX                   (4095)
#define DAC12_DATA_REG              (&(R_DAC_B0->DADR))
#define Q15_ONE                     (32768U)     /* 1.0 in Q15 */

/* Set the volume percent in the range of 10 to 1000 to avoid significant impact on audio quality */
#define PLAYBACK_VOLUME_PERCENT     (500U)

/* Function declarations */
fsp_err_t audio_playback_init(void);
void convert_block_pcm_to_dac12(size_t samples, uint16_t volume_percent);
fsp_err_t audio_playback_start(void);
fsp_err_t audio_playback_stop(void);
fsp_err_t audio_playback_next(bool * p_replay);
void audio_playback_deinit(void);

#endif /* AUDIO_PLAYBACK_DAC_H_ */
#endif /* ENABLE_PLAYBACK */
