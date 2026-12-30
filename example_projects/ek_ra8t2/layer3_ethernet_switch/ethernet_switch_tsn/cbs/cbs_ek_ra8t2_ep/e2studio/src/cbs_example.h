/***********************************************************************************************************************
 * File Name    : cbs_example.h
 * Description  : Public interface for the standalone Credit-Based Shaper example application.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef CBS_EXAMPLE_H_
#define CBS_EXAMPLE_H_

#define EP_VERSION      "1.0"
#define MODULE_NAME     "Credit-Based Shaper"
#define BANNER_INFO \
    "\r\n**********************************************************************************" \
    "\r\n*   Renesas FSP Example Project for " MODULE_NAME " Module                   *" \
    "\r\n*   Example Project Version %s                                                  *" \
    "\r\n*   Flexible Software Package Version %u.%u.%u                                      *" \
    "\r\n**********************************************************************************" \
    "\r\n"
#define EP_INFO \
    "\r\nThis example project demonstrates the IEEE 802.1Qav Credit-Based Shaper (CBS) on" \
    "\r\nthe Ethernet switch (ESWM) of a single Renesas RA MCU. CBS regulates selected" \
    "\r\negress queues with a credit-based algorithm, so each configured traffic class" \
    "\r\nreceives its reserved bandwidth while best-effort traffic remains available.\r\n" \
    "\r\nThis is a standalone, single-board CBS demonstration: it needs no gPTP network" \
    "\r\nand no other TSN nodes. It supports external traffic and CPU/GWCA-generated" \
    "\r\ntraffic, both shaped at the ESWM egress port.\r\n"

#define MAIN_MENU                                                                                                   \
    "Main menu:\r\n"                                                                                             \
    "  1. Port 0 ingress -> Port 1 CBS egress\r\n"                                                                \
    "  2. CPU/GWCA Port 2 -> Port 1 CBS egress\r\n"                                                              \
    "Enter 1 or 2, then press Enter: "

/* Public functions declarations */
void cbs_example_run(void);

#endif /* CBS_EXAMPLE_H_ */
