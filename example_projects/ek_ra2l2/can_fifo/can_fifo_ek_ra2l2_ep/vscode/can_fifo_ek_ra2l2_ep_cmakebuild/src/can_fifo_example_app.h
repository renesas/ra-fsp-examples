/***********************************************************************************************************************
 * File Name    : can_fifo_example_app.h
 * Description  : Public interface for the CAN FIFO example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef CAN_FIFO_EXAMPLE_APP_H_
#define CAN_FIFO_EXAMPLE_APP_H_

#define EP_VERSION      "1.1"

#define MODULE_NAME     "r_can"

#define BANNER_INFO     "\r\n******************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module                 *"\
                        "\r\n*   Example Project Version "EP_VERSION"                                  *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                             *"\
                        "\r\n******************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" driver\r\n"

#define EP_INFO         "\r\nThe example project demonstrates the basic functionalities of CAN running with"\
                        "\r\nFIFO support on Renesas RA MCUs using two RA boards. On Board 1, press any key"\
                        "\r\non the terminal to send a remote frame to Board 2 to request data. When"\
                        "\r\nreceiving a remote frame, Board 2 will send four messages back-to-back to"\
                        "\r\nBoard 1. Board 1 receives the data and displays it on the terminal. On"\
                        "\r\nsuccessful comparison of the data, Board 1 will transmit a data frame to"\
                        "\r\nBoard 2 as an acknowledgment. Error messages and information will be printed"\
                        "\r\non the terminal.\r\n"

#define EP_GUIDE        "\r\nTo start CAN reception, press any key on the terminal.\r\n"

/* Single entry-point called in hal_entry.c */
void can_fifo_example_app_run(void);

#endif /* CAN_FIFO_EXAMPLE_APP_H_ */
