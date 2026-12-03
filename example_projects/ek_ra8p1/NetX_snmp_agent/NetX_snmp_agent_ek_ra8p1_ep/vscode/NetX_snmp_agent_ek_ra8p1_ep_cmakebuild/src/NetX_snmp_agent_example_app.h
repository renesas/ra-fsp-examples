/***********************************************************************************************************************
 * File Name    : NetX_snmp_agent_example_app.h
 * Description  : Public interface for the NetX SNMP agent example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef NETX_SNMP_AGENT_EXAMPLE_APP_H_
#define NETX_SNMP_AGENT_EXAMPLE_APP_H_

#define EP_VERSION      "1.0"

#define MODULE_NAME     "NetX_snmp_agent"

#define BANNER_INFO     "\r\n********************************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module                     *"\
                        "\r\n*   Example Project Version %s                                                *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                                           *"\
                        "\r\n********************************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" module\r\n"

#define EP_INFO         "\r\nThe example project demonstrates the basic functionality of the NetX Duo SNMP"\
                        "\r\nagent with an Ethernet driver on Renesas RA MCUs based on Renesas FSP using"\
                        "\r\nAzure RTOS. The SNMP agent responds to the commands of an SNMP manager and"\
                        "\r\nsends event-driven traps. The DHCP client obtains an IP address from a DHCP"\
                        "\r\nserver. When any key is pressed on the terminal, the agent sends an SNMP"\
                        "\r\ntrapv2 event to the manager. Status information and error messages are"\
                        "\r\ndisplayed on the terminal.\r\n"

#define EP_MENU         "\r\n\r\nPress any key to send trap."\
                        "\r\nUser input: "

/* Single entry-point called in snmp_thread_entry.c */
void snmp_thread_entry_run(void);

#endif /* NETX_SNMP_AGENT_EXAMPLE_APP_H_ */
