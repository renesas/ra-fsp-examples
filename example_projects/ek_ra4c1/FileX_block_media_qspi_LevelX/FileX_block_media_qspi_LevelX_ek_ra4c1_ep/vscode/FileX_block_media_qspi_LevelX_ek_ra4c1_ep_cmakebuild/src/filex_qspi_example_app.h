/***********************************************************************************************************************
 * File Name    : filex_qspi_example_app.h
 * Description  : Public interface for the FileX Block Media QSPI LevelX example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef FILEX_QSPI_EXAMPLE_APP_H_
#define FILEX_QSPI_EXAMPLE_APP_H_

#include "hal_data.h"

#define EP_VERSION      "1.0"

#define MODULE_NAME     "FileX Block Media QSPI LevelX"

#define BANNER_INFO     "\r\n********************************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module       *"\
                        "\r\n*   Example Project Version "EP_VERSION"                                                *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                                           *"\
                        "\r\n********************************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" module"

#define EP_INFO         "\r\n\r\nThe example project demonstrates how to use FileX Block Media QSPI with LevelX"\
                        "\r\non Renesas RA MCUs. The project performs various file operations (open, close,"\
                        "\r\nread, write, format, and erase) and adds timestamps to files on the QSPI flash,"\
                        "\r\nbased on user input from the terminal. Status information and error messages"\
                        "\r\nare displayed on the terminal."

#define EP_MENU         "\r\n\r\nMain menu:"\
                        "\r\n1. Enter 1 to erase QSPI flash device before using LevelX for the first time."\
                        "\r\n   It may take several minutes to complete."\
                        "\r\n2. Enter 2 to format media."\
                        "\r\n3. Enter 3 to create a text file on QSPI flash and write pre-defined data."\
                        "\r\n4. Enter 4 to create another text file on QSPI flash, write and read"\
                        "\r\n   pre-defined data. Compare the read and write data."\
                        "\r\nUser input: "

/* Single entry-point called in filex_thread_entry.c */
void filex_qspi_example_app_run(void);

#endif /* FILEX_QSPI_EXAMPLE_APP_H_ */
