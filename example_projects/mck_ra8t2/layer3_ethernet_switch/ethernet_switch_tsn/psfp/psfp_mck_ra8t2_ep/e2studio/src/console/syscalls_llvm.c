/***********************************************************************************************************************
 * File Name    : syscalls_llvm.c
 * Description  : Retargets picolibc standard I/O to the UART console.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#if defined(__clang__)

#include <stdio.h>
#include "uart_console.h"

/* Private functions declarations */
static int console_putc(char c, FILE * p_file);
static int console_getc(FILE * p_file);

static char g_putc_last_char = 0;
static FILE g_stdin_file = FDEV_SETUP_STREAM(NULL, console_getc, NULL, _FDEV_SETUP_READ);
static FILE g_stdout_file = FDEV_SETUP_STREAM(console_putc, NULL, NULL, _FDEV_SETUP_WRITE);

/***********************************************************************************************************************
 *  Function Name: console_putc
 *  Description  : Writes one character to the UART console with CRLF conversion.
 *  Arguments    : c              Character to write.
 *                 p_file         Output stream.
 *  Return Value : Character written, or EOF when UART transmission fails.
 **********************************************************************************************************************/
static int console_putc(char c, FILE * p_file)
{
    (void) p_file;
    if (('\n' == c) && ('\r' != g_putc_last_char))
    {
        if (!uart_console_write_byte((uint8_t) '\r'))
        {
            return EOF;
        }
    }
    if (!uart_console_write_byte((uint8_t) c))
    {
        return EOF;
    }
    g_putc_last_char = c;
    return (unsigned char) c;
}
/***********************************************************************************************************************
* End of function console_putc.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: console_getc
 *  Description  : Reads one character from the oldest completed UART line.
 *  Arguments    : p_file         Input stream.
 *  Return Value : Character read, or newline at the end of a completed line.
 **********************************************************************************************************************/
static int console_getc(FILE * p_file)
{
    char c = 0;

    (void) p_file;
    while (!uart_console_has_char() && !uart_console_has_line())
    {
    }

    if (uart_console_has_char())
    {
        uart_console_read(&c, 1U);
        return (unsigned char) c;
    }

    uart_console_read(NULL, 0U);
    return (unsigned char) '\n';
}
/***********************************************************************************************************************
* End of function console_getc.
***********************************************************************************************************************/

FILE *const stdin = &g_stdin_file;
FILE *const stdout = &g_stdout_file;
FILE *const stderr = &g_stdout_file;

#endif /* defined(__clang__) */
