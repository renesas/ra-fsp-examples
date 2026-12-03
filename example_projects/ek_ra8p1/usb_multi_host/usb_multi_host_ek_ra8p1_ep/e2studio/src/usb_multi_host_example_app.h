/***********************************************************************************************************************
 * File Name    : usb_multi_host_example_app.h
 * Description  : Public interface for the USB Multi Host example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef USB_MULTI_HOST_EXAMPLE_APP_H_
#define USB_MULTI_HOST_EXAMPLE_APP_H_

#include "usb_multi_host_ep.h"

#define EP_VERSION      "1.0"

#define MODULE_NAME     "USB Multiple Host"

#define BANNER_INFO     "\r\n******************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module     *"\
                        "\r\n*   Example Project Version %s                                  *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                             *"\
                        "\r\n******************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" driver\r\n"

#define EP_INFO         "\r\nThe project demonstrates the basic functionalities of USB Host Composite"\
                        "\r\n(CDC and MSC) on Renesas RA MCUs based on Renesas FSP. This example project"\
                        "\r\nconfigures the RA MCU as a Host Communications Device Class (HCDC) and a Host"\
                        "\r\nMass Storage Class (HMSC). The EP presents menus that allow the user to"\
                        "\r\ncommunicate with both PMSC and PCDC devices. The usb_composite EP can be used"\
                        "\r\nto demonstrate both device classes in this USB Multi Host EP. For HCDC"\
                        "\r\noperation, the host prompts the user to input text for transfer to the PCDC"\
                        "\r\ndevice and retrieves echoed data from the PCDC device. For HMSC operation,"\
                        "\r\nthe EP performs file operations such as creating, writing, reading, and"\
                        "\r\ndeleting a file, and USB-specific operations such as formatting, ejecting, and"\
                        "\r\nreinitializing a USB drive."\
                        "\r\n\r\nIf only the CDC device is connected or only the MSC device is connected,"\
                        "\r\nthe EP provides the corresponding operation: HCDC operation or HMSC operation.\r\n"

#define HCDC_MENU       "\r\n\r\nHCDC menu:"\
                        "\r\n1. Write and read CDC data"

#define HMSC_MENU       "\r\n\r\nHMSC menu:"\
                        "\r\n2. Format the USB drive"\
                        "\r\n3. Write and read 10 KB in "FILE_NAME" file"\
                        "\r\n4. Delete the created file"\
                        "\r\n5. Safely eject the USB drive"

/* Single entry-point called in usb_common_thread_entry.c */
void usb_common_thread_entry_run(void);

/* Single entry-point called in usb_hcdc_thread_entry.c */
void usb_hcdc_thread_entry_run(void);

/* Single entry-point called in usb_hmsc_thread_entry.c */
void usb_hmsc_thread_entry_run(void);

/* Function declaration */
bool handle_user_input(void);

#endif /* USB_MULTI_HOST_EXAMPLE_APP_H_ */
