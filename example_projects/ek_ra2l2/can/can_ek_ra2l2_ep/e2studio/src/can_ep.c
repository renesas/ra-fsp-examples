/***********************************************************************************************************************
 * File Name    : can_ep.c
 * Description  : Contains data structures and functions used in can_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <string.h>
#include "can_ep.h"

/* Global variables */
volatile bool g_b_can_tx = false;
volatile bool g_b_can_rx = false;
can_frame_t g_can_rx_frame = {RESET_VALUE, RESET_VALUE, RESET_VALUE, RESET_VALUE, RESET_VALUE, {RESET_VALUE}};

/*******************************************************************************************************************//**
 * @brief     This function initializes the CAN module.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
fsp_err_t can_init(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Initialize the CAN module */
    err = R_CAN_Open(&g_can_ctrl, &g_can_cfg);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function transmits a CAN frame from mailbox 0.
 * @param[in] p_frame                   Pointer to the CAN frame to transmit.
 * @retval    FSP_SUCCESS               Transmitted successfully.
 * @retval    Any other error codes     Failed to transmit.
 **********************************************************************************************************************/
fsp_err_t can_write(can_frame_t * const p_frame)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Transmit the CAN frame */
    err = R_CAN_Write(&g_can_ctrl, CAN_MAILBOX_NUMBER_0, p_frame);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function closes the opened CAN module.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void can_deinit(void)
{
    /* Close the opened CAN module */
    if (g_can_ctrl.open)
    {
        R_CAN_Close(&g_can_ctrl);
    }
}

#if defined (CAN_USE_CGC)
/*******************************************************************************************************************//**
 * @brief     This function initializes the CGC module and starts the main oscillator, which clocks the CAN module.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
fsp_err_t cgc_init(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Initialize the CGC module */
    err = R_CGC_Open(&g_cgc0_ctrl, &g_cgc0_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Start the main oscillator */
    err = R_CGC_ClockStart(&g_cgc0_ctrl, CGC_CLOCK_MAIN_OSC, NULL);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function closes the opened CGC module.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void cgc_deinit(void)
{
    /* Close the opened CGC module */
    if (g_cgc0_ctrl.open)
    {
        R_CGC_Close(&g_cgc0_ctrl);
    }
}
#endif /* CAN_USE_CGC */

/*******************************************************************************************************************//**
 * @brief     This function is a callback for the CAN module.
 * @param[in] p_args                    Pointer to the callback argument.
 * @retval    None.
 **********************************************************************************************************************/
void can_callback(can_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case CAN_EVENT_TX_COMPLETE:
        {
            /* Set the transmission complete flag */
            g_b_can_tx = true;
            break;
        }
        case CAN_EVENT_RX_COMPLETE:
        {
            /* Copy the received frame and set the reception complete flag */
            memcpy(&g_can_rx_frame, &p_args->frame, sizeof(can_frame_t));
            g_b_can_rx = true;
            break;
        }
        case CAN_EVENT_MAILBOX_MESSAGE_LOST:    /* Mailbox message lost */
        case CAN_EVENT_BUS_RECOVERY:            /* Bus recovery error event */
        case CAN_EVENT_ERR_BUS_OFF:             /* Bus-off error event */
        case CAN_EVENT_ERR_PASSIVE:             /* Error passive event */
        case CAN_EVENT_ERR_WARNING:             /* Error warning event */
        case CAN_EVENT_ERR_BUS_LOCK:            /* Error bus lock */
        case CAN_EVENT_ERR_CHANNEL:             /* Error channel */
        case CAN_EVENT_ERR_GLOBAL:              /* Error global */
        case CAN_EVENT_TX_ABORTED:              /* Transmission aborted */
        case CAN_EVENT_TX_FIFO_EMPTY:           /* Error transmit FIFO is empty */
        case CAN_EVENT_FIFO_MESSAGE_LOST:       /* Error FIFO message lost */
        {
            break;
        }
        default:
        {
            break;
        }
    }
}
