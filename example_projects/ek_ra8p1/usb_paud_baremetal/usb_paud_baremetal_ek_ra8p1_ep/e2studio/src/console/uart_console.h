/***********************************************************************************************************************
 * File Name    : uart_console.h
 * Description  : UART console interface for the generated g_uart_console instance.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef UART_CONSOLE_H_
#define UART_CONSOLE_H_

#include <stdint.h>
#include <hal_data.h>

#define UART_CONSOLE_TX_BUFFER_SIZE     (512U)
#define UART_CONSOLE_RX_BUFFER_SIZE     (64U)
#define UART_CONSOLE_LINE_QUEUE_DEPTH   (4U)
#define UART_CONSOLE_WRITE_ERROR        (UINT32_MAX)
#define UART_CONSOLE_READ_OVERFLOW    (UINT32_MAX - 1U)

#if (BSP_PERIPHERAL_SCI_PRESENT)
#define UART_OPEN(ctrl, cfg)            (R_SCI_UART_Open((ctrl), (cfg)))
#define UART_WRITE(ctrl, src, bytes)    (R_SCI_UART_Write((ctrl), (src), (bytes)))
#define UART_CLOSE(ctrl)                (R_SCI_UART_Close((ctrl)))
#elif (BSP_PERIPHERAL_SCI_B_PRESENT)
#define UART_OPEN(ctrl, cfg)            (R_SCI_B_UART_Open((ctrl), (cfg)))
#define UART_WRITE(ctrl, src, bytes)    (R_SCI_B_UART_Write((ctrl), (src), (bytes)))
#define UART_CLOSE(ctrl)                (R_SCI_B_UART_Close((ctrl)))
#elif (BSP_PERIPHERAL_UARTA_PRESENT)
#define UART_OPEN(ctrl, cfg)            (R_UARTA_Open((ctrl), (cfg)))
#define UART_WRITE(ctrl, src, bytes)    (R_UARTA_Write((ctrl), (src), (bytes)))
#define UART_CLOSE(ctrl)                (R_UARTA_Close((ctrl)))
#endif
/* Public functions declarations */
void uart_console_callback(uart_callback_args_t * p_args);
uint32_t uart_console_init(void);
uint32_t uart_console_deinit(void);
uint32_t uart_console_write_byte(uint8_t byte);
uint32_t uart_console_read(void * p_buffer, uint32_t buffer_size);
uint32_t uart_console_has_line(void);
uint32_t uart_console_has_char(void);

#endif /* UART_CONSOLE_H_ */
