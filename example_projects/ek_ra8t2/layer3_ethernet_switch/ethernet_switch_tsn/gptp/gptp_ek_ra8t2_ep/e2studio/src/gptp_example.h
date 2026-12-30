/***********************************************************************************************************************
 * File Name    : gptp_example.h
 * Description  : Public interface and banner text for the gPTP example application.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
**********************************************************************************************************************/

#ifndef GPTP_EXAMPLE_H_
#define GPTP_EXAMPLE_H_

#define EP_VERSION                 "1.1"
#define MODULE_NAME                "gPTP"
#define BANNER_INFO \
    "\r\n**********************************************************************************" \
    "\r\n*   Renesas FSP Example Project for " MODULE_NAME " Module                                  *" \
    "\r\n*   Example Project Version " EP_VERSION "                                                  *" \
    "\r\n*   Flexible Software Package Version %u.%u.%u                                      *" \
    "\r\n**********************************************************************************" \
    "\r\n"
#define EP_INFO \
    "\r\nThis example demonstrates IEEE 802.1AS gPTP time synchronization on RA8T2.\r\n" \
    "One firmware image runs on all nodes; BMCA selects each node's role\r\n" \
    "from priority1.\r\n" \
    "Commands: gptp prio <0..255>, gptp gm (priority1=50), and gptp auto.\r\n" \
    "gptp auto restores the priority1 value read from the Configurator at\r\n" \
    "startup.\r\n" \
    "The status line is printed every 1000 ms; 1 PPS is output on GPTP1_PPS.\r\n"
#define LOG_BANNER "\r\n\r\n***********************************************\r\n"
/* Public functions declarations */
void gptp_example_run(void);

#endif /* GPTP_EXAMPLE_H_ */
