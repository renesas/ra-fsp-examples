/***********************************************************************************************************************
 * File Name    : pdm_example_app.h
 * Description  : Public interface for PDM example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef PDM_EXAMPLE_APP_H_
#define PDM_EXAMPLE_APP_H_

#define EP_VERSION      "1.0"

#define MODULE_NAME     "r_pdm"

#define BANNER_INFO     "\r\n********************************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module                               *"\
                        "\r\n*   Example Project Version %s                                                *"\
                        "\r\n*   Flex Software Pack Version  %d.%d.%d                                          *"\
                        "\r\n********************************************************************************"\
                        "\r\nRefer to the accompanying .md file for Example Project details and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" driver\r\n"

#define EP_INFO         "\r\nThe example project demonstrates the basic functionality of the PDMIF (Pulse"\
                        "\r\nDensity Modulation Interface) on Renesas RA MCUs using the Renesas FSP. PDM MEMS"\
                        "\r\nmicrophones are responsible for capturing environmental sound and converting"\
                        "\r\nit into a 1-bit digital audio stream. First, the user specifies the recording"\
                        "\r\nduration in seconds, and the MCU enters LPM software standby mode. When a sound"\
                        "\r\nis detected, the MCU wakes up and starts the PDMIF to receive and convert the"\
                        "\r\n1-bit data into PCM samples, which are subsequently stored in external SDRAM."\
                        "\r\nBy default, the conversion outputs 20-bit PCM samples, but the user can change"\
                        "\r\nthis setting in the configuration.xml as described in the guidelines provided"\
                        "\r\nin the markdown file. For playback, the stored PCM samples are converted into"\
                        "\r\nan analog signal, amplified by an external audio amplifier (such as the PMOD"\
                        "\r\nAMP2), and played through a standard speaker or headphones. The user enters"\
                        "\r\n'1' to start playing audio playback, '2' to stop playing audio playback, or"\
                        "\r\n'3' to record new audio. The EP information and error messages are displayed"\
                        "\r\nin the terminal application"

#define TIME_RECORD     "\r\n\r\nThe valid recording time: 1 to %d seconds"\
                        "\r\nPlease enter the desired recording time in seconds: "

#define EP_MENU         "\r\nAudio control:"\
                        "\r\n1. Start playing audio"\
                        "\r\n2. Stop playing audio"\
                        "\r\n3. Record new audio"\
                        "\r\nUser input:\r\n"

/* Macros for text color */
#define CTRL_RESET                "\x1B[0m"
#define CTRL_TEXT_BRIGHT_GREEN    "\x1B[1;32m"

/* Single entry-point called in hal_entry.c */
void pdm_example_app_run(void);

#endif /* PDM_EXAMPLE_APP_H_ */
