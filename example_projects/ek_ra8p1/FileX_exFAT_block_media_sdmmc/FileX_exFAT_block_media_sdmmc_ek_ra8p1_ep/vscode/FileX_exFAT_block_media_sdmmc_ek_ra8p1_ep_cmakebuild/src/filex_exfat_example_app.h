/***********************************************************************************************************************
 * File Name    : filex_exfat_example_app.h
 * Description  : Public interface for the FileX exFAT Block Media SDMMC example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef FILEX_EXFAT_EXAMPLE_APP_H_
#define FILEX_EXFAT_EXAMPLE_APP_H_

#define EP_VERSION      "1.0"

#define MODULE_NAME     "FileX Block Media SDMMC"

#define BANNER_INFO     "\r\n********************************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module             *"\
                        "\r\n*   Example Project Version "EP_VERSION"                                                *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                                           *"\
                        "\r\n********************************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" module"

#define EP_INFO         "\r\n\r\nThe example project demonstrates the operation of the FileX file system on"\
		                "\r\nblock media via the SDHI driver on the RA MCU. With exFAT support enabled,"\
		                "\r\nthe project will perform various file system operations such as media"\
		                "\r\nmanagement (open, get property, format, close), directory management (create,"\
		                "\r\nget property, delete), and file management (create, write, read, delete). The"\
		                "\r\nterminal is used as user interface. Error and info messages will be printed on"\
		                "\r\nthe terminal."

#define MAIN_OPTION     "\r\n\r\nMain menu:"\
                        "\r\n1.Media operation."\
                        "\r\n2.Directory operation."\
                        "\r\n3.File operation."\
                        "\r\nUser input:\r\n"

#define MEDIA_OPTION    "\r\n\r\nMain menu > Media operation:"\
                        "\r\n1.Open Media."\
                        "\r\n2.Get Media Properties."\
                        "\r\n3.Format Media."\
                        "\r\n4.Close Media."\
                        "\r\n5.Go back to main menu."\
                        "\r\nUser input:\r\n"

#define DIR_OPTION      "\r\n\r\nMain menu > Directory operation:"\
                        "\r\n1.Create Directory."\
                        "\r\n2.Get Directory Properties."\
                        "\r\n3.Delete Directory."\
                        "\r\n4.Go back to main menu."\
                        "\r\nUser input:\r\n"

#define FILE_OPTION     "\r\n\r\nMain menu > File operation:"\
                        "\r\n1.Create Empty File."\
                        "\r\n2.Write To File."\
                        "\r\n3.Read From File."\
                        "\r\n4.Delete File."\
                        "\r\n5.Go back to main menu."\
                        "\r\nUser input:\r\n"

/* Single entry-point called in filex_thread_entry.c */
void filex_exfat_example_app_run(void);

#endif /* FILEX_EXFAT_EXAMPLE_APP_H_ */
