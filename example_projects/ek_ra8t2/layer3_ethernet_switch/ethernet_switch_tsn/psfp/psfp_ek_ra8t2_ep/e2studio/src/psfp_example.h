/***********************************************************************************************************************
 * File Name    : psfp_example.h
 * Description  : Public interface for the standalone PSFP example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef PSFP_EXAMPLE_H_
#define PSFP_EXAMPLE_H_

#define EP_VERSION      "1.0"
#define MODULE_NAME     "PSFP"
#define BANNER_INFO \
    "\r\n**********************************************************************************" \
    "\r\n*   Renesas FSP Example Project for " MODULE_NAME " Module                                  *" \
    "\r\n*   Example Project Version %s                                                  *" \
    "\r\n*   Flex Software Pack Version  %u.%u.%u                                            *" \
    "\r\n**********************************************************************************" \
    "\r\n"
#define EP_INFO \
    "\r\nThis example project demonstrates Per-Stream Filtering and Policing (PSFP) on the" \
    "\r\nEthernet switch (ESWM) of a single Renesas RA MCU. PSFP checks each stream against" \
    "\r\nan MSDU frame-size limit and a single-bucket or double-bucket meter." \
    "\r\nThe limit is 1000 bytes: frames of 1000 bytes or less are forwarded;" \
    "\r\nframes of 1001 bytes or more are filtered (dropped).\r\n"

#define MAIN_MENU \
    "\r\n\r\nMain menu:\r\n" \
    "  1. Use case 1: PC sends test frames via Port 0\r\n" \
    "  2. Use case 2: MCU injects test frames via CPU/GWCA Port 2\r\n" \
    "Enter 1 or 2, then press Enter: "

#define FILTER_MENU \
    "\r\n\r\nPSFP option menu:\r\n" \
    "  1. MSDU filter (maximum frame size)\r\n" \
    "  2. Single-bucket meter (CIR/CBS)\r\n" \
    "  3. Double-bucket meter (CIR/CBS and EIR/EBS)\r\n" \
    "Enter 1, 2, or 3, then press Enter: "

#define MODE_MENU \
    "\r\n\r\nMode menu:\r\n" \
    "  1. Normal mode\r\n" \
    "  2. Throttle mode\r\n" \
    "Enter 1 or 2, then press Enter: "

#define CLEAR_ERROR_MENU \
    "Enter 1 to clear error status, then press Enter: "

#define UC2_UNFILTERED_START_MSG \
    "\r\nSending unfiltered stream (dst 44:44:44:00:00:0b) for %u s\r\n"

#define UC2_FILTERED_START_MSG \
    "\r\nSending filtered stream (dst 44:44:44:00:00:0a) for %u s\r\n"

#define UC2_FILTERED_PCP_START_MSG \
    "\r\nSending filtered stream (dst 44:44:44:00:00:0a) with PCP %u for %u s\r\n"

#define UC2_FINISHED_MSG \
    "\r\nTest finished.\r\n"

#define BACK_HINT_MSG \
    "\r\nPress b to return to the Main menu.\r\n"

#define STREAM_MENU \
    "\r\nStream (1 = unfiltered, 2 = filtered, b = Main menu): "

#define FRAME_SIZE_MENU \
    "\r\nFrame size in bytes (%u-%u, 0 = back): "

#define FRAME_SIZE_INVALID_MSG \
    "\r\nInvalid frame size, enter %u-%u or 0.\r\n"

#define UC2_MSDU_UNFILTERED_START_MSG \
    "\r\nSending unfiltered stream (dst 44:44:44:00:00:0b), frame size %u bytes for %u s\r\n"

#define UC2_MSDU_FILTERED_START_MSG \
    "\r\nSending filtered stream (dst 44:44:44:00:00:0a), frame size %u bytes for %u s\r\n"

#define UC2_MSDU_DONE_MSG \
    "Done: %u frames sent\r\n"

/* Public functions declarations */
void psfp_example_run(void);

#endif /* PSFP_EXAMPLE_H_ */
