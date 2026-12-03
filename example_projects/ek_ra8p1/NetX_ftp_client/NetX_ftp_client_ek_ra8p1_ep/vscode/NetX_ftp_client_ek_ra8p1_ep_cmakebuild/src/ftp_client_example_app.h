/***********************************************************************************************************************
 * File Name    : ftp_client_example_app.h
 * Description  : Public interface for the NetX FTP Client example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef FTP_CLIENT_EXAMPLE_APP_H_
#define FTP_CLIENT_EXAMPLE_APP_H_

#include "ftp_client_ep.h"

#define EP_VERSION           "1.0"

#define MODULE_NAME          "NetX_ftp_client"

#define BANNER_INFO          "\r\n******************************************************************"\
                             "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module       *"\
                             "\r\n*   Example Project Version "EP_VERSION\
                             "                                  *"\
                             "\r\n*   Flex Software Pack Version %d.%d.%d                             *"\
                             "\r\n******************************************************************"\
                             "\r\nRefer to readme.txt file for more details on Example Project and"\
                             "\r\nFSP User's Manual for more information about "MODULE_NAME" driver"

#define EP_INFO              "\r\n\r\nThe example project demonstrates the basic functionality of the"\
                             "\r\nNetX Duo FTP Client with an Ethernet driver on Renesas RA MCUs using"\
                             "\r\nAzure RTOS and Renesas FSP. It establishes a connection to an FTP Server"\
                             "\r\nand performs read and write operations on the currently opened file."\
                             "\r\nStatus messages and other relevant data are displayed on the terminal."

/* Single entry-point called in ftp_client_thread_entry.c */
void ftp_client_thread_entry_run(void);

#endif /* FTP_CLIENT_EXAMPLE_APP_H_ */
