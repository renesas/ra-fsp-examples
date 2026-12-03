/***********************************************************************************************************************
 * File Name    : ftp_client_example_app.c
 * Description  : Example application layer for the NetX FTP Client EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - ftp_client_thread_entry calls a single function: ftp_client_thread_entry_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "ftp_client_thread.h"
#include "ftp_client_example_app.h"

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the NetX FTP Client example application.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void ftp_client_thread_entry_run(void)
{
    UINT status = NX_SUCCESS;

    /* Initialize the Terminal Thread */
    term_thread_init_check();

    /* Print EP and banner info */
    term_print_data(TERM_OP_MSG_BANNER, RESET_VALUE, NULL);

    /* Initialize NetX */
    status = nx_common_init();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("nx_common_init failed.");
        ERROR_TRAP(status);
        return;
    }

    /* Initialize FTP Client */
    status = ftp_client_init();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ftp_client_init failed.");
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
    PRINT_INFO_STR("Network initialization completed successfully!");

    /* Fill the file buffer with 'file data' */
    fill_ftp_file_buffer();
    PRINT_INFO_STR("File data prepared successfully!");

    /* Connect to the FTP Server */
    PRINT_INFO_STR("FTP Client connecting to server...");
    status = ftp_client_connect();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ftp_client_connect failed.");
        ERROR_TRAP(status);
        return;
    }

    /* Open the FTP file for writing */
    PRINT_INFO_STR("FTP Client opening file for writing....");
    status = ftp_file_open(NX_FTP_OPEN_FOR_WRITE);
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ftp_file_open failed.");
        ERROR_TRAP(status);
        return;
    }

    /* Write the file buffer to the opened file */
    status = ftp_file_write();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ftp_file_write failed.");
        ERROR_TRAP(status);
        return;
    }
    PRINT_INFO_STR("FTP Client file write completed successfully!");

    /* Close the file */
    PRINT_INFO_STR("FTP Client closing the file....");
    status = ftp_file_close();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ftp_file_close failed.");
        ERROR_TRAP(status);
        return;
    }

    /* Open the same file for reading */
    PRINT_INFO_STR("FTP Client opening the same file for reading....");
    status = ftp_file_open(NX_FTP_OPEN_FOR_READ);
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ftp_file_open failed.");
        ERROR_TRAP(status);
        return;
    }

    /* Read the file until the end of the file */
    status = ftp_file_read();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ftp_file_read failed.");
        ERROR_TRAP(status);
        return;
    }
    PRINT_INFO_STR("FTP Client file read completed successfully!");

    /* Close the file again */
    PRINT_INFO_STR("FTP Client closing the file again....");
    status = ftp_file_close();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ftp_file_close failed.");
        ERROR_TRAP(status);
        return;
    }

    /* Disconnect from the FTP Server */
    PRINT_INFO_STR("FTP Client disconnecting....");
    status = ftp_client_disconnect();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ftp_client_disconnect failed.");
        ERROR_TRAP(status);
        return;
    }

    /* Delete the FTP Client */
    status = ftp_client_delete();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ftp_client_delete failed.");
        ERROR_TRAP(status);
        return;
    }
    PRINT_INFO_STR("FTP Client EP deleted...");
    PRINT_INFO_STR("FTP Client EP operation completed successfully!");

    while (true)
    {
        tx_thread_sleep(1);
    }
}
