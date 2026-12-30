/***********************************************************************************************************************
 * File Name    : can_fifo_ep.c
 * Description  : Contains data structures and functions used in can_fifo_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <string.h>
#include "can_fifo_ep.h"

/* Global variables */
volatile bool g_b_can_rx = false;
volatile bool g_b_can_err = false;
can_frame_t g_can_rx_frame = {RESET_VALUE, RESET_VALUE, RESET_VALUE, RESET_VALUE, RESET_VALUE, {RESET_VALUE}};

/* Private variable */
static volatile bool s_b_can_tx = false;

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
 * @brief     This function writes CAN frames to the transmit FIFO and waits for the transmission to complete.
 * @param[in] msg_num                   Number of frames to send.
 * @param[in] frame_type                Type of the CAN frame.
 * @param[in] p_data                    Pointer to the data of the CAN data frame.
 * @retval    FSP_SUCCESS               Transmitted successfully.
 * @retval    Any other error codes     Failed to transmit.
 **********************************************************************************************************************/
fsp_err_t can_write(uint8_t msg_num, can_frame_type_t frame_type, const uint8_t * p_data)
{
    fsp_err_t err = FSP_SUCCESS;
    can_frame_t tx_frame = {RESET_VALUE, RESET_VALUE, RESET_VALUE, RESET_VALUE, RESET_VALUE, {RESET_VALUE}};
    uint32_t time_out = CAN_BUSY_DELAY * msg_num;

    if (CAN_FRAME_TYPE_REMOTE == frame_type)
    {
        /* Prepare the remote frame with the extended ID */
        tx_frame.id = EXTENDED_ID_EXAMPLE;
        tx_frame.id_mode = CAN_ID_MODE_EXTENDED;
        tx_frame.type = CAN_FRAME_TYPE_REMOTE;
        tx_frame.data_length_code = RESET_VALUE;
    }
    else
    {
        /* Prepare the data frame with the standard ID */
        tx_frame.id = STANDARD_ID_EXAMPLE;
        tx_frame.id_mode = CAN_ID_MODE_STANDARD;
        tx_frame.type = CAN_FRAME_TYPE_DATA;
        tx_frame.data_length_code = CAN_FRAME_TRANSMIT_DATA_BYTES;
        memcpy(tx_frame.data, p_data, CAN_FRAME_TRANSMIT_DATA_BYTES);
    }

    /* Reset the transmission complete flag */
    s_b_can_tx = false;

    for (uint32_t i = RESET_VALUE; i < msg_num; i++)
    {
        /* Write the frame to the transmit FIFO */
        err = R_CAN_Write(&g_can_ctrl, CAN_MAILBOX_ID_TX_FIFO, &tx_frame);
        if (FSP_SUCCESS != err)
        {
            return err;
        }

        /* Increment the ID to distinguish between the four frames */
        if (FOUR_MSG == msg_num)
        {
            tx_frame.id++;
        }
    }

    /* Wait for the transmission complete event */
    while ((true != s_b_can_tx) && (RESET_VALUE != time_out))
    {
        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MICROSECONDS);
        time_out--;
    }

    if (true != s_b_can_tx)
    {
        return FSP_ERR_TIMEOUT;
    }

    return FSP_SUCCESS;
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
    err = R_CGC_Open(&g_cgc_ctrl, &g_cgc_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Start the main oscillator */
    err = R_CGC_ClockStart(&g_cgc_ctrl, CGC_CLOCK_MAIN_OSC, NULL);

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
    if (g_cgc_ctrl.open)
    {
        R_CGC_Close(&g_cgc_ctrl);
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
    if ((p_args->event & (CAN_EVENT_TX_COMPLETE | CAN_EVENT_TX_FIFO_EMPTY)) ==
        (CAN_EVENT_TX_COMPLETE | CAN_EVENT_TX_FIFO_EMPTY))
    {
        /* Set the transmission complete flag */
        s_b_can_tx = true;
    }
    else if (CAN_EVENT_RX_COMPLETE == p_args->event)
    {
        /* Copy the received frame and set the reception complete flag */
        g_can_rx_frame = p_args->frame;
        g_b_can_rx = true;
    }
    else if (CAN_EVENT_FIFO_MESSAGE_LOST == p_args->event)
    {
        /* Set the error flag */
        g_b_can_err = true;
    }
    else
    {
        /* Do nothing */
    }
}
