/***********************************************************************************************************************
 * File Name    : NetX_sntp_client_example_app.h
 * Description  : Public interface for the NetX SNTP client example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef NETX_SNTP_CLIENT_EXAMPLE_APP_H_
#define NETX_SNTP_CLIENT_EXAMPLE_APP_H_

#define EP_VERSION      "1.0"

#define MODULE_NAME     "NetX_sntp_client"

#define BANNER_INFO     "\r\n********************************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module                    *"\
                        "\r\n*   Example Project Version %s                                                *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                                           *"\
                        "\r\n********************************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" driver\r\n"

#define EP_INFO         "\r\nThe example project demonstrates the basic functionality of the NetX Duo SNTP"\
                        "\r\nclient with an Ethernet driver on Renesas RA MCUs based on Renesas FSP using"\
                        "\r\nAzure RTOS. The MCU internal RTC is used for the system time and the DHCP"\
                        "\r\nclient obtains an IP address from a DHCP server. The SNTP client resolves the"\
                        "\r\nSNTP server IP address through the DNS client and requests the server to"\
                        "\r\nprovide network time updates. On receiving a network time, the MCU internal"\
                        "\r\nRTC time is read and compared with it. The RTC time is updated if there is"\
                        "\r\nany difference. Status information and error messages are displayed on the"\
                        "\r\nterminal.\r\n"

/* Single entry-point called in sntp_client_thread_entry.c */
void sntp_client_thread_entry_run(void);

#endif /* NETX_SNTP_CLIENT_EXAMPLE_APP_H_ */
