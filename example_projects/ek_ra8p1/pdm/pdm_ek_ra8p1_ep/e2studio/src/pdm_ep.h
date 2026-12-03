/***********************************************************************************************************************
 * File Name    : pdm_ep.h
 * Description  : Contains macros, data structures, and functions used in pdm_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2025 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef PDM_EP_H_
#define PDM_EP_H_

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "hal_data.h"

/* Macro for the reset value */
#define RESET_VALUE                 (0x00)

/* Macro for the null char */
#define NULL_CHAR                   ('\0')

/* Macro for the closed state of a module */
#define MODULE_CLOSE                (0U)

/* Perform the VOX wake-up operation of the MCU from LPM SW standby mode */
#define ENABLE_VOX_WAKEUP           (1U)

/* Perform the playback operation for the recorded audio */
#define ENABLE_PLAYBACK             (1U)

/* PDM microphones startup time, RA8P1_EK microphones startup time is 35ms */
#define PDM_MIC_STARTUP_TIME_US     (35000U)

/* Sound detection upper and lower limits */
#define PDM_SDE_UPPER_LIMIT         (1000U)
#define PDM_SDE_LOWER_LIMIT         (0xFFF80000)

/* Output sample rate after PDM decimation (Hz) */
#define PDM_FS_HZ                   (32000U)

/* Number of interleaved channels: 1 = mono, 2 = stereo
 * This EP only supports a mono microphone */
#define PDM_CHANNELS                (1U)

/* Target duration (seconds) of audio captured in the buffer */
#define PDM_DURATION_MIN_IN_SEC     (1U)
#define PDM_DURATION_MAX_IN_SEC     (20U)

/* PCM output data bits per sample */
#define PCM_16BITS                  (16U)
#define PCM_20BITS                  (20U)

/* PDM alignment (samples per interrupt/frame per channel) */
#define PDM_FRAME_SAMPLES           ((1 << PDM_INTERRUPT_THRESHOLD_16) * PDM_CHANNELS)

/* Align n up to the next multiple of a (a must be > 0) */
#define PDM_ALIGN_UP(n, a)          (((uint32_t)((n) + (a) - 1U) / (uint32_t)(a)) * (uint32_t)(a))

/* Total number of interleaved samples.
 * samples_raw = duration * Fs_out * channels
 * samples     = align_up(samples_raw, frame_samples) */
#define RECORD_BUFFER_SAMPLE        PDM_ALIGN_UP((uint32_t)((uint64_t)PDM_DURATION_MAX_IN_SEC * PDM_FS_HZ *\
                                                            PDM_CHANNELS), PDM_FRAME_SAMPLES)
#define ONE_SEC_FRAME_SAMPLE        PDM_ALIGN_UP((uint32_t)((uint64_t)PDM_DURATION_MIN_IN_SEC * PDM_FS_HZ *\
                                                            PDM_CHANNELS), PDM_FRAME_SAMPLES)

/* PDM buffer size */
typedef struct
{
    uint32_t samples;  /* Interleaved sample count, aligned to frame size */
    uint32_t bytes;    /* Buffer size in bytes */
} pdm_buf_size_t;

/* External variables */
extern int32_t g_record_buffer[RECORD_BUFFER_SAMPLE];
extern pdm_buf_size_t g_buf_size;

/* Function declarations */
fsp_err_t pdm_open(void);
fsp_err_t pdm_sound_detection_enable(void);
fsp_err_t pdm_sound_detection_disable(void);
void pdm_sound_detect_wait(void);
fsp_err_t pdm_record_start(uint8_t seconds);
void pdm_record_wait(void);
fsp_err_t pdm_error_check(pdm_error_t * p_error);
fsp_err_t pdm_record_stop(void);
void pdm_deinit(void);

#endif /* PDM_EP_H_ */
