/***********************************************************************************************************************
 * File Name    : dual_port_example_app.h
 * Description  : Public interface for the FreeRTOS+TCP dual port example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef DUAL_PORT_EXAMPLE_APP_H_
#define DUAL_PORT_EXAMPLE_APP_H_

#include "dual_port_ep.h"

#define EP_VERSION      "1.0"

#define MODULE_NAME     "Ethernet using FreeRTOS+TCP"

#define BANNER_INFO     "\r\n********************************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module         *"\
                        "\r\n*   Example Project Version %s                                                *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                                           *"\
                        "\r\n********************************************************************************"\
                        "\r\nRefer to the README.md for the Example Project documentation and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME"\r\n"

#define EP_INFO         "\r\nThe example project demonstrates dual Ethernet interfaces on the RA MCU using"\
                        "\r\nthe FreeRTOS+TCP stack. Each interface (ETH0 and ETH1) obtains its network"\
                        "\r\nconfiguration via DHCP. After the network is established, the system resolves"\
                        "\r\ngoogle.com using DNS and sends a ping to verify connectivity. The application"\
                        "\r\nthen runs two TCP echo servers on different ports. On the PC side, a Python"\
                        "\r\nscript acts as a TCP client, allowing the user to select the IP address and"\
                        "\r\nport to send data and receive the echoed response. Information and error"\
                        "\r\nmessages are displayed on the terminal.\r\n"

/* Single entry-point called in dual_port_example_thread_entry.c */
void dual_port_example_app_run(void);

#endif /* DUAL_PORT_EXAMPLE_APP_H_ */
