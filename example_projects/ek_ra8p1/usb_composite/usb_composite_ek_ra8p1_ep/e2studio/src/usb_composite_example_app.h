/***********************************************************************************************************************
 * File Name    : usb_composite_example_app.h
 * Description  : Public interface for the USB Composite example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef USB_COMPOSITE_EXAMPLE_APP_H_
#define USB_COMPOSITE_EXAMPLE_APP_H_

#include "usb_composite_ep.h"

#define EP_VERSION      "1.0"

#define MODULE_NAME     "r_usb_composite"

#define BANNER_INFO     "\r\n********************************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module                     *"\
                        "\r\n*   Example Project Version %s                                                *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                                           *"\
                        "\r\n********************************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" driver\r\n"

#define EP_INFO         "\r\nThe example project demonstrates the basic functionality of USB Composite on"\
                        "\r\nRenesas RA MCUs based on Renesas FSP using FreeRTOS. The MCU is configured as"\
                        "\r\na CDC device as well as a Mass Storage device. Tera Term is used to communicate"\
                        "\r\nwith the CDC interface of the MCU, and the data written in Tera Term is echoed"\
                        "\r\nback by the RA board. At the same time, the user can read/write data from/to"\
                        "\r\nthe Mass Storage device using the host machine. When the host sets or changes"\
                        "\r\nthe control line state, the on-board LED will be toggled. Information and error"\
                        "\r\nmessages will be printed on the terminal.\r\n"

/* Single entry-point called in usb_composite_thread_entry.c */
void usb_composite_thread_entry_run(void);

#endif /* USB_COMPOSITE_EXAMPLE_APP_H_ */
