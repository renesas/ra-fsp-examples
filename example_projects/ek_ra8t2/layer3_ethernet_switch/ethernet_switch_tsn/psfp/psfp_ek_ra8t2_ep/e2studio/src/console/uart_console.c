/***********************************************************************************************************************
 * File Name    : uart_console.c
 * Description  : UART console input queue and asynchronous output driver.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

/* The UART callback queues complete lines; syscalls_llvm.c and syscalls_gcc.c retarget standard I/O. */


#include <string.h>
#include <stdbool.h>
#include <hal_data.h>
#include "uart_console.h"

#define UART_CONSOLE_TX_NO_PROGRESS_TIMEOUT_MS (100U)
#define UART_CONSOLE_TX_CHUNK_SIZE (128U)


/***********************************************************************************************************************
 * Private globals and function declarations
 **********************************************************************************************************************/
static char     g_rx_work_buf[UART_CONSOLE_RX_BUFFER_SIZE];
static uint32_t g_rx_work_length = 0U;
static bool     g_rx_work_overflow = false;
static bool     g_rx_ignore_lf = false;

static char     g_rx_lines[UART_CONSOLE_RX_LINE_QUEUE_SIZE][UART_CONSOLE_RX_BUFFER_SIZE];
static uint8_t  g_rx_line_lengths[UART_CONSOLE_RX_LINE_QUEUE_SIZE];
static bool     g_rx_line_overflow[UART_CONSOLE_RX_LINE_QUEUE_SIZE];
static volatile uint32_t g_rx_line_head = 0U;
static volatile uint32_t g_rx_line_tail = 0U;
static volatile uint32_t g_rx_line_count = 0U;
static volatile bool     g_rx_queue_overflow = false;
static bool              g_rx_last_line_overflow = false;
static uint32_t          g_rx_read_offset = 0U;

static uint8_t            g_tx_buf[UART_CONSOLE_TX_BUFFER_SIZE];
static volatile uint32_t  g_tx_head = 0U;
static volatile uint32_t  g_tx_tail = 0U;
static volatile uint32_t  g_tx_count = 0U;
static volatile uint32_t  g_tx_inflight = 0U;
static volatile bool      g_tx_busy = false;
static volatile bool      g_tx_failed = false;

static void uart_console_tx_start_next_chunk(void);
static void uart_console_finish_rx_line(void);
static void uart_console_pop_rx_line(void);
static uint32_t uart_console_irq_save(void);
static void uart_console_irq_restore(uint32_t primask);

/***********************************************************************************************************************
 * Private functions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_irq_save
 *  Description  : Saves the interrupt mask and disables interrupts.
 *  Arguments    : None.
 *  Return Value : Previous PRIMASK value.
 **********************************************************************************************************************/
static uint32_t uart_console_irq_save(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}
/***********************************************************************************************************************
* End of function uart_console_irq_save.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_irq_restore
 *  Description  : Restores the interrupt mask saved by uart_console_irq_save.
 *  Arguments    : primask        Previous PRIMASK value.
 *  Return Value : None.
 **********************************************************************************************************************/
static void uart_console_irq_restore(uint32_t primask)
{
    if (0U == primask)
    {
        __enable_irq();
    }
}
/***********************************************************************************************************************
* End of function uart_console_irq_restore.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_finish_rx_line
 *  Description  : Adds the active input line to the completed-line queue.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void uart_console_finish_rx_line(void)
{
    if (UART_CONSOLE_RX_LINE_QUEUE_SIZE > g_rx_line_count)
    {
        uint32_t tail = g_rx_line_tail;
        memcpy(g_rx_lines[tail], g_rx_work_buf, g_rx_work_length);
        g_rx_line_lengths[tail] = (uint8_t) g_rx_work_length;
        g_rx_line_overflow[tail] = g_rx_work_overflow;
        g_rx_line_tail = (tail + 1U) % UART_CONSOLE_RX_LINE_QUEUE_SIZE;
        g_rx_line_count++;
    }
    else
    {
        g_rx_queue_overflow = true;
    }

    g_rx_work_length = 0U;
    g_rx_work_overflow = false;
}
/***********************************************************************************************************************
* End of function uart_console_finish_rx_line.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_pop_rx_line
 *  Description  : Removes the current completed line from the queue.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void uart_console_pop_rx_line(void)
{
    if (0U < g_rx_line_count)
    {
        g_rx_line_head = (g_rx_line_head + 1U) % UART_CONSOLE_RX_LINE_QUEUE_SIZE;
        g_rx_line_count--;
        g_rx_read_offset = 0U;
    }
}
/***********************************************************************************************************************
* End of function uart_console_pop_rx_line.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_tx_start_next_chunk
 *  Description  : Starts transmission of the next contiguous queued byte range.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void uart_console_tx_start_next_chunk(void)
{
    uint32_t to_end = UART_CONSOLE_TX_BUFFER_SIZE - g_tx_tail;
    uint32_t chunk_len = (g_tx_count < to_end) ? g_tx_count : to_end;
    if (UART_CONSOLE_TX_CHUNK_SIZE < chunk_len)
    {
        chunk_len = UART_CONSOLE_TX_CHUNK_SIZE;
    }

    g_tx_busy = true;
    g_tx_inflight = chunk_len;
    if (FSP_SUCCESS != UART_WRITE(&g_uart_console_ctrl, &g_tx_buf[g_tx_tail], chunk_len))
    {
        g_tx_busy = false;
        g_tx_inflight = 0U;
        g_tx_failed = true;
    }
}
/***********************************************************************************************************************
* End of function uart_console_tx_start_next_chunk.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_callback
 *  Description  : Processes UART TX completion and queues completed RX lines.
 *  Arguments    : p_args         UART callback event data.
 *  Return Value : None.
 **********************************************************************************************************************/
void uart_console_callback(uart_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case UART_EVENT_TX_COMPLETE:
        {
            g_tx_tail = (g_tx_tail + g_tx_inflight) % UART_CONSOLE_TX_BUFFER_SIZE;
            g_tx_count -= g_tx_inflight;
            g_tx_inflight = 0U;
            if (0U < g_tx_count)
            {
                uart_console_tx_start_next_chunk();
            }
            else
            {
                g_tx_busy = false;
            }
            break;
        }
        case UART_EVENT_RX_CHAR:
        {
            char c = (char) p_args->data;
            if (('\n' == c) && g_rx_ignore_lf)
            {
                g_rx_ignore_lf = false;
                break;
            }

            g_rx_ignore_lf = ('\r' == c);
            if (('\r' == c) || ('\n' == c))
            {
                uart_console_finish_rx_line();
            }
            else if (('\b' == c) || (0x7FU == (uint8_t) c))
            {
                if (0U < g_rx_work_length)
                {
                    g_rx_work_length--;
                }
            }
            else if (UART_CONSOLE_RX_BUFFER_SIZE > g_rx_work_length)
            {
                g_rx_work_buf[g_rx_work_length++] = c;
            }
            else
            {
                g_rx_work_overflow = true;
            }
            break;
        }
        default:
        {
            break;
        }
    }
}
/***********************************************************************************************************************
* End of function uart_console_callback.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_init
 *  Description  : Clears console state and opens the UART instance.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS     UART opened.
 *                 Any other error code from UART_OPEN.
 **********************************************************************************************************************/
uint32_t uart_console_init(void)
{
    uint32_t err;

    if (g_uart_console_ctrl.open)
    {
        return FSP_SUCCESS;
    }

    g_rx_work_length = 0U;
    g_rx_work_overflow = false;
    g_rx_ignore_lf = false;
    g_rx_line_head = 0U;
    g_rx_line_tail = 0U;
    g_rx_line_count = 0U;
    g_rx_queue_overflow = false;
    g_rx_last_line_overflow = false;
    g_rx_read_offset = 0U;
    g_tx_head = 0U;
    g_tx_tail = 0U;
    g_tx_count = 0U;
    g_tx_inflight = 0U;
    g_tx_busy = false;
    g_tx_failed = false;

    err = UART_OPEN(&g_uart_console_ctrl, &g_uart_console_cfg);
    return err;
}
/***********************************************************************************************************************
* End of function uart_console_init.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_deinit
 *  Description  : Clears console state and closes the UART instance.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS     UART closed.
 *                 Any other error code from UART_CLOSE.
 **********************************************************************************************************************/
uint32_t uart_console_deinit(void)
{
    uint32_t primask = uart_console_irq_save();

    g_rx_work_length = 0U;
    g_rx_work_overflow = false;
    g_rx_ignore_lf = false;
    g_rx_line_head = 0U;
    g_rx_line_tail = 0U;
    g_rx_line_count = 0U;
    g_rx_queue_overflow = false;
    g_rx_last_line_overflow = false;
    g_rx_read_offset = 0U;
    g_tx_head = 0U;
    g_tx_tail = 0U;
    g_tx_count = 0U;
    g_tx_inflight = 0U;
    g_tx_busy = false;
    g_tx_failed = false;
    uart_console_irq_restore(primask);

    return UART_CLOSE(&g_uart_console_ctrl);
}
/***********************************************************************************************************************
* End of function uart_console_deinit.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_write_byte
 *  Description  : Queues one byte, waiting briefly when the transmit buffer is full.
 *  Arguments    : byte           Byte to transmit.
 *  Return Value : true           Byte queued.
 *                 false          UART failed or transmit made no progress.
 **********************************************************************************************************************/
bool uart_console_write_byte(uint8_t byte)
{
    uint32_t previous_tx_count = UART_CONSOLE_TX_BUFFER_SIZE;
    uint32_t no_progress_ms = 0U;

    for (;;)
    {
        uint32_t primask = uart_console_irq_save();
        if (!g_uart_console_ctrl.open || g_tx_failed)
        {
            uart_console_irq_restore(primask);
            return false;
        }

        if (UART_CONSOLE_TX_BUFFER_SIZE > g_tx_count)
        {
            g_tx_buf[g_tx_head] = byte;
            g_tx_head = (g_tx_head + 1U) % UART_CONSOLE_TX_BUFFER_SIZE;
            g_tx_count++;
            if (!g_tx_busy)
            {
                uart_console_tx_start_next_chunk();
            }
            uart_console_irq_restore(primask);
            return !g_tx_failed;
        }

        uint32_t tx_count = g_tx_count;
        uart_console_irq_restore(primask);

        if (0U != primask)
        {
            return false;
        }

        if (tx_count != previous_tx_count)
        {
            previous_tx_count = tx_count;
            no_progress_ms = 0U;
        }
        else if (UART_CONSOLE_TX_NO_PROGRESS_TIMEOUT_MS <= no_progress_ms)
        {
            return false;
        }

        R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MILLISECONDS);
        no_progress_ms++;
    }
}
/***********************************************************************************************************************
* End of function uart_console_write_byte.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_read
 *  Description  : Reads bytes from the oldest completed input line.
 *  Arguments    : p_buffer       Destination buffer, or NULL for control mode.
 *                 buffer_size    Destination size; zero consumes an empty line.
 *  Return Value : Number of bytes copied.
 **********************************************************************************************************************/
uint32_t uart_console_read(void * p_buffer, uint32_t buffer_size)
{
    uint32_t len = 0U;
    uint32_t primask;

    if ((0U < buffer_size) && (NULL == p_buffer))
    {
        return 0U;
    }

    primask = uart_console_irq_save();
    if (0U == g_rx_line_count)
    {
        if (g_rx_queue_overflow)
        {
            g_rx_queue_overflow = false;
            g_rx_last_line_overflow = true;
        }
    }
    else
    {
        uint32_t head = g_rx_line_head;
        uint32_t remaining = (uint32_t) g_rx_line_lengths[head] - g_rx_read_offset;
        g_rx_last_line_overflow = g_rx_line_overflow[head];

        if (0U == buffer_size)
        {
            if (0U == remaining)
            {
                uart_console_pop_rx_line();
            }
        }
        else if (1U == buffer_size)
        {
            if (0U < remaining)
            {
                *(char *) p_buffer = g_rx_lines[head][g_rx_read_offset++];
                len = 1U;
            }
        }
        else
        {
            len = (remaining < buffer_size) ? remaining : buffer_size;
            memcpy(p_buffer, &g_rx_lines[head][g_rx_read_offset], len);
            if (remaining > buffer_size)
            {
                g_rx_last_line_overflow = true;
            }
            uart_console_pop_rx_line();
        }
    }
    uart_console_irq_restore(primask);
    return len;
}
/***********************************************************************************************************************
* End of function uart_console_read.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_has_line
 *  Description  : Checks whether a complete input line is queued.
 *  Arguments    : None.
 *  Return Value : 1              A line is queued.
 *                 0              No completed line is queued.
 **********************************************************************************************************************/
uint32_t uart_console_has_line(void)
{
    uint32_t primask = uart_console_irq_save();
    uint32_t has_line = ((0U < g_rx_line_count) || g_rx_queue_overflow) ? 1U : 0U;
    uart_console_irq_restore(primask);
    return has_line;
}
/***********************************************************************************************************************
* End of function uart_console_has_line.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_has_char
 *  Description  : Checks whether the oldest queued line has unread characters.
 *  Arguments    : None.
 *  Return Value : 1              A character is available.
 *                 0              No character is available.
 **********************************************************************************************************************/
uint32_t uart_console_has_char(void)
{
    uint32_t primask = uart_console_irq_save();
    uint32_t has_char = 0U;

    if (0U < g_rx_line_count)
    {
        has_char = (g_rx_read_offset < g_rx_line_lengths[g_rx_line_head]) ? 1U : 0U;
    }
    uart_console_irq_restore(primask);
    return has_char;
}
/***********************************************************************************************************************
* End of function uart_console_has_char.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_last_line_overflowed
 *  Description  : Reports whether the last read line was too long.
 *  Arguments    : None.
 *  Return Value : 1              The line overflowed or was truncated.
 *                 0              The line fit in the receive buffer.
 **********************************************************************************************************************/
uint32_t uart_console_last_line_overflowed(void)
{
    uint32_t primask = uart_console_irq_save();
    uint32_t overflowed = g_rx_last_line_overflow ? 1U : 0U;
    uart_console_irq_restore(primask);
    return overflowed;
}
/***********************************************************************************************************************
* End of function uart_console_last_line_overflowed.
***********************************************************************************************************************/
