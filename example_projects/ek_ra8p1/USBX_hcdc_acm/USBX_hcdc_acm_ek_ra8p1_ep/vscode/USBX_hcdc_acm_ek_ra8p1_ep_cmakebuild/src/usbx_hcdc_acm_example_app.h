/***********************************************************************************************************************
 * File Name    : usbx_hcdc_acm_example_app.h
 * Description  : Public interface for the USBX HCDC ACM example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef USBX_HCDC_ACM_EXAMPLE_APP_H_
#define USBX_HCDC_ACM_EXAMPLE_APP_H_

#define EP_VERSION      "1.0"

#define MODULE_NAME     "USBX_HCDC_ACM"

#define BANNER_INFO     "\r\n********************************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module                       *"\
                        "\r\n*   Example Project Version %s                                                *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                                           *"\
                        "\r\n********************************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" module\r\n"

#define EP_INFO         "\r\nThe example project demonstrates the basic functionality of USBX Host CDC ACM on Renesas"\
                        "\r\nRA MCUs based on Renesas FSP using Azure RTOS. Board 1 acts as a USB host running"\
                        "\r\nthe USBX HCDC ACM example project, while Board 2 acts as a USB peripheral running"\
                        "\r\nthe USBX PCDC ACM example project. The two boards are connected using an OTG"\
                        "\r\nUSB cable. The host sends data to the device, which echoes the data back to the host."\
                        "\r\nThe status of the example project is displayed on the terminal.\r\n"

/* Single entry-point called in usbx_hcdc_acm_thread_entry.c */
void usbx_hcdc_acm_example_app_run(void);

/* Function declaration */
void usbx_hcdc_acm_uninit(void);

#endif /* USBX_HCDC_ACM_EXAMPLE_APP_H_ */
