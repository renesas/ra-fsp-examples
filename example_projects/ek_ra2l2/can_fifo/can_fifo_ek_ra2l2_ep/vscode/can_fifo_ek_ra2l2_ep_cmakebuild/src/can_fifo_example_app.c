/***********************************************************************************************************************
 * File Name    : can_fifo_example_app.c
 * Description  : Example application layer for the CAN FIFO EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - hal_entry.c calls a single function: can_fifo_example_app_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdio.h>
#include <string.h>
#include "can_fifo_ep.h"
#include "can_fifo_example_app.h"
#include "console/uart_console.h"

/* Private variables */
static uint8_t s_validate_cnt = RESET_VALUE;
static uint8_t s_can_tx_msg[] = "TX__MESG";
static uint8_t s_can_ack_msg[] = "ACK_MESG";

/* Private functions */
static void can_validate_result(void);
static void handle_error(fsp_err_t err, const char * err_str);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the CAN FIFO example application.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void can_fifo_example_app_run(void)
{
    fsp_err_t err = FSP_SUCCESS;
    fsp_pack_version_t version = {RESET_VALUE};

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

    while (true)
    {
        /* Check for user input */
        if (uart_console_has_char())
        {
            /* Read the pressed key. Its value is not used, it only triggers the remote frame */
            getchar();

            /* Display the information for the receiver node */
            printf("\r\n(1) This is the receiver node. Sending a remote frame to request the data\r\n"
                   "from the sender node.\r\n");

            /* Send the remote frame to request the data */
            err = can_write(ONE_MSG, CAN_FRAME_TYPE_REMOTE, NULL);
            handle_error(err, "can_write failed\r\n");
        }

        /* Check if receive flag is set */
        if (true == g_b_can_rx)
        {
            /* Reset the reception complete flag */
            g_b_can_rx = false;

            if (CAN_FRAME_TYPE_REMOTE == g_can_rx_frame.type)
            {
                /* Display the information for the sender node */
                printf("\r\n(2) This is the sender node. Received the remote frame: ID 0x%x, DLC %d,"
                       "\r\nresponding with four 'TX__MESG'\r\n", (unsigned int)g_can_rx_frame.id,
                       g_can_rx_frame.data_length_code);

                /* Send four data frames back-to-back */
                err = can_write(FOUR_MSG, CAN_FRAME_TYPE_DATA, s_can_tx_msg);
                handle_error(err, "can_write failed\r\n");

                /* Reset the received frame data */
                memset(g_can_rx_frame.data, RESET_VALUE, CAN_FRAME_TRANSMIT_DATA_BYTES);
            }
            else
            {
                /* Validate the received data frame */
                can_validate_result();
            }
        }

        /* Check if error flag is set */
        if (true == g_b_can_err)
        {
            handle_error(FSP_ERR_ASSERTION, "CAN operation failed due to receive FIFO overrun\r\n");
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     This function validates the received CAN data frame and responds to it.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void can_validate_result(void)
{
    fsp_err_t err = FSP_SUCCESS;

    printf("\r\nGot messages from receive FIFO: ID %u, DLC %d, Data (%.*s)", (unsigned int)g_can_rx_frame.id,
           g_can_rx_frame.data_length_code, (int)CAN_FRAME_TRANSMIT_DATA_BYTES,
           (const char *)g_can_rx_frame.data);

    /* If the received data is the transmitted message, count it */
    if (RESET_VALUE == strncmp((const char *)g_can_rx_frame.data, (const char *)s_can_tx_msg,
                               CAN_FRAME_TRANSMIT_DATA_BYTES))
    {
        s_validate_cnt++;

        /* After the required number of messages, acknowledge with the response message */
        if (REQUIRED_MSG_COUNT == s_validate_cnt)
        {
            s_validate_cnt = RESET_VALUE;
            printf("\r\n\r\n(3) Received four messages 'TX__MESG', responding with 'ACK_MESG'\r\n");

            err = can_write(ONE_MSG, CAN_FRAME_TYPE_DATA, s_can_ack_msg);
            handle_error(err, "can_write failed\r\n");

            printf(EP_GUIDE);
        }
    }
    /* If the received data is the response message, the data was received successfully */
    else if (RESET_VALUE == strncmp((const char *)g_can_rx_frame.data, (const char *)s_can_ack_msg,
                                    CAN_FRAME_TRANSMIT_DATA_BYTES))
    {
        printf("\r\n\r\n(4) Received ACK message (ACK_MESG). CAN operation successful\r\n");
        printf(EP_GUIDE);
    }
    /* If no message matches, the data transfer failed */
    else
    {
        handle_error(FSP_ERR_INVALID_DATA, "CAN data mismatch. CAN operation failed\r\n");
    }

    /* Reset the received frame data */
    memset(g_can_rx_frame.data, RESET_VALUE, CAN_FRAME_TRANSMIT_DATA_BYTES);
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
