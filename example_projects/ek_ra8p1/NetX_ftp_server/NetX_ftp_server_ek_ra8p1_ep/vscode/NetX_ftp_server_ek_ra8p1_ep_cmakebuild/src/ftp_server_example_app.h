/***********************************************************************************************************************
 * File Name    : ftp_server_example_app.h
 * Description  : Public interface for the NetX FTP Server example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef FTP_SERVER_EXAMPLE_APP_H_
#define FTP_SERVER_EXAMPLE_APP_H_

#include "ftp_server_ep.h"

#define EP_VERSION            "1.0"

#define MODULE_NAME           "NetX_ftp_server"

#define BANNER_INFO           "\r\n******************************************************************"\
                              "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module       *"\
                              "\r\n*   Example Project Version "EP_VERSION\
                              "                                  *"\
                              "\r\n*   Flex Software Pack Version %d.%d.%d                             *"\
                              "\r\n******************************************************************"\
                              "\r\nRefer to readme.txt file for more details on Example Project and"\
                              "\r\nFSP User's Manual for more information about "MODULE_NAME" driver"

#define EP_INFO               "\r\n\r\nThe example project demonstrates the basic functionality of NetX Duo FTP Server"\
                              "\r\nwith an Ethernet driver on Renesas RA MCUs based on Renesas FSP using"\
                              "\r\nAzure RTOS. After the FTP Server is created, the user can communicate with it"\
                              "\r\nfrom an FTP Client machine. On successful completion of each operation, the"\
                              "\r\nsuccess status is displayed on the terminal. Error and info messages will be"\
                              "\r\nprinted on the terminal."

#define EP_GUIDE_1            "\r\nFiles can be transferred or managed by connecting an FTP client to the FTP Server."\
                              "\r\nThe data content of a file can be viewed by inputting file name to the terminal.\r\n"
#define EP_GUIDE_2            "\r\nInput file name to terminal to view data content in file.\r\n"

#define FILE_DATA_TITLE       "\r\n\r\nFile data is:"

/* Single entry-point called in ftp_server_thread_entry.c */
void ftp_server_thread_entry_run(void);

#endif /* FTP_SERVER_EXAMPLE_APP_H_ */
