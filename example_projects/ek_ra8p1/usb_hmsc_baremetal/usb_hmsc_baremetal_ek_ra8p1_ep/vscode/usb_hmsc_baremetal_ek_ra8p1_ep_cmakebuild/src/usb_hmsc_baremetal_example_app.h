/***********************************************************************************************************************
 * File Name    : usb_hmsc_baremetal_example_app.h
 * Description  : Public interface for the USB HMSC Baremetal example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef USB_HMSC_BAREMETAL_EXAMPLE_APP_H_
#define USB_HMSC_BAREMETAL_EXAMPLE_APP_H_

#define EP_VERSION      "1.0"

#define MODULE_NAME     "USB HMSC Baremetal"

#define BANNER_INFO     "\r\n********************************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module                  *"\
                        "\r\n*   Example Project Version %s                                                *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                                           *"\
                        "\r\n********************************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" driver\r\n"

#define EP_INFO         "\r\nThe example project demonstrates basic functionalities of USB Host Mass Storage"\
                        "\r\nClass (HMSC) driver with FreeRTOS+FAT file system using baremetal on Renesas RA MCUs"\
                        "\r\nbased on Renesas FSP. It uses the underlying block media driver which utilizes USB HMSC"\
                        "\r\ndriver to perform file operations on the USB storage devices. Information and error"\
                        "\r\nmessages will be printed on the terminal.\r\n"

#define EP_MENU         "\r\n\r\nMain menu:"\
                        "\r\n1. Write to the file"\
                        "\r\n2. Read from the file"\
                        "\r\n3. Format the USB drive"\
                        "\r\n4. Safely eject the USB drive"\
                        "\r\n5. Initialize FreeRTOS+FAT (Valid only after safely ejecting the USB drive)"\
                        "\r\nUser input: "

/* Single entry-point called in hal_entry.c */
void usb_hmsc_baremetal_example_app_run(void);

#endif /* USB_HMSC_BAREMETAL_EXAMPLE_APP_H_ */
