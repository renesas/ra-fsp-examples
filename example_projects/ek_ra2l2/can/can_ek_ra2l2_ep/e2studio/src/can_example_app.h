/***********************************************************************************************************************
 * File Name    : can_example_app.h
 * Description  : Public interface for the CAN example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef CAN_EXAMPLE_APP_H_
#define CAN_EXAMPLE_APP_H_

#define EP_VERSION      "1.1"

#define MODULE_NAME     "r_can"

#define BANNER_INFO     "\r\n******************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module                 *"\
                        "\r\n*   Example Project Version "EP_VERSION"                                  *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                             *"\
                        "\r\n******************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" driver\r\n"

#define EP_INFO         "\r\nThe example project demonstrates the basic functionality of the CAN module on"\
                        "\r\nRenesas RA MCUs using two RA boards. Pressing any key on the terminal triggers"\
                        "\r\ndata transmission from Board 1 to Board 2. On reception, Board 2 displays the"\
                        "\r\nreceived data on the terminal and then transmits the framed data back to"\
                        "\r\nBoard 1. On successful transmission, Board 1 prints the data on the terminal.\r\n"

#define EP_GUIDE        "\r\nTo start CAN transmission, press any key on the terminal.\r\n"

/* Single entry-point called in hal_entry.c */
void can_example_app_run(void);

#endif /* CAN_EXAMPLE_APP_H_ */
