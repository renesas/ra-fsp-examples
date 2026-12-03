/***********************************************************************************************************************
 * File Name    : ftp_server_example_app.c
 * Description  : Example application layer for the NetX FTP Server EP.
 *                - All printing goes through the terminal library (terminal.c), which prints it via printf
 *                  (routed to UART through the console library).
 *                - ftp_server_thread_entry calls a single function: ftp_server_thread_entry_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "ftp_server_thread.h"
#include "ftp_server_example_app.h"

/* Private variables */
static bool s_b_print_bytes = false;
static ULONG s_printed_sent_bytes = RESET_VALUE;
static ULONG s_printed_received_bytes = RESET_VALUE;

/* Private functions */
static void file_data_view(void);
static void dir_entries_print(void);
static void client_event_handle(void);

/*******************************************************************************************************************//**
 * @brief     FTP Server Thread entry-point for the NetX FTP Server example application.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void ftp_server_thread_entry_run(void)
{
    UINT status = NX_SUCCESS;
    ULONG server_ip = G_IP0_ADDRESS;

    /* Wait for the terminal thread to be ready before printing */
    term_thread_init_check();

    /* Print the EP banner and info */
    term_print_data(TERM_OP_MSG_BANNER, RESET_VALUE, NULL);

    /* Initialize FileX module for storage on FTP Server */
    status = filex_init();
    if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("filex_init failed.");
        ERROR_TRAP(status);
        return;
    }

    /* Initialize NetX */
    status = nx_common_init();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("nx_common_init failed.");
        ERROR_TRAP(status);
        return;
    }

    /* Wait for the Ethernet link to be enabled */
    status = ip_link_check();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ip_link_check failed.");
        ERROR_TRAP(status);
        return;
    }

    /* Create FTP Server */
    status = ftp_server_init();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ftp_server_init failed.");
        ERROR_TRAP(status);
        return;
    }

    /* Start FTP Server */
    status = ftp_server_start();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ftp_server_start failed.");
        ERROR_TRAP(status);
        return;
    }

    /* Alert the user to perform the FTP related operations */
    PRINT_INFO_STR("FTP Server started and ready to use!");

    /* Print the IP address of the FTP Server */
    term_print_data(TERM_OP_MSG_SERVER_IP, sizeof(server_ip), &server_ip);

    /* Print the EP guide */
    term_print_data(TERM_OP_MSG_GUIDE, sizeof(EP_GUIDE_1), EP_GUIDE_1);

    while (true)
    {
        /* Check for the file name entered by the user to view the data of the file */
        file_data_view();

        /* Check the client that logged in or out */
        client_event_handle();

        tx_thread_sleep(1);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function checks for a file name entered by the user and prints the data of that file.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void file_data_view(void)
{
    UINT status = TX_SUCCESS;
    size_t length = RESET_VALUE;
    CHAR input_buff[TERM_IP_MAX_SIZE] = {NULL_CHAR};
    CHAR file_data[FILE_DATA_BUF_SIZE] = {NULL_CHAR};

    status = term_ip_get(input_buff, sizeof(input_buff));
    if (TX_SUCCESS != status)
    {
        /* No file name entered */
        return;
    }

    /* A name that can not be a file name of the storage is handled like a file that does not exist */
    length = strlen(input_buff);
    if ((MIN_FILE_NAME_LENGTH < length) && (FX_MAX_SHORT_NAME_LEN >= length))
    {
        status = ftp_file_data_read(input_buff, file_data, sizeof(file_data));
    }
    else
    {
        status = FX_NOT_FOUND;
    }

    if (FX_SUCCESS == status)
    {
        term_print_data(TERM_OP_MSG_FILE_DATA, sizeof(FILE_DATA_TITLE), FILE_DATA_TITLE);
        term_print_data(TERM_OP_MSG_FILE_DATA, (uint32_t)(strlen(file_data) + 1U), file_data);
        term_print_data(TERM_OP_MSG_GUIDE, sizeof(EP_GUIDE_2), EP_GUIDE_2);
    }
    else if (FX_NOT_FOUND == status)
    {
        /* The file name is wrong, display the files of the directory instead */
        dir_entries_print();
        term_print_data(TERM_OP_MSG_GUIDE, sizeof(EP_GUIDE_2), EP_GUIDE_2);
    }
    else
    {
        PRINT_ERR_STR("ftp_file_data_read failed.");
        ERROR_TRAP(status);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function prints the names of the files in the directory of the storage device.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void dir_entries_print(void)
{
    UINT status = FX_SUCCESS;
    CHAR * p_entry_name = NULL;

    PRINT_INFO_STR("The file does not exist, the files in the directory are:");

    status = ftp_dir_entry_get(true, &p_entry_name);
    while (FX_SUCCESS == status)
    {
        term_print_data(TERM_OP_MSG_FILE_DATA, (uint32_t)(strlen(p_entry_name) + 1U), p_entry_name);
        status = ftp_dir_entry_get(false, &p_entry_name);
    }

    if (FX_NO_MORE_ENTRIES != status)
    {
        PRINT_ERR_STR("ftp_dir_entry_get failed.");
        ERROR_TRAP(status);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function prints the log-in and log-out of an FTP client and the number of transferred bytes.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void client_event_handle(void)
{
    UINT status = TX_SUCCESS;
    ULONG client_events = RESET_VALUE;
    ULONG sent_bytes = RESET_VALUE;
    ULONG received_bytes = RESET_VALUE;

    status = ftp_client_event_get(&client_events);
    if (TX_SUCCESS != status)
    {
        PRINT_ERR_STR("ftp_client_event_get failed.");
        ERROR_TRAP(status);
        return;
    }

    if (0U != (LOGIN_NOTIFY_FLAG & client_events))
    {
        PRINT_INFO_STR("Client logged in");
        term_print_data(TERM_OP_MSG_CLIENT_IP, sizeof(g_client_info.ip_address), &g_client_info.ip_address);
        term_print_data(TERM_OP_MSG_CLIENT_PORT, sizeof(g_client_info.port), &g_client_info.port);

        /* Print the number of transferred bytes at least once for each login */
        s_b_print_bytes = true;
    }

    if (0U != (LOGOUT_NOTIFY_FLAG & client_events))
    {
        PRINT_INFO_STR("Client logged out");
        term_print_data(TERM_OP_MSG_CLIENT_IP, sizeof(g_client_info.ip_address), &g_client_info.ip_address);
        term_print_data(TERM_OP_MSG_CLIENT_PORT, sizeof(g_client_info.port), &g_client_info.port);

        /* Keep the files of the client in the flash */
        status = filex_media_flush();
        if (FX_SUCCESS != status)
        {
            PRINT_ERR_STR("filex_media_flush failed.");
            ERROR_TRAP(status);
            return;
        }
    }

    /* Print the number of bytes transferred while a client is logged in, when they change */
    if (0U != (LOGIN_EVENT_FLAG & client_events))
    {
        sent_bytes = g_ftp_server0.nx_ftp_server_total_bytes_sent;
        received_bytes = g_ftp_server0.nx_ftp_server_total_bytes_received;
        if (s_b_print_bytes || (s_printed_sent_bytes != sent_bytes) || (s_printed_received_bytes != received_bytes))
        {
            term_print_data(TERM_OP_MSG_BYTES_SENT, sizeof(sent_bytes), &sent_bytes);
            term_print_data(TERM_OP_MSG_BYTES_RECEIVED, sizeof(received_bytes), &received_bytes);
            s_printed_sent_bytes = sent_bytes;
            s_printed_received_bytes = received_bytes;
            s_b_print_bytes = false;
        }
    }
}
