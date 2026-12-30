/***********************************************************************************************************************
 * File Name    : gptp_example.c
 * Description  : RTT command handling and console output for the gPTP example.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
**********************************************************************************************************************/

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "FreeRTOS.h"
#include "task.h"
#include "gptp_ep.h"
#include "gptp_example.h"
#include "SEGGER_RTT/SEGGER_RTT.h"

#define GPTP_COMMAND_BUFFER_SIZE    (32U)
#define GPTP_POLL_INTERVAL_MS       (20U)
#define GPTP_STATUS_INTERVAL_MS     (1000U)
#define GPTP_GM_PRIORITY            (50U)
#define GPTP_RTT_BUFFER             (0U)

/* Private functions declarations */
static void print_banner(void);
static void poll_rtt_input(void);
static void handle_input_char(char input_char);
static void process_command(void);
static bool parse_priority(const char * p_text, uint8_t * p_priority);
static void print_usage(void);
static void print_command_result(bool success);
static void print_prompt(void);
static void print_gptp_status(void);
static const char * gptp_role_name(uint8_t state);

static char   s_command_line[GPTP_COMMAND_BUFFER_SIZE];
static size_t s_command_length;
static bool   s_command_overflow;
static bool   s_previous_was_cr;

/***********************************************************************************************************************
 *  Function Name: gptp_example_run
 *  Description  : Starts gPTP, prints the EP banner, polls RTT commands and prints status every second.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
void gptp_example_run(void)
{
    uint32_t elapsed_ms = 0U;

    gptp_feature_start();
    print_banner();
    print_prompt();

    while (1)
    {

        poll_rtt_input();
        elapsed_ms += GPTP_POLL_INTERVAL_MS;
        if (elapsed_ms >= GPTP_STATUS_INTERVAL_MS)
        {
            elapsed_ms = 0U;
            if (gptp_is_ready())
            {
                print_gptp_status();
            }
        }

        vTaskDelay(pdMS_TO_TICKS(GPTP_POLL_INTERVAL_MS));
    }
}
/***********************************************************************************************************************
* End of function gptp_example_run.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: gptp_role_name
 *  Description  : Returns the printable role corresponding to the gPTP sync state.
 *  Arguments    : state   Current gPTP synchronization state.
 *  Return Value : Role name.
 **********************************************************************************************************************/
static const char * gptp_role_name(uint8_t state)
{
    switch (state)
    {
        case SYNC_MASTER: return "MASTER";
        case SYNC_SLAVE:  return "SLAVE";
        default:          return "INIT";
    }
}
/***********************************************************************************************************************
* End of function gptp_role_name.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: print_gptp_status
 *  Description  : Prints the current role, priority1, clock offset and per-port link state.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void print_gptp_status(void)
{
    gptp_status_t status;

    gptp_get_status(&status);

    if (status.wait_gm)
    {
        SEGGER_RTT_printf(GPTP_RTT_BUFFER,
                          LOG_BANNER "[gPTP D%u] WAIT_GM | prio=%u | P0=%s P1=%s\r\n",
                          status.domain,
                          status.priority1,
                          status.p0_up ? "UP" : "DOWN",
                          status.p1_up ? "UP" : "DOWN");
        return;
    }

    /* SEGGER_RTT_printf does not support 64-bit format specifiers. */
    SEGGER_RTT_printf(GPTP_RTT_BUFFER,
                      LOG_BANNER "[gPTP D%u] %s | prio=%u | offset=%ld ns\r\n"
                      "          GM=%02X:%02X:%02X:%02X:%02X:%02X:%02X:%02X | P0=%s P1=%s\r\n",
                      status.domain,
                      gptp_role_name(status.sync_state),
                      status.priority1,
                      (long) status.offset_ns,
                      status.gm_clock_identity.element[0], status.gm_clock_identity.element[1],
                      status.gm_clock_identity.element[2], status.gm_clock_identity.element[3],
                      status.gm_clock_identity.element[4], status.gm_clock_identity.element[5],
                      status.gm_clock_identity.element[6], status.gm_clock_identity.element[7],
                      status.p0_up ? "UP" : "DOWN",
                      status.p1_up ? "UP" : "DOWN");
}
/***********************************************************************************************************************
* End of function print_gptp_status.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: print_banner
 *  Description  : Prints the version banner and EP information from their macros.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void print_banner(void)
{
    SEGGER_RTT_printf(GPTP_RTT_BUFFER, BANNER_INFO,
                      FSP_VERSION_MAJOR, FSP_VERSION_MINOR, FSP_VERSION_PATCH);
    SEGGER_RTT_WriteString(GPTP_RTT_BUFFER, EP_INFO);
    SEGGER_RTT_WriteString(GPTP_RTT_BUFFER, "\r\n");
}
/***********************************************************************************************************************
* End of function print_banner.
***********************************************************************************************************************/


/***********************************************************************************************************************
 *  Function Name: print_prompt
 *  Description  : Prints the RTT command prompt on a new console line.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void print_prompt(void)
{
    SEGGER_RTT_WriteString(GPTP_RTT_BUFFER, "\r\n> ");
}
/***********************************************************************************************************************
* End of function print_prompt.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: poll_rtt_input
 *  Description  : Reads all currently available bytes from RTT down-buffer zero without blocking.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void poll_rtt_input(void)
{
    char input_char;

    while (SEGGER_RTT_HasKey())
    {
        if (1U == SEGGER_RTT_Read(GPTP_RTT_BUFFER, &input_char, 1U))
        {
            handle_input_char(input_char);
        }
    }
}
/***********************************************************************************************************************
* End of function poll_rtt_input.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: handle_input_char
 *  Description  : Buffers command characters and dispatches each completed line.
 *  Arguments    : input_char   Character read from RTT down-buffer zero.
 *  Return Value : None.
 **********************************************************************************************************************/
static void handle_input_char(char input_char)
{
    if (('\r' == input_char) || ('\n' == input_char))
    {
        if (('\n' == input_char) && s_previous_was_cr)
        {
            s_previous_was_cr = false;
            return;
        }

        s_previous_was_cr = ('\r' == input_char);
        if ((0U != s_command_length) || s_command_overflow)
        {
            s_command_line[s_command_length] = '\0';
            process_command();
            s_command_length = 0U;
            s_command_overflow = false;
        }
        print_prompt();
        return;
    }

    s_previous_was_cr = false;

    if (s_command_length < (GPTP_COMMAND_BUFFER_SIZE - 1U))
    {
        s_command_line[s_command_length++] = input_char;
    }
    else
    {
        s_command_overflow = true;
    }
}
/***********************************************************************************************************************
* End of function handle_input_char.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: process_command
 *  Description  : Parses and applies the supported gPTP priority commands.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void process_command(void)
{
    uint8_t priority1;
    bool    valid_command = true;

    if (s_command_overflow)
    {
        valid_command = false;
    }
    else if (0 == strcmp(s_command_line, "gptp gm"))
    {
        priority1 = GPTP_GM_PRIORITY;
        print_command_result(gptp_set_local_priority(priority1));
        return;
    }
    else if (0 == strcmp(s_command_line, "gptp auto"))
    {
        priority1 = gptp_get_boot_priority();
        print_command_result(gptp_set_local_priority(priority1));
        return;
    }
    else if (0 == strncmp(s_command_line, "gptp prio ", 10U))
    {
        valid_command = parse_priority(&s_command_line[10], &priority1);
    }
    else
    {
        valid_command = false;
    }

    if (valid_command)
    {
        print_command_result(gptp_set_local_priority(priority1));
    }
    else
    {
        SEGGER_RTT_printf(GPTP_RTT_BUFFER, "\r\nERR priority1=%u\r\n", gptp_get_local_priority());
        print_usage();
    }
}
/***********************************************************************************************************************
* End of function process_command.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: parse_priority
 *  Description  : Parses a decimal priority1 value from zero through 255.
 *  Arguments    : p_text       Null-terminated decimal input.
 *                 p_priority   Output priority1 value.
 *  Return Value : true         Input is a valid priority1 value.
 *                 false        Input is empty, malformed or outside the valid range.
 **********************************************************************************************************************/
static bool parse_priority(const char * p_text, uint8_t * p_priority)
{
    uint16_t value = 0U;

    if ('\0' == *p_text)
    {
        return false;
    }

    while ('\0' != *p_text)
    {
        if ((*p_text < '0') || (*p_text > '9'))
        {
            return false;
        }
        value = (uint16_t) ((value * 10U) + (uint16_t) (*p_text - '0'));
        if (value > 255U)
        {
            return false;
        }
        p_text++;
    }

    *p_priority = (uint8_t) value;
    return true;
}
/***********************************************************************************************************************
* End of function parse_priority.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: print_usage
 *  Description  : Prints the supported RTT command syntax.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void print_usage(void)
{
    SEGGER_RTT_WriteString(GPTP_RTT_BUFFER,
                           "Usage: gptp prio <0..255> | gptp gm | gptp auto\r\n");
}
/***********************************************************************************************************************
* End of function print_usage.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: print_command_result
 *  Description  : Prints whether the requested priority1 change succeeded and its current value.
 *  Arguments    : success   True when the gPTP layer applied the priority1 value.
 *  Return Value : None.
 **********************************************************************************************************************/
static void print_command_result(bool success)
{
    SEGGER_RTT_printf(GPTP_RTT_BUFFER, "\r\n%s priority1=%u\r\n",
                      success ? "OK" : "ERR", gptp_get_local_priority());
}
/***********************************************************************************************************************
* End of function print_command_result.
***********************************************************************************************************************/
