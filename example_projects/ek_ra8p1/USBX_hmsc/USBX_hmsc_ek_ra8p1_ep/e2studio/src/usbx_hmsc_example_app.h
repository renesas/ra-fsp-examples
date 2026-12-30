/***********************************************************************************************************************
 * File Name    : usbx_hmsc_example_app.h
 * Description  : Public interface for the USBX HMSC example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef USBX_HMSC_EXAMPLE_APP_H_
#define USBX_HMSC_EXAMPLE_APP_H_

#define EP_VERSION      "1.0"

#define MODULE_NAME     "USBX_HMSC"

#define BANNER_INFO     "\r\n********************************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module                           *"\
                        "\r\n*   Example Project Version %s                                                *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                                           *"\
                        "\r\n********************************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" module\r\n"

#define EP_INFO         "\r\nThe example project demonstrates the basic functionality of USBX Host Mass Storage"\
                        "\r\nClass (HMSC) driver with Azure RTOS and the FileX file system on Renesas RA MCUs"\
                        "\r\nbased on Renesas FSP. The FileX interface in USBX uses the underlying USBX HMSC"\
                        "\r\ndriver to perform various file operations on USB storage devices based on user input"\
                        "\r\nfrom the menu. The application status is displayed on the terminal."

#define EP_MENU         "\r\n\r\nMain menu:"\
                        "\r\n1. Enter 1 to create a directory and a text file on the disk."\
                        "\r\n2. Enter 2 to write predefined data to the text file."\
                        "\r\n3. Enter 3 to read and compare the data from the file."\
                        "\r\n4. Enter 4 to display the current working directory contents."\
                        "\r\n5. Enter 5 to safely eject the USB flash drive."\
                        "\r\nUser input: "

/* Single entry-point called in usbx_hmsc_thread_entry.c */
void usbx_hmsc_example_app_run(void);

/* Function declaration */
void usbx_hmsc_uninit(void);

#endif /* USBX_HMSC_EXAMPLE_APP_H_ */
