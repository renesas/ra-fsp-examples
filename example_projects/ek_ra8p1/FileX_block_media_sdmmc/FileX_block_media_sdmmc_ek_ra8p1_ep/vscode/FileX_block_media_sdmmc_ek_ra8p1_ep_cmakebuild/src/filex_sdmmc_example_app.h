/***********************************************************************************************************************
 * File Name    : filex_sdmmc_example_app.h
 * Description  : Public interface for the FileX Block Media SDMMC example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef FILEX_SDMMC_EXAMPLE_APP_H_
#define FILEX_SDMMC_EXAMPLE_APP_H_

#include "hal_data.h"

#define EP_VERSION      "1.0"

#define MODULE_NAME     "FileX Block Media SDMMC"

#define BANNER_INFO     "\r\n********************************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module             *"\
                        "\r\n*   Example Project Version "EP_VERSION"                                                *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                                           *"\
                        "\r\n********************************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" module"

#define EP_INFO         "\r\n\r\nThe example project demonstrates the operation of a FileX interface on block"\
		                "\r\nmedia over SDHI driver on RA MCU. The project performs various file operations"\
		                "\r\n(open, close, read, write, format), and optionally adding time stamp to the"\
		                "\r\nfile, while creating the file on the "CARD_TYPE". The terminal is used as user"\
		                "\r\ninterface. Error and info messages will be printed on the terminal."

#define EP_MENU         "\r\n\r\nMain menu:"\
                        "\r\n1.Format "CARD_TYPE"."\
                        "\r\n2.Create a directory on "CARD_TYPE", create a text file inside the directory,"\
                        "\r\n  then write and read pre-defined data."\
                        "\r\n3.Display "CARD_TYPE" content."\
                        "\r\nUser input:\r\n"

/* Macro for used card */
#if defined (BOARD_RA8T1_MCK) || defined (BOARD_RA8T2_MCK)
#define CARD_TYPE       "MicroSD card"
#else
#define CARD_TYPE       "SD card"
#endif /* Specific board */

/* Single entry-point called in filex_thread_entry.c */
void filex_sdmmc_example_app_run(void);

#endif /* FILEX_SDMMC_EXAMPLE_APP_H_ */
