/***********************************************************************************************************************
 * File Name    : dma_spi_example_app.c
 * Description  : Example application layer for the DMA SPI Master EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - hal_entry.c calls a single function: dma_spi_example_app_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "console/uart_console.h"
#include "dma_spi_example_app.h"

/* Master transmit buffer */
static uint32_t s_master_tx_buff[BUFFER_SIZE] = {RESET_VALUE};

/* Master receive buffer */
static uint32_t s_master_rx_buff[BUFFER_SIZE] = {RESET_VALUE};

/* Master receive buffer used to validate the data echoed by the Slave */
static uint32_t s_master_rx_validate_buff[BUFFER_SIZE] = {RESET_VALUE};

/* Private functions */
static void spi_write_and_read_operation(void);
static void spi_write_read_operation(void);
static fsp_err_t spi_wait_event(void);
static void user_input(char *buf, int len);
static void handle_error(fsp_err_t err, const char * err_str);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the DMA SPI Master example application.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void dma_spi_example_app_run(void)
{
    fsp_err_t err = FSP_SUCCESS;
    fsp_pack_version_t version = {RESET_VALUE};
    char input_buff[BUFFER_SIZE] = {RESET_VALUE};
    uint8_t user_option = RESET_VALUE;

    /* Get FLEX pack version information */
    R_FSP_VersionGet(&version);

    uint32_t status = uart_console_init();
    if (FSP_SUCCESS != status)
    {
        return;     /* UART failed to open - cannot print anything */
    }

    /* Example project information printed on the terminal */
    printf(BANNER_INFO, EP_VERSION, version.version_id_b.major, version.version_id_b.minor, version.version_id_b.patch);
    printf(EP_INFO);

    /* Initialize SPI driver */
    err = spi_init();
    handle_error(err, "spi_init failed");
    printf("\r\nSPI driver initialized successfully");

    /* Menu for user selection */
    printf(EP_MENU);

    while (EXIT != user_option)
    {
        if (uart_console_has_char())
        {
            /* Get the user option */
            memset(&input_buff[0], NULL_CHAR, BUFFER_SIZE);
            user_input(input_buff, (int)sizeof(input_buff));
            user_option = (uint8_t)atoi(input_buff);

            switch (user_option)
            {
                case WRITE_AND_READ:
                {
                    spi_write_and_read_operation();
                    break;
                }

                case WRITE_READ:
                {
                    spi_write_read_operation();
                    break;
                }

                case EXIT:
                {
                    spi_deinit();
                    break;
                }

                default:
                {
                    printf(EP_MENU);
                    break;
                }
            }

            if ((WRITE_AND_READ <= user_option) && (EXIT > user_option))
            {
                printf("\r\n\r\nEnter any key (other than 1,2,3) to go back to the main menu\r\n");
            }
        }
    }
    printf("\r\n\r\nExiting SPI demo...");
    printf("\r\nRestart the MCU to run the application again");
}

/*******************************************************************************************************************//**
 * @brief     This function performs both SPI Write and Read operations individually.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void spi_write_and_read_operation(void)
{
    fsp_err_t err = FSP_SUCCESS;            /* Error status */
    uint32_t num_bytes = RESET_VALUE;       /* Number of bytes read from the terminal */
    uint32_t spi_length = RESET_VALUE;      /* Master SPI length */
    uint8_t returned_size = RESET_VALUE;    /* Number of words returned by the Slave */
    uint8_t validate_result = RESET_VALUE;  /* Result of comparing transmitted and received message */
    uint8_t padding_needed = RESET_VALUE;   /* Padding needed for 4-byte alignment */

    /* Clean buffers */
    memset(&s_master_tx_buff[0], NULL_CHAR, (BUFFER_SIZE * BITS_TO_BYTES));
    memset(&s_master_rx_buff[0], NULL_CHAR, (BUFFER_SIZE * BITS_TO_BYTES));

    /* Input to Master buffer */
    printf("\r\n\r\nEnter text input for Master buffer. Data size should be less than 64 bytes."
           "\r\nUser input: ");
    while (0 == num_bytes)
    {
        if (uart_console_has_char())
        {
            user_input((char *)s_master_tx_buff, sizeof(s_master_tx_buff));
            num_bytes = strlen((char *)s_master_tx_buff);

            if (0 == num_bytes)
            {
                printf("\r\nNo input\r\n");
            }
        }
    }

    /* Align the user input length to a 4-byte boundary and calculate
     * the number of 4-byte words required for the SPI transfer. */
    if (num_bytes % BITS_TO_BYTES != RESET_VALUE)
    {
        /* Calculate padding needed for 4-byte alignment */
        padding_needed = BITS_TO_BYTES - (num_bytes % BITS_TO_BYTES);
        num_bytes += padding_needed;
    }

    spi_length = num_bytes / BITS_TO_BYTES;

    /* Master sends the message size to Slave */
    err = spi_write(&g_spi_master_ctrl, (uint8_t *)&spi_length, ONE_BYTE, SPI_BIT_WIDTH_8_BITS);
    handle_error(err, "spi_write message size to Slave failed");

    /* Wait until Master Write completes */
    err = spi_wait_event();
    handle_error(err, ERR_INFO);

    /* Wait 1ms for the Slave device to complete Read and Write operations */
    R_BSP_SoftwareDelay(DELAY_ONE_MS, BSP_DELAY_UNITS_MILLISECONDS);

    /* Master reads the returned size from Slave */
    err = spi_read(&g_spi_master_ctrl, (uint8_t *)&returned_size, ONE_BYTE, SPI_BIT_WIDTH_8_BITS);
    handle_error(err, "spi_read message size from Slave failed");

    /* Wait until Master Read completes */
    err = spi_wait_event();
    handle_error(err, ERR_INFO);

    /* Compare the message size with the returned size */
    if (spi_length != returned_size)
    {
        printf("\r\nThe message size is not same with the returned size");
        handle_error(FSP_ERR_INVALID_DATA, ERR_INFO);
    }

    /* Display the message that Master sends to Slave */
    printf("\r\n\r\nMaster sends to Slave with the message: %s", (char *) s_master_tx_buff);

    /* Master sends the message to Slave */
    err = spi_write(&g_spi_master_ctrl, s_master_tx_buff, spi_length, SPI_BIT_WIDTH_32_BITS);
    handle_error(err, "spi_write message to Slave failed");

    /* Wait until Master Write completes */
    err = spi_wait_event();
    handle_error(err, ERR_INFO);

    /* Wait 1ms for the Slave device to complete Read and Write operations */
    R_BSP_SoftwareDelay(DELAY_ONE_MS, BSP_DELAY_UNITS_MILLISECONDS);

    /* Master receives the message from Slave */
    err = spi_read(&g_spi_master_ctrl, s_master_rx_buff, spi_length, SPI_BIT_WIDTH_32_BITS);
    handle_error(err, "spi_read message from Slave failed");

    /* Wait until Master Read completes */
    err = spi_wait_event();
    handle_error(err, ERR_INFO);

    /* Compare the transmitted message with the received message */
    validate_result = (uint8_t) memcmp(s_master_tx_buff, s_master_rx_buff, num_bytes);

    /* Wait 1ms for the Slave device to complete Read and Write operations */
    R_BSP_SoftwareDelay(DELAY_ONE_MS, BSP_DELAY_UNITS_MILLISECONDS);

    /* Master sends the validate result to Slave */
    err = spi_write(&g_spi_master_ctrl, (uint8_t *)&validate_result, ONE_BYTE, SPI_BIT_WIDTH_8_BITS);
    handle_error(err, "spi_write validate result to Slave failed");

    /* Wait until Master Write completes */
    err = spi_wait_event();
    handle_error(err, ERR_INFO);

    if (BUFF_EQUAL == validate_result)
    {
        /* Display Master's received message on the terminal */
        printf("\r\n\r\nMaster receives from Slave with the message: %s", (char *) s_master_rx_buff);
    }
    else
    {
        /* Return a parity error in case of a data mismatch */
        printf("\r\n\r\nReceived data does not match the transmitted data");
        handle_error(FSP_ERR_SPI_PARITY, ERR_INFO);
    }

    printf("\r\n\r\nWrite and Read operations are successful");
}

/*******************************************************************************************************************//**
 * @brief     This function performs WriteRead operation for Master.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void spi_write_read_operation(void)
{
    fsp_err_t err = FSP_SUCCESS;            /* Error status */
    uint32_t num_bytes = RESET_VALUE;       /* Number of bytes read from the terminal */

    /* Clean buffers */
    memset(&s_master_tx_buff[0], NULL_CHAR, (BUFFER_SIZE * BITS_TO_BYTES));
    memset(&s_master_rx_buff[0], NULL_CHAR, (BUFFER_SIZE * BITS_TO_BYTES));
    memset(&s_master_rx_validate_buff[0], NULL_CHAR, (BUFFER_SIZE * BITS_TO_BYTES));

    /* Input to Master buffer */
    printf("\r\n\r\nEnter text input for Master buffer. Data size should be less than 64 bytes."
           "\r\nUser input: ");
    while (0 == num_bytes)
    {
        if (uart_console_has_char())
        {
            user_input((char *)s_master_tx_buff, sizeof(s_master_tx_buff));
            num_bytes = strlen((char *)s_master_tx_buff);

            if (0 == num_bytes)
            {
                printf("\r\nNo input\r\n");
            }
        }
    }

    /* Master sends the message to Slave and receives the message from Slave */
    err = spi_write_read(&g_spi_master_ctrl, s_master_tx_buff, s_master_rx_buff, BUFFER_SIZE, SPI_BIT_WIDTH_32_BITS);
    handle_error(err, "spi_write_read for Master failed");

    /* Wait until Master WriteRead completes */
    err = spi_wait_event();
    handle_error(err, ERR_INFO);

    /* Wait 1ms for the Slave device to complete WriteRead operation */
    R_BSP_SoftwareDelay(DELAY_ONE_MS, BSP_DELAY_UNITS_MILLISECONDS);

    /* Display the message received from Slave */
    printf("\r\n\r\nMaster received from Slave with the message: %s", (char *) s_master_rx_buff);

    /* Master sends the received message back to Slave and receives the message echoed by Slave */
    err = spi_write_read(&g_spi_master_ctrl, s_master_rx_buff, s_master_rx_validate_buff, BUFFER_SIZE,
                         SPI_BIT_WIDTH_32_BITS);
    handle_error(err, "spi_write_read for Master failed");

    /* Wait until Master WriteRead completes */
    err = spi_wait_event();
    handle_error(err, ERR_INFO);

    /* Compare the transmitted message with the message echoed by Slave to validate */
    if (BUFF_EQUAL == memcmp(s_master_tx_buff, s_master_rx_validate_buff, num_bytes))
    {
        /* Display the message Slave received from Master */
        printf("\r\n\r\nSlave received from Master with the message: %s", (char *) s_master_rx_validate_buff);
    }
    else
    {
        /* Return a parity error in case of a data mismatch */
        printf("\r\n\r\nSlave received a message that does not match the one transmitted by Master");
        handle_error(FSP_ERR_SPI_PARITY, ERR_INFO);
    }

    printf("\r\n\r\nWriteRead operation is successful");
}

/*******************************************************************************************************************//**
 * @brief     This function waits for the SPI transfer completion event from Master.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Transfer completed successfully.
 * @retval    Any other error codes     Failed to complete the transfer.
 **********************************************************************************************************************/
static fsp_err_t spi_wait_event(void)
{
    fsp_err_t err = FSP_SUCCESS;
    uint32_t wait_count = MAX_COUNT;

    while (SPI_EVENT_TRANSFER_COMPLETE != g_master_event_flag)
    {
        wait_count--;
        if (MIN_COUNT >= wait_count)
        {
            /* Return a timeout error if SPI operation fails to complete */
            printf("\r\n\r\nSPI transfer timeout in Write/Read operation");
            err = FSP_ERR_TIMEOUT;
            break;
        }
        else if (SPI_EVENT_TRANSFER_ABORTED == g_master_event_flag)
        {
            printf("\r\n\r\nSPI transfer aborted in Write/Read operation");
            err = FSP_ERR_ABORTED;
            break;
        }
        else
        {
            /* Do nothing */
        }
        R_BSP_SoftwareDelay(DELAY_ONE_US, BSP_DELAY_UNITS_MICROSECONDS);
    }

    g_master_event_flag = (spi_event_t) RESET_VALUE;    /* Reset Master event flag */

    return err;
}

/*******************************************************************************************************************//**
 * @brief         This function reads a line of user input from stdin and removes trailing newline characters.
 * @param[in,out] buf                   Pointer to buffer where the input string is stored.
 * @param[in]     len                   Maximum number of characters to read (buffer size).
 * @retval        None.
 **********************************************************************************************************************/
static void user_input(char *buf, int len)
{
    fgets(buf, len, stdin);
    buf[strcspn(buf, "\r\n")] = '\0';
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
        printf("\r\n\r\n[ERR] %s", err_str);
        printf("\r\nReturned Error Code: 0x%x", (unsigned int)err);
        uart_console_flush();
        spi_deinit();
        __BKPT(0);
    }
}
