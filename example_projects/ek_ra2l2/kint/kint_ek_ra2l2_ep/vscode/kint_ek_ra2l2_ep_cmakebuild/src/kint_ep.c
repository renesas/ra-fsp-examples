/***********************************************************************************************************************
 * File Name    : kint_ep.c
 * Description  : Contains data structures and functions used in kint_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "kint_ep.h"

/* Used to capture KINT signal */
volatile uint32_t g_kint_signal = RESET_VALUE;

/*******************************************************************************************************************//**
 * @brief     This function opens the KINT module and enables the KINT interrupt.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Opened and enabled successfully.
 * @retval    Any other error codes     Failed to open or enable.
 **********************************************************************************************************************/
fsp_err_t kint_init(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Open KINT module */
    err = R_KINT_Open(&g_kint_ctrl, &g_kint_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Enable KINT interrupt */
    return R_KINT_Enable(&g_kint_ctrl);
}

/*******************************************************************************************************************//**
 * @brief     This function gets the KINT channel mask captured.
 * @param[in] None.
 * @retval    captured_kint_sig          Captured KINT channel mask
 * @retval    RESET_VALUE                No KINT event occurred.
 **********************************************************************************************************************/
uint32_t kint_signal_get(void)
{
    uint32_t captured_kint_sig = RESET_VALUE;

    /* Enter critical section to
     * Get local copy of KINT channel mask, which contains the KINT information.
     * Reason:
     * For instance  - CPU is currently processing the keypad signal and if interrupt happens,
     * the CPU jumps to kint_callback() and sets the new value
     * to g_kint_signal variable.
     * After processing interrupts, the CPU returns to the previous
     * routine where the keypad signal was being processed and continue with the previous
     * KINT event without losing it. */
    FSP_CRITICAL_SECTION_DEFINE;
    FSP_CRITICAL_SECTION_ENTER;

    /* Get the KINT channel mask information */
    captured_kint_sig = g_kint_signal;
    g_kint_signal = RESET_VALUE;

    /* Exit critical section */
    FSP_CRITICAL_SECTION_EXIT;

    return captured_kint_sig;
}

/*******************************************************************************************************************//**
 * @brief     This function sets the level of an IO port pin.
 * @param[in] pin                       IO port pin.
 * @param[in] level                     Level to be set.
 * @retval    FSP_SUCCESS               Set successfully.
 * @retval    Any other error codes     Failed to set.
 **********************************************************************************************************************/
fsp_err_t kint_pin_write(bsp_io_port_pin_t pin, bsp_io_level_t level)
{
    fsp_err_t err = FSP_SUCCESS;

    err = R_IOPORT_PinWrite(&g_ioport_ctrl, pin, level);

    return err;
}

/*******************************************************************************************************************//**
 * @brief      This function reads the level of an IO port.
 * @param[in]  port                     IO port.
 * @param[out] p_port_data              Pointer to store the port data.
 * @retval     FSP_SUCCESS              Read successfully.
 * @retval     Any other error codes    Failed to read.
 **********************************************************************************************************************/
fsp_err_t kint_port_read(bsp_io_port_t port, ioport_size_t * p_port_data)
{
    fsp_err_t err = FSP_SUCCESS;

    err = R_IOPORT_PortRead(&g_ioport_ctrl, port, p_port_data);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function closes the opened KINT module.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void kint_deinit(void)
{
    if (g_kint_ctrl.open)
    {
        /* Close the opened KINT module */
        R_KINT_Close(&g_kint_ctrl);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function is the KINT callback.
 * @param[in] p_args                    Pointer to the callback argument.
 * @retval    None.
 **********************************************************************************************************************/
void kint_callback(keymatrix_callback_args_t * p_args)
{
    if (NULL != p_args)
    {
        /* Capture KINT event for a particular channel mask */
        g_kint_signal = p_args->channel_mask;
    }
}
