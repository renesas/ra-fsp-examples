/***********************************************************************************************************************
* Copyright (c) 2023 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/
/**********************************************************************************************************************
 * File Name    : console.h
 * Version      : .
 * Description  : .
 *********************************************************************************************************************/

/*
 * console.h
 *
 *  Created on: 15 Nov 2021
 *      Author: a5125422
 */

#ifndef CONSOLE_CONSOLE_H_
#define CONSOLE_CONSOLE_H_

#define UKN_MODE    (0)
#define SCI_MODE    (1)
#define SPI_MODE    (2)

extern uint32_t g_sci_spi0_mode;

#define SCI0_UNKONWN g_sci_spi0_mode = UKN_MODE
#define SCI0_MODE    g_sci_spi0_mode = SCI_MODE
#define SPI0_MODE    g_sci_spi0_mode = SPI_MODE

fsp_err_t open_console (void);
void console_write (const char *buffer);
void console_transmit_end (void);
void console_receive_end (void);
void printf_colour (const char *format, ...);
void start_key_check (void);
void clear_console (void);
void sci0_user_rxi_isr(void);
void sci0_user_txi_isr(void);
void sci0_user_tei_isr(void);
void sci0_user_eri_isr(void);
char_t wait_for_keypress (void);
int8_t get_detected_key (void);
bool_t key_pressed (void);

#endif /* CONSOLE_CONSOLE_H_ */
