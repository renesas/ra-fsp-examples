/***********************************************************************************************************************
 * File Name    : dma_spi_example_app.h
 * Description  : Public interface for the DMA SPI Master example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef DMA_SPI_EXAMPLE_APP_H_
#define DMA_SPI_EXAMPLE_APP_H_

#include "spi_ep.h"

#define EP_VERSION          "1.0"

#define BANNER_INFO         "\r\n******************************************************************"\
                            "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module "MODULE_PADDING" *"\
                            "\r\n*   Example Project Version %s                                  *"\
                            "\r\n*   Flex Software Pack Version %d.%d.%d                             *"\
                            "\r\n******************************************************************"\
                            "\r\nRefer to readme.txt file for more details on Example Project and"\
                            "\r\nFSP User's Manual for more information about "MODULE_NAME" driver\r\n"

#define EP_INFO             "\r\nThe example project demonstrates the typical use of the SPI HAL module APIs"\
                            "\r\nusing SPI and DMAC modules. The project configures the DMA support SPI"\
                            "\r\nchannel (Channel 0) in Master mode. Once the module is initialized and the"\
                            "\r\nSPI channel is configured, the Master can transmit and receive data to and"\
                            "\r\nfrom the Slave board based on commands from the user sent through the terminal."\
                            "\r\nSPI data is transmitted and received via the DMAC module."\
                            "\r\n\r\nSPI MODE: MASTER\r\n"

#define EP_MENU             "\r\n\r\nMain menu:"\
                            "\r\n1. Write and Read operations"\
                            "\r\n2. WriteRead operation"\
                            "\r\n3. Exit"\
                            "\r\nUser input: "

#define ERR_INFO            "Error in configuration or connection"\
                            "\r\nReset the MCU..."

/* Single entry-point called in hal_entry.c */
void dma_spi_example_app_run(void);

#endif /* DMA_SPI_EXAMPLE_APP_H_ */
