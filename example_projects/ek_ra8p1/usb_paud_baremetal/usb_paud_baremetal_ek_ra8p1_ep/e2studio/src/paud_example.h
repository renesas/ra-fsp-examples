/***********************************************************************************************************************
 * File Name    : paud_example.h
 * Description  : Public interface for the USB peripheral audio (PAUD) example application.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef PAUD_EXAMPLE_H_
#define PAUD_EXAMPLE_H_

/* EP Banner and Version Information */
#define EP_VERSION      ("1.0")
#define MODULE_NAME         "r_usb_paud"
#define BANNER_INFO         "\r\n********************************************************************************"\
                            "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module                          *"\
                            "\r\n*   Example Project Version %-51s*"\
                            "\r\n*   Flex Software Pack Version %-48s*"\
                            "\r\n********************************************************************************"\
                            "\r\nRefer to the accompanying .md file for Example Project details and" \
                            "\r\nFSP User's Manual for more information about "MODULE_NAME" driver\r\n"

#define EP_INFO         "\r\nThis example project demonstrates USB Peripheral Audio Device"\
                         "\r\n(PAUD) class functionality using bare-metal approach."\
                         "\r\n\r\nFeatures:"\
                         "\r\n  - USB Audio Class 1.0 (Full Speed) and 2.0 (High Speed),"\
                         "\r\n    auto selected from the USB speed"\
                         "\r\n  - Audio streaming both ways: playback to Headphones and"\
                         "\r\n    recording from Microphone"\
                         "\r\n  - Volume control and Mute control"\
                         "\r\n  - Loopback functionality (received audio is sent back)"\
                         "\r\n\r\nPlease connect USB cable and verify enumeration in host PC."\
                         "\r\nCheck Device Manager (Windows) or lsusb (Linux) for USB Audio Device."\
                         "\r\n"

/* Public functions declarations */
void paud_example_run(void);

#endif /* PAUD_EXAMPLE_H_ */
