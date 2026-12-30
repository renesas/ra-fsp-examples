/***********************************************************************************************************************
 * File Name    : forwarding_example.h
 * Description  : Contains function declarations for the Forwarding example application.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#ifndef FORWARDING_EXAMPLE_H_
#define FORWARDING_EXAMPLE_H_

#define EP_VERSION      ("1.0")
#define MODULE_NAME     "layer3_switch"
#define BANNER_INFO     "\r\n*********************************************************************"\
                        "\r\n*   Renesas FSP Example Project for " MODULE_NAME " Module            *"\
                        "\r\n*   Example Project Version %s                                     *"\
                        "\r\n*   Flex Software Pack Version  %d.%d.%d                               *"\
                        "\r\n*********************************************************************"\
                        "\r\nRefer to README.md file for more details on Example Project and" \
                        "\r\nFSP User's Manual for more information about " MODULE_NAME " module\r\n"

#define EP_INFO         "\r\nThis example demonstrates frame forwarding with the internal Layer 3 Switch (L3 Switch)" \
                        "\r\nof the RA MCU. The CPU repeatedly sends four frames (A, B, C, D). The L3 Switch" \
                        "\r\nforwards each frame to Port 0, to Port 1, to both ports, or rejects it, according to" \
                        "\r\nthe forwarding table (MAC, VLAN, Layer 3, or Layer 3 routing) selected on the serial" \
                        "\r\nconsole. The Layer 3 routing table also decrements the TTL and rewrites the MAC" \
                        "\r\naddresses and the VLAN ID of the frames. The frames counted by each Ethernet port show" \
                        "\r\nthe result. A second board in the Watch mode prints the headers of the received frames.\r\n\r\n"

void forwarding_example_entry(void);

#endif /* FORWARDING_EXAMPLE_H_ */
