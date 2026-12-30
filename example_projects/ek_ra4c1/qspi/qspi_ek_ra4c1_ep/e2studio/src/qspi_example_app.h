/***********************************************************************************************************************
 * File Name    : qspi_example_app.h
 * Description  : Public interface for the QSPI example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef QSPI_EXAMPLE_APP_H_
#define QSPI_EXAMPLE_APP_H_

#include "qspi_ep.h"

#define EP_VERSION      "1.0"

#define MODULE_NAME     "r_qspi"

#define BANNER_INFO     "\r\n******************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module                *"\
                        "\r\n*   Example Project Version "EP_VERSION"                                  *"\
                        "\r\n*   Flex Software Pack Version  %d.%d.%d                            *"\
                        "\r\n******************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" driver"

#define EP_INFO         "\r\n\r\nThe example project demonstrates the functionality of QSPI module using on-board"\
                        "\r\nQSPI chip "QSPI_CHIP". The SPI protocol is"\
                        "\r\nselected from RA configurator. Fixed data is written to QSPI Flash device and"\
                        "\r\nread back. Read and Write data is compared and the result is displayed on"\
                        "\r\nterminal."

/* Single entry-point called in hal_entry.c */
void qspi_example_app_run(void);

#endif /* QSPI_EXAMPLE_APP_H_ */
