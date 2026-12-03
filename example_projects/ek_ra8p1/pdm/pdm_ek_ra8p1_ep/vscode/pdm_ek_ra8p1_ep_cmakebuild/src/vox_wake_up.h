/***********************************************************************************************************************
 * File Name    : vox_wake_up.h
 * Description  : Contains data structures and functions used in vox_wake_up.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2025 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef VOX_WAKE_UP_H_
#define VOX_WAKE_UP_H_

#include "pdm_ep.h"

#if (ENABLE_VOX_WAKEUP == 1U)
/* Macros for User LED */
#define LED_ERROR_STATE           (2U)
#define LED_LPM_STATE             (0U)
#define LED_LPM_LIGHT_TIME        (1U)

/* Macro for the delay (ms) to ensure the message is printed before entering LPM mode */
#define PRINT_DELAY               (100U)

/* Enumeration for LED state used in the application */
typedef enum e_led_power
{
    LED_POWER_ON = BSP_IO_LEVEL_HIGH,
    LED_POWER_OFF = BSP_IO_LEVEL_LOW,
} led_power_t;

/* External variable */
extern const bsp_leds_t g_bsp_leds;

/* Function declarations */
fsp_err_t vox_wake_up_operation(void);
void vox_wake_up_deinit(void);

#endif /* ENABLE_VOX_WAKEUP */
#endif /* VOX_WAKE_UP_H_ */
