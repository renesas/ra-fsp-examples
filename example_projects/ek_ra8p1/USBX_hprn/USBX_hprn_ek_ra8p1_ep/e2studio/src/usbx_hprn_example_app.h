/***********************************************************************************************************************
 * File Name    : usbx_hprn_example_app.h
 * Description  : Public interface for the USBX HPRN example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef USBX_HPRN_EXAMPLE_APP_H_
#define USBX_HPRN_EXAMPLE_APP_H_

#define EP_VERSION      "1.0"

#define MODULE_NAME     "USBX_HPRN"

#define BANNER_INFO     "\r\n********************************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module                           *"\
                        "\r\n*   Example Project Version %s                                                *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                                           *"\
                        "\r\n********************************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" module\r\n"

#define EP_INFO         "\r\nThe example project demonstrates the basic functionality of the USBX Host"\
                        "\r\nPrinter (HPRN) class on Renesas RA MCUs using Azure RTOS and Renesas FSP."\
                        "\r\nThe RA board acts as a USB host to communicate with a connected printer and"\
                        "\r\nprint a test page. The application status is displayed on the terminal."

#define EP_GUIDE        "Enter any character and press Enter to print the test page"\
                        "\r\n      User input: "

/* Single entry-point called in usbx_hprn_thread_entry.c */
void usbx_hprn_example_app_run(void);

/* Function declaration */
void usbx_hprn_uninit(void);

#endif /* USBX_HPRN_EXAMPLE_APP_H_ */
