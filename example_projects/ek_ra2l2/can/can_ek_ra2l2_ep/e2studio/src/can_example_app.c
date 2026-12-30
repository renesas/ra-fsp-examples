/***********************************************************************************************************************
 * File Name    : can_example_app.c
 * Description  : Example application layer for the CAN EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - hal_entry.c calls a single function: can_example_app_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdio.h>
#include <string.h>
#include "can_ep.h"
#include "can_example_app.h"
#include "console/uart_console.h"

/* Private functions */
static fsp_err_t can_tx_complete_wait(void);
static void handle_error(fsp_err_t err, const char * err_str);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the CAN example application.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void can_example_app_run(void)
{
    fsp_err_t err = FSP_SUCCESS;
    fsp_pack_version_t version = {RESET_VALUE};
    can_frame_t can_tx_frame = {RESET_VALUE, RESET_VALUE, RESET_VALUE, RESET_VALUE, RESET_VALUE, {RESET_VALUE}};
    can_frame_t can_ack_frame = {RESET_VALUE, RESET_VALUE, RESET_VALUE, RESET_VALUE, RESET_VALUE, {RESET_VALUE}};

    /* Data to be loaded in can_tx_frame while transmitting */
    uint8_t can_tx_msg[] = "TX__MESG";

    /* Data to be loaded in can_ack_frame while acknowledging */
    uint8_t can_rx_msg[] = "RX__MESG";

    uint32_t status = uart_console_init();
    if (FSP_SUCCESS != status)
    {
        return;     /* UART failed to open - cannot print anything */
    }

    /* Get FSP version information */
    R_FSP_VersionGet(&version);

    /* Print the EP banner and information on the terminal */
    printf(BANNER_INFO, version.version_id_b.major, version.version_id_b.minor, version.version_id_b.patch);
    printf(EP_INFO);

#if defined (CAN_USE_CGC)
    /* Initialize the CGC module and start the main oscillator */
    err = cgc_init();
    handle_error(err, "cgc_init failed\r\n");
#endif /* CAN_USE_CGC */

    /* Initialize the CAN module */
    err = can_init();
    handle_error(err, "can_init failed\r\n");

    printf(EP_GUIDE);

    /* Prepare the frame to transmit */
    can_tx_frame.id = CAN_DESTINATION_MAILBOX_3;
    can_tx_frame.type = CAN_FRAME_TYPE_DATA;
    can_tx_frame.data_length_code = CAN_FRAME_TRANSMIT_DATA_BYTES;
    memcpy(can_tx_frame.data, can_tx_msg, CAN_FRAME_TRANSMIT_DATA_BYTES);

    /* Prepare the frame to acknowledge a received message */
    can_ack_frame.id = CAN_DESTINATION_MAILBOX_3;
    can_ack_frame.type = CAN_FRAME_TYPE_DATA;
    can_ack_frame.data_length_code = CAN_FRAME_TRANSMIT_DATA_BYTES;
    memcpy(can_ack_frame.data, can_rx_msg, CAN_FRAME_TRANSMIT_DATA_BYTES);

    while (true)
    {
        /* Check for user input */
        if (uart_console_has_char())
        {
            /* Read the pressed key. Its value is not used, it only triggers the transmission */
            getchar();

            printf("\r\nTransmitting the data");

            /* Transmit the data from mailbox 0 */
            err = can_write(&can_tx_frame);
            handle_error(err, "can_write failed\r\n");

            /* Wait for the transmission to complete */
            err = can_tx_complete_wait();
            handle_error(err, "can_tx_complete_wait failed\r\n");

            printf("\r\nCAN transmission is successful");
        }

        /* Check if receive flag is set */
        if (true == g_b_can_rx)
        {
            /* Reset the reception complete flag */
            g_b_can_rx = false;
            printf("\r\nCAN received the data: %.*s\r\n", (int)CAN_FRAME_TRANSMIT_DATA_BYTES,
                   (const char *)g_can_rx_frame.data);

            /* If the received data is the transmitted message, acknowledge with the response message */
            if (RESET_VALUE == strncmp((const char *)g_can_rx_frame.data, (const char *)can_tx_msg,
                                       CAN_FRAME_TRANSMIT_DATA_BYTES))
            {
                printf("\r\nReceived 'TX__MESG', responding with 'RX__MESG'\r\n");

                /* Transmit the response frame to acknowledge that the data transfer is successful */
                err = can_write(&can_ack_frame);
                handle_error(err, "can_write failed\r\n");

                /* Wait for the transmission to complete */
                err = can_tx_complete_wait();
                handle_error(err, "can_tx_complete_wait failed\r\n");

                printf("\r\nCAN transmission after receive is successful\r\n");
                printf(EP_GUIDE);
            }
            /* If the received data is the response message, the transmitted data was received successfully */
            else if (RESET_VALUE == strncmp((const char *)g_can_rx_frame.data, (const char *)can_rx_msg,
                                            CAN_FRAME_TRANSMIT_DATA_BYTES))
            {
                printf("\r\nReceived acknowledge.\r\nCAN operation successful\r\n");
                printf(EP_GUIDE);
            }
            /* If no message matches, the data transfer failed */
            else
            {
                handle_error(FSP_ERR_ASSERTION, "CAN data mismatch. CAN operation failed\r\n");
            }

            /* Reset the received frame data */
            memset(g_can_rx_frame.data, RESET_VALUE, CAN_FRAME_TRANSMIT_DATA_BYTES);
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     This function waits for the CAN transmission complete flag, then resets it.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Transmission completed successfully.
 * @retval    Any other error codes     Failed to complete the transmission within the wait time.
 **********************************************************************************************************************/
static fsp_err_t can_tx_complete_wait(void)
{
    uint32_t time_out = WAIT_TIME;

    /* Wait for the transmit flag bit to be set */
    while ((true != g_b_can_tx) && (RESET_VALUE != time_out))
    {
        time_out--;
    }

    if (true != g_b_can_tx)
    {
        return FSP_ERR_TIMEOUT;
    }

    /* Reset the transmission complete flag */
    g_b_can_tx = false;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief     This function handles an error by printing error message and code, de-initializing the related modules,
 *            and entering a trap state.
 * @param[in] err                       Error code.
 * @param[in] err_str                   Error message.
 * @retval    None.
 **********************************************************************************************************************/
static void handle_error(fsp_err_t err, const char * err_str)
{
    if (FSP_SUCCESS != err)
    {
        printf("\r\n[ERR] %s", err_str);
        printf("Returned Error Code: 0x%x\r\n", (unsigned int)err);
        uart_console_flush();
        can_deinit();
#if defined (CAN_USE_CGC)
        cgc_deinit();
#endif /* CAN_USE_CGC */
        __BKPT(0);
    }
}
