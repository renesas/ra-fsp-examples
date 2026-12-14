/***********************************************************************************************************************
 * File Name    : uart_console.c
 * Description  : Buffered UART console implementation for the generated g_uart_console instance.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdbool.h>
#include <string.h>
#include "uart_console.h"
#define UART_CONSOLE_TX_NO_PROGRESS_TIMEOUT_MS (100U)
#define UART_CONSOLE_TX_CHUNK_SIZE (128U)


/* Private functions declarations */
static void uart_console_tx_start_next_chunk(void);
static void uart_console_queue_line(void);
static uint32_t uart_console_rx_lock(void);
static void uart_console_rx_unlock(uint32_t primask);

static char g_rx_buffer[UART_CONSOLE_RX_BUFFER_SIZE];
static uint32_t g_rx_count;
static bool g_rx_overflow;
static char g_line_queue[UART_CONSOLE_LINE_QUEUE_DEPTH][UART_CONSOLE_RX_BUFFER_SIZE];
static uint32_t g_line_lengths[UART_CONSOLE_LINE_QUEUE_DEPTH];
static bool g_line_overflow[UART_CONSOLE_LINE_QUEUE_DEPTH];
static bool g_line_terminator_pending[UART_CONSOLE_LINE_QUEUE_DEPTH];
static volatile bool g_line_dropped_pending;
static volatile uint32_t g_line_head;
static volatile uint32_t g_line_tail;
static volatile uint32_t g_line_count;
static volatile bool g_line_event;
static volatile bool g_rx_previous_cr;
static uint8_t g_tx_buffer[UART_CONSOLE_TX_BUFFER_SIZE];
static volatile uint32_t g_tx_head;
static volatile uint32_t g_tx_tail;
static volatile uint32_t g_tx_count;
static volatile uint32_t g_tx_inflight;
static volatile bool g_tx_busy;
static volatile bool g_tx_error;

/***********************************************************************************************************************
 *  Function Name: uart_console_rx_lock
 *  Description  : Disables interrupts while preserving the current interrupt mask.
 *  Arguments    : None.
 *  Return Value : Previous PRIMASK value.
 **********************************************************************************************************************/
static uint32_t uart_console_rx_lock(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}
/***********************************************************************************************************************
* End of function uart_console_rx_lock.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_rx_unlock
 *  Description  : Restores the interrupt mask saved by uart_console_rx_lock.
 *  Arguments    : primask       Previously saved PRIMASK value.
 *  Return Value : None.
 **********************************************************************************************************************/
static void uart_console_rx_unlock(uint32_t primask)
{
    __set_PRIMASK(primask);
}
/***********************************************************************************************************************
* End of function uart_console_rx_unlock.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_tx_start_next_chunk
 *  Description  : Starts the next contiguous segment in the asynchronous transmit buffer.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void uart_console_tx_start_next_chunk(void)
{
    uint32_t to_end = UART_CONSOLE_TX_BUFFER_SIZE - g_tx_tail;
    uint32_t chunk_length = (g_tx_count < to_end) ? g_tx_count : to_end;
    if (UART_CONSOLE_TX_CHUNK_SIZE < chunk_length)
    {
        chunk_length = UART_CONSOLE_TX_CHUNK_SIZE;
    }

    g_tx_busy = true;
    g_tx_inflight = chunk_length;

    if (FSP_SUCCESS != UART_WRITE(&g_uart_console_ctrl, &g_tx_buffer[g_tx_tail], chunk_length))
    {
        g_tx_busy = false;
        g_tx_inflight = 0U;
        g_tx_error = true;
    }
}
/***********************************************************************************************************************
* End of function uart_console_tx_start_next_chunk.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_queue_line
 *  Description  : Adds one completed receive line to the bounded line queue.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void uart_console_queue_line(void)
{
    uint32_t tail = g_line_tail;

    if (UART_CONSOLE_LINE_QUEUE_DEPTH > g_line_count)
    {
        g_line_lengths[tail] = g_rx_count;
        g_line_overflow[tail] = g_rx_overflow;
        g_line_terminator_pending[tail] = true;
        if (!g_rx_overflow)
        {
            memcpy(g_line_queue[tail], g_rx_buffer, g_rx_count);
        }
        g_line_tail = (tail + 1U) % UART_CONSOLE_LINE_QUEUE_DEPTH;
        g_line_count++;
    }
    else
    {
        g_line_dropped_pending = true;
    }

    g_line_event = (0U < g_line_count) || g_line_dropped_pending;
    g_rx_count = 0U;
    g_rx_overflow = false;
}
/***********************************************************************************************************************
* End of function uart_console_queue_line.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_callback
 *  Description  : Handles transmit completion and queues received UART lines.
 *  Arguments    : p_args        UART event data supplied by the driver.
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
            char character = (char) p_args->data;

            if ('\r' == character)
            {
                uart_console_queue_line();
                g_rx_previous_cr = true;
            }
            else if ('\n' == character)
            {
                if (!g_rx_previous_cr)
                {
                    uart_console_queue_line();
                }
                g_rx_previous_cr = false;
            }
            else if ('\b' == character)
            {
                g_rx_previous_cr = false;
                if (!g_rx_overflow && (0U < g_rx_count))
                {
                    g_rx_count--;
                }
            }
            else if (!g_rx_overflow)
            {
                g_rx_previous_cr = false;
                if (UART_CONSOLE_RX_BUFFER_SIZE > g_rx_count)
                {
                    g_rx_buffer[g_rx_count++] = character;
                }
                else
                {
                    g_rx_overflow = true;
                }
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
 *  Description  : Opens the generated UART console instance once and resets its state.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS or an FSP error code.
 **********************************************************************************************************************/
uint32_t uart_console_init(void)
{
    uint32_t primask = uart_console_rx_lock();

    g_rx_count = 0U;
    g_rx_overflow = false;
    g_rx_previous_cr = false;
    g_line_head = 0U;
    g_line_tail = 0U;
    g_line_count = 0U;
    g_line_event = false;
    g_tx_head = 0U;
    g_tx_tail = 0U;
    g_tx_count = 0U;
    g_tx_inflight = 0U;
    g_tx_busy = false;
    g_tx_error = false;
    uart_console_rx_unlock(primask);

    if (g_uart_console_ctrl.open)
    {
        return FSP_SUCCESS;
    }

    return UART_OPEN(&g_uart_console_ctrl, &g_uart_console_cfg);
}
/***********************************************************************************************************************
* End of function uart_console_init.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_deinit
 *  Description  : Clears console state and closes the generated UART console instance.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS or an FSP error code.
 **********************************************************************************************************************/
uint32_t uart_console_deinit(void)
{
    uint32_t drain_err = FSP_SUCCESS;
    uint32_t drain_timeout_ms = UART_CONSOLE_TX_NO_PROGRESS_TIMEOUT_MS;

    while ((0U < g_tx_count) || g_tx_busy)
    {
        if (g_tx_error || (0U == drain_timeout_ms))
        {
            drain_err = UART_CONSOLE_WRITE_ERROR;
            break;
        }
        R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MILLISECONDS);
        drain_timeout_ms--;
    }

    uint32_t primask = uart_console_rx_lock();
    g_rx_count = 0U;
    g_rx_overflow = false;
    g_rx_previous_cr = false;
    g_line_head = 0U;
    g_line_tail = 0U;
    g_line_count = 0U;
    memset(g_line_terminator_pending, 0, sizeof(g_line_terminator_pending));
    g_line_dropped_pending = false;
    g_line_event = false;
    g_tx_head = 0U;
    g_tx_tail = 0U;
    g_tx_count = 0U;
    g_tx_inflight = 0U;
    g_tx_busy = false;
    g_tx_error = false;
    uart_console_rx_unlock(primask);

    uint32_t close_err = g_uart_console_ctrl.open ? UART_CLOSE(&g_uart_console_ctrl) : FSP_SUCCESS;
    return (FSP_SUCCESS != close_err) ? close_err : drain_err;
}
/***********************************************************************************************************************
* End of function uart_console_deinit.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_write_byte
 *  Description  : Queues one byte, waiting briefly when the transmit buffer is full.
 *  Arguments    : byte          Byte to transmit.
 *  Return Value : FSP_SUCCESS   Byte queued successfully.
 *                 UART_CONSOLE_WRITE_ERROR  UART failed or transmit made no progress.
 **********************************************************************************************************************/
uint32_t uart_console_write_byte(uint8_t byte)
{
    uint32_t previous_tx_count = UART_CONSOLE_TX_BUFFER_SIZE;
    uint32_t no_progress_ms = 0U;

    for (;;)
    {
        uint32_t primask = __get_PRIMASK();
        __disable_irq();

        if (g_tx_error || !g_uart_console_ctrl.open)
        {
            __set_PRIMASK(primask);
            return UART_CONSOLE_WRITE_ERROR;
        }

        if (UART_CONSOLE_TX_BUFFER_SIZE > g_tx_count)
        {
            g_tx_buffer[g_tx_head] = byte;
            g_tx_head = (g_tx_head + 1U) % UART_CONSOLE_TX_BUFFER_SIZE;
            g_tx_count++;

            if (!g_tx_busy)
            {
                uart_console_tx_start_next_chunk();
            }

            __set_PRIMASK(primask);
            return g_tx_error ? UART_CONSOLE_WRITE_ERROR : FSP_SUCCESS;
        }

        uint32_t tx_count = g_tx_count;
        __set_PRIMASK(primask);

        if (0U != primask)
        {
            return UART_CONSOLE_WRITE_ERROR;
        }

        if (tx_count != previous_tx_count)
        {
            previous_tx_count = tx_count;
            no_progress_ms = 0U;
        }
        else if (UART_CONSOLE_TX_NO_PROGRESS_TIMEOUT_MS <= no_progress_ms)
        {
            return UART_CONSOLE_WRITE_ERROR;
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
 *  Description  : Removes one completed input line or one character from the console buffers.
 *  Arguments    : p_buffer      Receives the data when buffer_size is nonzero.
 *                 buffer_size   Destination capacity; zero clears a pending line notification.
 *  Return Value : Number of bytes copied; buffer_size plus one indicates an invalid overlong line.
 **********************************************************************************************************************/
uint32_t uart_console_read(void * p_buffer, uint32_t buffer_size)
{
    uint32_t primask = uart_console_rx_lock();
    uint32_t length = 0U;

    if (0U == buffer_size)
    {
        if (0U < g_line_count)
        {
            g_line_terminator_pending[g_line_head] = false;
            g_line_head = (g_line_head + 1U) % UART_CONSOLE_LINE_QUEUE_DEPTH;
            g_line_count--;
        }
        else
        {
            g_line_dropped_pending = false;
        }
    }
    else if ((0U == g_line_count) && g_line_dropped_pending)
    {
        g_line_dropped_pending = false;
        length = UART_CONSOLE_READ_OVERFLOW;
    }
    else if (0U < g_line_count)
    {
        uint32_t head = g_line_head;

        if (g_line_overflow[head])
        {
            length = UART_CONSOLE_READ_OVERFLOW;
            g_line_terminator_pending[head] = false;
            g_line_head = (head + 1U) % UART_CONSOLE_LINE_QUEUE_DEPTH;
            g_line_count--;
        }
        else if (1U == buffer_size)
        {
            if (0U < g_line_lengths[head])
            {
                *(char *)p_buffer = g_line_queue[head][0];
                g_line_lengths[head]--;
                memmove(g_line_queue[head], g_line_queue[head] + 1, g_line_lengths[head]);
                length = 1U;
            }
            else if (g_line_terminator_pending[head])
            {
                *(char *)p_buffer = '\n';
                g_line_terminator_pending[head] = false;
                length = 1U;
                g_line_head = (head + 1U) % UART_CONSOLE_LINE_QUEUE_DEPTH;
                g_line_count--;
            }
        }
        else
        {
            length = (g_line_lengths[head] < buffer_size) ? g_line_lengths[head] : buffer_size;
            memcpy(p_buffer, g_line_queue[head], length);
            g_line_terminator_pending[head] = false;
            g_line_head = (head + 1U) % UART_CONSOLE_LINE_QUEUE_DEPTH;
            g_line_count--;
        }
    }

    g_line_event = (0U < g_line_count) || g_line_dropped_pending;
    uart_console_rx_unlock(primask);
    return length;
}
/***********************************************************************************************************************
* End of function uart_console_read.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_has_line
 *  Description  : Reports whether a completed input line is queued.
 *  Arguments    : None.
 *  Return Value : Nonzero when a completed line is available.
 **********************************************************************************************************************/
uint32_t uart_console_has_line(void)
{
    uint32_t primask = uart_console_rx_lock();
    uint32_t available = g_line_event ? 1U : 0U;
    uart_console_rx_unlock(primask);
    return available;
}
/***********************************************************************************************************************
* End of function uart_console_has_line.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: uart_console_has_char
 *  Description  : Reports whether the next completed line contains a character.
 *  Arguments    : None.
 *  Return Value : Nonzero when a character is available.
 **********************************************************************************************************************/
uint32_t uart_console_has_char(void)
{
    uint32_t primask = uart_console_rx_lock();
    uint32_t available = ((0U < g_line_count) && (0U < g_line_lengths[g_line_head])) ? 1U : 0U;
    uart_console_rx_unlock(primask);
    return available;
}
/***********************************************************************************************************************
* End of function uart_console_has_char.
**********************************************************************************************************************/
