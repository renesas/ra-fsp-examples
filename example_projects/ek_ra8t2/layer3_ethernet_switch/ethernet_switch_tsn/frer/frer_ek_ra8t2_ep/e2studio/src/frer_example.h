/***********************************************************************************************************************
 * File Name    : frer_example.h
 * Description  : Contains function declarations for the FRER example application.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#ifndef FRER_EXAMPLE_H_
#define FRER_EXAMPLE_H_

#define EP_VERSION      ("1.0")
#define MODULE_NAME     "layer3_switch"
#define BANNER_INFO     "\r\n*********************************************************************"\
                        "\r\n*   Renesas FSP Example Project for " MODULE_NAME " Module            *"\
                        "\r\n*   Example Project Version %s                                     *"\
                        "\r\n*   Flex Software Pack Version  %d.%d.%d                               *"\
                        "\r\n*********************************************************************"\
                        "\r\nRefer to README.md file for more details on Example Project and" \
                        "\r\nFSP User's Manual for more information about " MODULE_NAME " module\r\n"

#define EP_INFO         "\r\nThis example demonstrates IEEE 802.1CB Frame Replication and Elimination for" \
                        "\r\nReliability (FRER) on the RA MCU using the internal Layer 3 Switch (L3 Switch)." \
                        "\r\nThe same project runs on two RA boards connected back-to-back over two" \
                        "\r\nEthernet cables. The role of each board (Sender or Receiver) is selected on the" \
                        "\r\nserial console after reset.\r\n\r\n"

void frer_example_entry(void);

#endif /* FRER_EXAMPLE_H_ */
