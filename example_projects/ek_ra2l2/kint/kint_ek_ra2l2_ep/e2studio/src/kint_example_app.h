/***********************************************************************************************************************
 * File Name    : kint_example_app.h
 * Description  : Public interface for the KINT example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef KINT_EXAMPLE_APP_H_
#define KINT_EXAMPLE_APP_H_

#include "kint_ep.h"

#define EP_VERSION          "1.0"

#define BANNER_INFO         "\r\n******************************************************************"\
                            "\r\n*   Renesas FSP Example Project for r_kint Module                *"\
                            "\r\n*   Example Project Version %s                                  *"\
                            "\r\n*   Flex Software Pack Version %d.%d.%d                             *"\
                            "\r\n******************************************************************"\
                            "\r\nRefer to readme.txt file for more details on Example Project and"\
                            "\r\nFSP User's Manual for more information about r_kint driver\r\n"

#define EP_INFO             "\r\nThe example project demonstrates the typical use of the KINT HAL module APIs"\
                            "\r\nusing matrix keypad for 4 keys (2x2) (row, column). It utilizes two key matrix"\
                            "\r\nchannel masks (KINT pins) and two GPIOs which will be connected to keypad's"\
                            "\r\ncolumns and rows respectively. On press of each key (one at a time), row and"\
                            "\r\ncolumn information for the key pressed will be displayed on the serial terminal.\r\n"

/* Single entry-point called in hal_entry.c */
void kint_example_app_run(void);

#endif /* KINT_EXAMPLE_APP_H_ */
