/***********************************************************************************************************************
 * File Name    : syscalls_llvm.c
 * Description  : Retargets LLVM picolibc standard I/O streams to the UART console.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#if defined(__clang__)

#include <stdio.h>
#include "uart_console.h"

/* Private functions declarations */
static int console_putc(char character, FILE * p_file);
static int console_getc(FILE * p_file);

static char g_putc_last_char;

/***********************************************************************************************************************
 *  Function Name: console_putc
 *  Description  : Sends one character to the UART console and inserts CR before standalone LF.
 *  Arguments    : character     Character to transmit.
 *                 p_file        Stream descriptor, unused.
 *  Return Value : Character sent, or EOF when the UART transmit queue cannot accept the character.
 **********************************************************************************************************************/
static int console_putc(char character, FILE * p_file)
{
    (void) p_file;

    if (('\n' == character) && ('\r' != g_putc_last_char))
    {
        if (FSP_SUCCESS != uart_console_write_byte((uint8_t) '\r'))
        {
            return EOF;
        }
    }

    if (FSP_SUCCESS != uart_console_write_byte((uint8_t) character))
    {
        return EOF;
    }

    g_putc_last_char = character;
    return (unsigned char) character;
}
/***********************************************************************************************************************
* End of function console_putc.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: console_getc
 *  Description  : Reads one character from a queued input line or returns its line terminator.
 *  Arguments    : p_file        Stream descriptor, unused.
 *  Return Value : Character read from the console.
 **********************************************************************************************************************/
static int console_getc(FILE * p_file)
{
    char character;

    (void) p_file;
    while (!uart_console_has_line())
    {
    }

    if (UART_CONSOLE_READ_OVERFLOW == uart_console_read(&character, 1U))
    {
        fprintf(stderr, "\r\n[ERR] Console input line discarded: input buffer overflow\r\n");
        return EOF;
    }

    return (unsigned char)character;
}
/***********************************************************************************************************************
* End of function console_getc.
***********************************************************************************************************************/

static FILE g_stdin_file = FDEV_SETUP_STREAM(NULL, console_getc, NULL, _FDEV_SETUP_READ);
static FILE g_stdout_file = FDEV_SETUP_STREAM(console_putc, NULL, NULL, _FDEV_SETUP_WRITE);

FILE * const stdin = &g_stdin_file;
FILE * const stdout = &g_stdout_file;
FILE * const stderr = &g_stdout_file;

#endif /* defined(__clang__) */
