/***********************************************************************************************************************
 * File Name    : vox_wake_up.c
 * Description  : Contains data structures and functions used in vox_wake_up.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2025 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "vox_wake_up.h"

#if (ENABLE_VOX_WAKEUP == 1U)
/* Private functions */
static void led_lpm_state_set(led_power_t state);
static fsp_err_t enter_lpm(void);

/***********************************************************************************************************************
 * Function Name: vox_wake_up_operation.
 * Description  : This function is used to perform PDM vox wake-up operation by sound detection.
 * Arguments    : None.
 * Return Value : FSP_SUCCESS                 Operated successfully.
 *                Any other error codes       Failed to operate.
 **********************************************************************************************************************/
fsp_err_t vox_wake_up_operation(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Make sure that MOCO is enabled during SW standby mode */
    R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_CGC);
    R_SYSTEM->MOCOSCR = 1;
    R_BSP_RegisterProtectEnable(BSP_REG_PROTECT_CGC);

    /* Enter LPM mode */
    err = enter_lpm();

    return err;
}
/***********************************************************************************************************************
 * End of function vox_wake_up_operation.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: vox_wake_up_deinit.
 * Description  : This function closes the LPM SW standby module if it is opened.
 * Arguments    : None.
 * Return Value : None.
 **********************************************************************************************************************/
void vox_wake_up_deinit(void)
{
    if (g_sw_standby_ctrl.lpm_open)
    {
        R_LPM_Close(&g_sw_standby_ctrl);
    }
}
/***********************************************************************************************************************
 * End of function vox_wake_up_deinit.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: enter_lpm.
 * Description  : This function performs a procedure when MCU enters LPM SW standby mode.
 * Arguments    : None.
 * Return Value : FSP_SUCCESS                 Operated successfully.
 *                Any other error codes       Failed to operate.
 **********************************************************************************************************************/
static fsp_err_t enter_lpm(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Initialize LPM SW Standby mode */
    err = R_LPM_Open(&g_sw_standby_ctrl, &g_sw_standby_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Turn ON LPM state LED in one second */
    led_lpm_state_set(LED_POWER_ON);
    R_BSP_SoftwareDelay(LED_LPM_LIGHT_TIME, BSP_DELAY_UNITS_SECONDS);

    /* Turn OFF LED before entering LPM mode */
    led_lpm_state_set(LED_POWER_OFF);

    /* Delay to ensure the message is printed before entering LPM mode */
    R_BSP_SoftwareDelay(PRINT_DELAY, BSP_DELAY_UNITS_MILLISECONDS);

    /* Enter LPM SW standby mode */
    err = R_LPM_LowPowerModeEnter(&g_sw_standby_ctrl);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Turn ON LPM LED when MCU is returned to the normal mode */
    led_lpm_state_set(LED_POWER_ON);

    /* De-initialize LPM SW standby mode */
    err = R_LPM_Close(&g_sw_standby_ctrl);

    return err;
}
/***********************************************************************************************************************
 * End of function enter_lpm.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: led_lpm_state_set.
 * Description  : This function is used to set the state of the LPM state LED.
 * Arguments    : state                       LED state to set.
 * Return Value : None.
 **********************************************************************************************************************/
static void led_lpm_state_set(led_power_t state)
{
    /* Check that the board has this LED */
    if (LED_ERROR_STATE < g_bsp_leds.led_count)
    {
        R_IOPORT_PinWrite(&g_ioport_ctrl, (bsp_io_port_pin_t)g_bsp_leds.p_leds[LED_LPM_STATE], (bsp_io_level_t)state);
    }
}
/***********************************************************************************************************************
 * End of function led_lpm_state_set.
 **********************************************************************************************************************/
#endif /* ENABLE_VOX_WAKEUP */
