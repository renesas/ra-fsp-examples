/***********************************************************************************************************************
 * File Name    : psfp_example.c
 * Description  : Orchestrates the PSFP example and UART interaction.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdbool.h>
#include <stdio.h>
#include "psfp_example.h"
#include "psfp_ep.h"
#include "console/uart_console.h"

/* PSFP menu option indexes */
#define PSFP_EXAMPLE_FILTER_MSDU          (0U)
#define PSFP_EXAMPLE_FILTER_METER_SINGLE  (1U)
#define PSFP_EXAMPLE_FILTER_METER_DOUBLE  (2U)
#define PSFP_EXAMPLE_FILTER_OPTION_COUNT  (3U)
#define PSFP_EXAMPLE_MODE_OPTION_COUNT    (2U)

#define PSFP_EXAMPLE_USE_CASE_OPTION_COUNT (2U)

/* Most digits accepted for a UC2 MSDU frame size entry; 4 digits cover 1514 */
#define PSFP_EXAMPLE_FRAME_SIZE_MAX_DIGITS (4U)

/* Set when use case 2 is selected: the MCU injects test frames */
static bool s_inject_frames = false;

/* UC2 streams test unfiltered and filtered traffic, then a PCP phase for double-bucket mode */
typedef enum e_psfp_example_uc2_phase
{
    UC2_PHASE_START        = 0,
    UC2_PHASE_UNFILTERED   = 1,
    UC2_PHASE_FILTERED     = 2,
    UC2_PHASE_FILTERED_PCP = 3,
    UC2_PHASE_DONE         = 4
} psfp_example_uc2_phase_t;

static psfp_example_uc2_phase_t s_uc2_phase = UC2_PHASE_START;
static bool                     s_uc2_double_bucket = false;
static fsp_err_t                s_use_case_error = FSP_SUCCESS;

/* Private functions declarations */
static void                 psfp_example_handle_error(fsp_err_t err, const char * p_msg);
static void                 psfp_example_print_banner(void);
static bool                 psfp_example_read_line(char * p_input, uint32_t input_size, uint32_t * p_input_length);
static uint8_t              psfp_example_read_option(const char * p_menu, uint8_t option_count);
static psfp_ep_filter_mode_t psfp_example_read_mode(void);
static psfp_ep_filter_mode_t psfp_example_run_msdu_filter(void);
static psfp_ep_filter_mode_t psfp_example_run_meter_single_bucket(void);
static psfp_ep_filter_mode_t psfp_example_run_meter_double_bucket(void);
static void                 psfp_example_run_loop(psfp_ep_filter_mode_t mode);
static void                 psfp_example_stop_use_case(void);
static void                 psfp_example_send_test_frame(void);
static char                 psfp_example_read_stream_choice(void);
static bool                 psfp_example_parse_frame_size(const char * p_input, uint32_t input_length, uint32_t * p_frame_size);
static uint32_t             psfp_example_read_frame_size(void);
static void                 psfp_example_send_msdu_stream(bool filtered, uint32_t frame_size, psfp_ep_filter_mode_t mode);
static void                 psfp_example_run_uc2_msdu_streams(psfp_ep_filter_mode_t mode);

/***********************************************************************************************************************
 *  Function Name: psfp_example_handle_error
 *  Description  : Records and prints the first use-case failure.
 *  Arguments    : err            FSP status to check.
 *                 p_msg          Message identifying the failing call.
 *  Return Value : None.
 **********************************************************************************************************************/
static void psfp_example_handle_error(fsp_err_t err, const char * p_msg)
{
    if (FSP_SUCCESS != err)
    {
        if (FSP_SUCCESS == s_use_case_error)
        {
            s_use_case_error = err;
        }
        printf("\r\nERROR: %s (0x%x)\r\n", p_msg, (unsigned int) err);
    }
}
/***********************************************************************************************************************
* End of function psfp_example_handle_error.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_print_banner
 *  Description  : Prints the boot banner with the FSP version, then the EP info text.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void psfp_example_print_banner(void)
{
    printf(BANNER_INFO, EP_VERSION,
           (unsigned int) FSP_VERSION_MAJOR,
           (unsigned int) FSP_VERSION_MINOR,
           (unsigned int) FSP_VERSION_PATCH);
    printf(EP_INFO);
    printf("\r\n");
}
/***********************************************************************************************************************
* End of function psfp_example_print_banner.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_read_line
 *  Description  : Reads one completed UART line without waiting for more input.
 *  Arguments    : p_input        Destination buffer for the received line.
 *                 input_size     Destination buffer size in bytes.
 *                 p_input_length Receives the line length when a line is available.
 *  Return Value : true           A completed line was read.
 *                 false          No completed line is available or an argument is invalid.
 **********************************************************************************************************************/
static bool psfp_example_read_line(char * p_input, uint32_t input_size, uint32_t * p_input_length)
{
    if ((NULL == p_input) || (0U == input_size) || (NULL == p_input_length) ||
        (0U == uart_console_has_line()))
    {
        return false;
    }

    *p_input_length = uart_console_read(p_input, input_size);
    if (uart_console_last_line_overflowed())
    {
        *p_input_length = input_size;
    }
    return true;
}
/***********************************************************************************************************************
* End of function psfp_example_read_line.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_read_option
 *  Description  : Prints a numbered menu and waits until a single valid option digit is entered and confirmed.
 *  Arguments    : p_menu         Menu text to print, including the prompt.
 *                 option_count   Number of valid options; digits 1 to option_count are accepted.
 *  Return Value : Index of the selected option (0-based: digit 1 gives 0).
 **********************************************************************************************************************/
static uint8_t psfp_example_read_option(const char * p_menu, uint8_t option_count)
{
    char     input[8] = {0};
    uint32_t input_length;

    printf("%s", p_menu);
    while (1)
    {
        if (psfp_example_read_line(input, sizeof(input), &input_length))
        {
            if ((1U == input_length) && (input[0] >= '1') && (input[0] < ('1' + option_count)))
            {
                return (uint8_t) (input[0] - '1');
            }

            printf("\r\n\r\nInvalid selection.\r\n");
            printf("%s", p_menu);
        }

        psfp_ep_wait_for_input();
    }
}
/***********************************************************************************************************************
* End of function psfp_example_read_option.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_read_mode
 *  Description  : Asks for the Normal or Throttle operating mode.
 *  Arguments    : None.
 *  Return Value : PSFP_EP_FILTER_MODE_NORMAL or PSFP_EP_FILTER_MODE_THROTTLE, as selected.
 **********************************************************************************************************************/
static psfp_ep_filter_mode_t psfp_example_read_mode(void)
{
    uint8_t mode_index = psfp_example_read_option(MODE_MENU, PSFP_EXAMPLE_MODE_OPTION_COUNT);

    if (0U == mode_index)
    {
        return PSFP_EP_FILTER_MODE_NORMAL;
    }

    return PSFP_EP_FILTER_MODE_THROTTLE;
}
/***********************************************************************************************************************
* End of function psfp_example_read_mode.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_run_msdu_filter
 *  Description  : Selects the mode, programs the MSDU filter and prints its start state.
 *  Arguments    : None.
 *  Return Value : Selected operating mode, PSFP_EP_FILTER_MODE_NORMAL or PSFP_EP_FILTER_MODE_THROTTLE.
 **********************************************************************************************************************/
static psfp_ep_filter_mode_t psfp_example_run_msdu_filter(void)
{
    fsp_err_t                err;
    psfp_ep_filter_mode_t    mode = psfp_example_read_mode();

    err = psfp_ep_set_msdu_filter(mode);
    psfp_example_handle_error(err, "MSDU filter set");
    if (FSP_SUCCESS != err)
    {
        return mode;
    }

    if (PSFP_EP_FILTER_MODE_NORMAL == mode)
    {
        printf("\r\nStart MSDU Filter Normal mode\r\n");
    }
    else
    {
        printf("\r\nStart MSDU Filter Throttle mode\r\n");
    }

    return mode;
}
/***********************************************************************************************************************
* End of function psfp_example_run_msdu_filter.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_run_meter_single_bucket
 *  Description  : Selects the mode, programs the single-bucket meter at the demonstration CIR and prints its start
 *                 state.
 *  Arguments    : None.
 *  Return Value : Selected operating mode, PSFP_EP_FILTER_MODE_NORMAL or PSFP_EP_FILTER_MODE_THROTTLE.
 **********************************************************************************************************************/
static psfp_ep_filter_mode_t psfp_example_run_meter_single_bucket(void)
{
    fsp_err_t             err;
    psfp_ep_filter_mode_t mode = psfp_example_read_mode();

    err = psfp_ep_set_meter_single_bucket(mode, PSFP_CONFIG_BANDWIDTH_GREEN_MBPS);
    psfp_example_handle_error(err, "single-bucket meter set");
    if (FSP_SUCCESS != err)
    {
        return mode;
    }

    if (PSFP_EP_FILTER_MODE_NORMAL == mode)
    {
        printf("\r\nStart Single-Bucket Meter Normal mode\r\n");
    }
    else
    {
        printf("\r\nStart Single-Bucket Meter Throttle mode\r\n");
    }

    return mode;
}
/***********************************************************************************************************************
* End of function psfp_example_run_meter_single_bucket.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_run_meter_double_bucket
 *  Description  : Programs the double-bucket meter at the demonstration CIR and EIR and prints its start state.
 *  Arguments    : None.
 *  Return Value : PSFP_EP_FILTER_MODE_NORMAL, the fixed mode of the double-bucket meter.
 **********************************************************************************************************************/
static psfp_ep_filter_mode_t psfp_example_run_meter_double_bucket(void)
{
    fsp_err_t err;

    err = psfp_ep_set_meter_double_bucket(PSFP_CONFIG_BANDWIDTH_GREEN_MBPS, PSFP_CONFIG_BANDWIDTH_YELLOW_MBPS);
    psfp_example_handle_error(err, "double-bucket meter set");
    if (FSP_SUCCESS != err)
    {
        return PSFP_EP_FILTER_MODE_NORMAL;
    }

    printf("\r\nStart Double-Bucket Meter (Normal mode)\r\n");

    return PSFP_EP_FILTER_MODE_NORMAL;
}
/***********************************************************************************************************************
* End of function psfp_example_run_meter_double_bucket.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_run_loop
 *  Description  : Prints the back hint and waits for input. In Throttle mode each line "1" clears the error status and
 *                 shows the prompt again. A line "b" returns to the Main menu.
 *  Arguments    : mode           Operating mode of the selected filter.
 *  Return Value : None.
 **********************************************************************************************************************/
static void psfp_example_run_loop(psfp_ep_filter_mode_t mode)
{
    char      input[8] = {0};
    uint32_t  input_length;
    fsp_err_t err;
    bool      throttle = (PSFP_EP_FILTER_MODE_THROTTLE == mode);

    printf(BACK_HINT_MSG);
    if (throttle)
    {
        printf("%s", CLEAR_ERROR_MENU);
    }

    while (1)
    {
        if (psfp_example_read_line(input, sizeof(input), &input_length))
        {
            if ((1U == input_length) && (('b' == input[0]) || ('B' == input[0])))
            {
                return;
            }

            if (throttle && (1U == input_length) && ('1' == input[0]))
            {
                err = psfp_ep_clear_error_status();
                psfp_example_handle_error(err, "PSFP error status clear");
                if (FSP_SUCCESS != err)
                {
                    return;
                }

                printf("\r\nCleared error status\r\n");
                printf("%s", CLEAR_ERROR_MENU);
            }
        }

        if (s_inject_frames)
        {
            psfp_example_send_test_frame();
            if (FSP_SUCCESS != s_use_case_error)
            {
                return;
            }
        }
        else
        {
            psfp_ep_wait_for_input();
        }
    }
}
/***********************************************************************************************************************
* End of function psfp_example_run_loop.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_stop_use_case
 *  Description  : Stops test frame injection, resets the UC2 phase state and closes the layer3 switch.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void psfp_example_stop_use_case(void)
{
    fsp_err_t err;

    s_inject_frames = false;
    s_uc2_phase = UC2_PHASE_START;
    s_uc2_double_bucket = false;

    err = psfp_ep_close();
    psfp_example_handle_error(err, "layer3 switch close");
}
/***********************************************************************************************************************
* End of function psfp_example_stop_use_case.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_run
 *  Description  : Brings up the console once, then loops over the Main menu: selects the use case and filter and
 *                 runs the filter flow. Pressing b closes the switch and returns to the Main menu.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
void psfp_example_run(void)
{
    fsp_err_t             err;
    fsp_err_t             close_err;
    uint8_t               use_case_index;
    uint8_t               filter_index;
    psfp_ep_filter_mode_t mode;

    err = (fsp_err_t) uart_console_init();
    if (FSP_SUCCESS != err)
    {
        return;
    }

    psfp_example_print_banner();
    while (1)
    {
        use_case_index = psfp_example_read_option(MAIN_MENU, PSFP_EXAMPLE_USE_CASE_OPTION_COUNT);
        s_inject_frames = (1U == use_case_index);
        err = psfp_ep_open();
        psfp_example_handle_error(err, "layer3 switch open");
        if (FSP_SUCCESS != err)
        {
            s_inject_frames = false;
            continue;
        }

        s_use_case_error = FSP_SUCCESS;
        if (s_inject_frames)
        {
            printf("\r\nWaiting for Port 1 link...\r\n");
            err = psfp_ep_wait_port_link(PSFP_CONFIG_DESTINATION_PORT);
        }
        else
        {
            err = psfp_ep_wait_link();
        }
        psfp_example_handle_error(err, "PHY link wait");
        if (FSP_SUCCESS != err)
        {
            goto use_case_cleanup;
        }

        filter_index = psfp_example_read_option(FILTER_MENU, PSFP_EXAMPLE_FILTER_OPTION_COUNT);
        err = psfp_ep_init_table();
        psfp_example_handle_error(err, "PSFP entry table init");
        if (FSP_SUCCESS != err)
        {
            goto use_case_cleanup;
        }

        if (s_inject_frames)
        {
            err = psfp_ep_create_tx_queue();
            psfp_example_handle_error(err, "UC2 transmit queue create");
            if (FSP_SUCCESS != err)
            {
                goto use_case_cleanup;
            }
        }

        if (PSFP_EXAMPLE_FILTER_MSDU == filter_index)
        {
            mode = psfp_example_run_msdu_filter();
        }
        else if (PSFP_EXAMPLE_FILTER_METER_SINGLE == filter_index)
        {
            mode = psfp_example_run_meter_single_bucket();
        }
        else
        {
            s_uc2_double_bucket = true;
            mode = psfp_example_run_meter_double_bucket();
        }
        if (FSP_SUCCESS != s_use_case_error)
        {
            goto use_case_cleanup;
        }

        if (s_inject_frames && (PSFP_EXAMPLE_FILTER_MSDU == filter_index))
        {
            psfp_example_run_uc2_msdu_streams(mode);
        }
        else
        {
            psfp_example_run_loop(mode);
        }
        if (FSP_SUCCESS != s_use_case_error)
        {
            goto use_case_cleanup;
        }

        psfp_example_stop_use_case();
        if (FSP_SUCCESS != s_use_case_error)
        {
            return;
        }
        continue;

use_case_cleanup:
        s_inject_frames = false;
        s_uc2_phase = UC2_PHASE_START;
        s_uc2_double_bucket = false;
        close_err = psfp_ep_close();
        if (FSP_SUCCESS != close_err)
        {
            printf("\r\nERROR: layer3 switch close after failure (0x%x)\r\n", (unsigned int) close_err);
        }
        return;
    }
}
/***********************************************************************************************************************
* End of function psfp_example_run.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_uc2_finish
 *  Description  : Ends the UC2 test: sets the done state, prints the finished line and the back hint. No frame is sent
 *                 after this.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void psfp_example_uc2_finish(void)
{
    s_uc2_phase = UC2_PHASE_DONE;
    printf(UC2_FINISHED_MSG);
    printf(BACK_HINT_MSG);
}
/***********************************************************************************************************************
* End of function psfp_example_uc2_finish.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_uc2_update_phase
 *  Description  : Moves the UC2 phase on once its time has elapsed. Single bucket: unfiltered, then filtered. Double
 *                 bucket: unfiltered, filtered PCP 0, filtered PCP 5. After the last phase the state is UC2_PHASE_DONE.
 *  Arguments    : elapsed_ms     Time since the UC2 timer started, in ms.
 *  Return Value : None.
 **********************************************************************************************************************/
static void psfp_example_uc2_update_phase(uint32_t elapsed_ms)
{
    uint32_t unfiltered_end_ms = PSFP_CONFIG_UC2_UNFILTERED_DURATION_S * 1000U;

    if (UC2_PHASE_UNFILTERED == s_uc2_phase)
    {
        if (elapsed_ms >= unfiltered_end_ms)
        {
            s_uc2_phase = UC2_PHASE_FILTERED;
            psfp_ep_select_filtered_stream();
            if (s_uc2_double_bucket)
            {
                printf(UC2_FILTERED_START_MSG, (unsigned int) PSFP_CONFIG_UC2_DOUBLE_FILTERED_DURATION_S);
            }
            else
            {
                printf(UC2_FILTERED_START_MSG, (unsigned int) PSFP_CONFIG_UC2_SINGLE_FILTERED_DURATION_S);
            }
        }
    }
    else if (UC2_PHASE_FILTERED == s_uc2_phase)
    {
        if (!s_uc2_double_bucket)
        {
            if (elapsed_ms >= (unfiltered_end_ms + (PSFP_CONFIG_UC2_SINGLE_FILTERED_DURATION_S * 1000U)))
            {
                psfp_example_uc2_finish();
            }
        }
        else if (elapsed_ms >= (unfiltered_end_ms + (PSFP_CONFIG_UC2_DOUBLE_FILTERED_DURATION_S * 1000U)))
        {
            s_uc2_phase = UC2_PHASE_FILTERED_PCP;
            psfp_ep_set_test_frame_pcp((uint8_t) PSFP_CONFIG_UC2_DOUBLE_PCP_PHASE3);
            printf(UC2_FILTERED_PCP_START_MSG, (unsigned int) PSFP_CONFIG_UC2_DOUBLE_PCP_PHASE3,
                   (unsigned int) PSFP_CONFIG_UC2_DOUBLE_PCP_DURATION_S);
        }
        else
        {
            /* Wait for the PCP 0 phase to end */
        }
    }
    else if (UC2_PHASE_FILTERED_PCP == s_uc2_phase)
    {
        if (elapsed_ms >= (unfiltered_end_ms + (PSFP_CONFIG_UC2_DOUBLE_FILTERED_DURATION_S * 1000U) +
                           (PSFP_CONFIG_UC2_DOUBLE_PCP_DURATION_S * 1000U)))
        {
            psfp_example_uc2_finish();
        }
    }
    else
    {
        /* START and DONE do not advance on time */
    }
}
/***********************************************************************************************************************
* End of function psfp_example_uc2_update_phase.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_send_test_frame
 *  Description  : Starts the UC2 phase sequence on the first call, advances the phase by the elapsed time, then sends one
 *                 UC2 test frame and waits the send interval. After the last phase no frame is sent.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void psfp_example_send_test_frame(void)
{
    fsp_err_t err;

    if (UC2_PHASE_START == s_uc2_phase)
    {
        s_uc2_phase = UC2_PHASE_UNFILTERED;
        psfp_ep_timer_start();
        psfp_ep_select_unfiltered_stream();
        printf(UC2_UNFILTERED_START_MSG, (unsigned int) PSFP_CONFIG_UC2_UNFILTERED_DURATION_S);
    }

    psfp_example_uc2_update_phase(psfp_ep_timer_elapsed_ms());

    if (UC2_PHASE_DONE == s_uc2_phase)
    {
        psfp_ep_wait_for_input();
        return;
    }

    err = psfp_ep_send_test_frame();
    psfp_example_handle_error(err, "UC2 test frame send");
    if (FSP_SUCCESS != err)
    {
        return;
    }

    psfp_ep_wait_send_interval();
}
/***********************************************************************************************************************
* End of function psfp_example_send_test_frame.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_read_stream_choice
 *  Description  : Prints the UC2 MSDU stream menu and waits for a valid key: 1 unfiltered, 2 filtered, b Main menu.
 *  Arguments    : None.
 *  Return Value : '1', '2', or 'b' / 'B' as entered.
 **********************************************************************************************************************/
static char psfp_example_read_stream_choice(void)
{
    char     input[8] = {0};
    uint32_t input_length;

    printf("%s", STREAM_MENU);
    while (1)
    {
        if (psfp_example_read_line(input, sizeof(input), &input_length))
        {
            if ((1U == input_length) &&
                (('1' == input[0]) || ('2' == input[0]) || ('b' == input[0]) || ('B' == input[0])))
            {
                return input[0];
            }

            printf("\r\n\r\nInvalid selection.\r\n");
            printf("%s", STREAM_MENU);
        }

        psfp_ep_wait_for_input();
    }
}
/***********************************************************************************************************************
* End of function psfp_example_read_stream_choice.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_parse_frame_size
 *  Description  : Converts a typed decimal frame size. 0 means back; other values must be
 *                 PSFP_CONFIG_UC2_MIN_FRAME_SIZE to PSFP_CONFIG_UC2_MAX_FRAME_SIZE.
 *  Arguments    : p_input        Typed characters, not null-terminated.
 *                 input_length   Number of typed characters.
 *                 p_frame_size   Receives the value when valid.
 *  Return Value : true           Valid frame size or 0.
 *                 false          Empty, not decimal, or out of range.
 **********************************************************************************************************************/
static bool psfp_example_parse_frame_size(const char * p_input, uint32_t input_length, uint32_t * p_frame_size)
{
    uint32_t i;
    uint32_t value = 0U;

    if ((0U == input_length) || (input_length > PSFP_EXAMPLE_FRAME_SIZE_MAX_DIGITS))
    {
        return false;
    }

    for (i = 0U; i < input_length; i++)
    {
        if ((p_input[i] < '0') || (p_input[i] > '9'))
        {
            return false;
        }

        value = (value * 10U) + (uint32_t) (p_input[i] - '0');
    }

    if ((0U != value) && ((value < PSFP_CONFIG_UC2_MIN_FRAME_SIZE) || (value > PSFP_CONFIG_UC2_MAX_FRAME_SIZE)))
    {
        return false;
    }

    *p_frame_size = value;

    return true;
}
/***********************************************************************************************************************
* End of function psfp_example_parse_frame_size.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_read_frame_size
 *  Description  : Prints the frame size prompt and waits for a valid entry. Out-of-range or non-numeric input prints
 *                 one line and asks again.
 *  Arguments    : None.
 *  Return Value : Frame size in bytes, or 0 for back.
 **********************************************************************************************************************/
static uint32_t psfp_example_read_frame_size(void)
{
    char     input[8] = {0};
    uint32_t input_length;
    uint32_t frame_size = 0U;

    printf(FRAME_SIZE_MENU, (unsigned int) PSFP_CONFIG_UC2_MIN_FRAME_SIZE, (unsigned int) PSFP_CONFIG_UC2_MAX_FRAME_SIZE);
    while (1)
    {
        if (psfp_example_read_line(input, sizeof(input), &input_length))
        {
            if (psfp_example_parse_frame_size(input, input_length, &frame_size))
            {
                return frame_size;
            }

            printf(FRAME_SIZE_INVALID_MSG, (unsigned int) PSFP_CONFIG_UC2_MIN_FRAME_SIZE,
                   (unsigned int) PSFP_CONFIG_UC2_MAX_FRAME_SIZE);
            printf(FRAME_SIZE_MENU, (unsigned int) PSFP_CONFIG_UC2_MIN_FRAME_SIZE,
                   (unsigned int) PSFP_CONFIG_UC2_MAX_FRAME_SIZE);
        }

        psfp_ep_wait_for_input();
    }
}
/***********************************************************************************************************************
* End of function psfp_example_read_frame_size.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_send_msdu_stream
 *  Description  : Sends one UC2 MSDU stream at the given frame size for PSFP_CONFIG_UC2_MSDU_STREAM_DURATION_S, then
 *                 prints the frame count. In Throttle mode the error status is cleared first.
 *  Arguments    : filtered       true = filtered stream, false = unfiltered.
 *                 frame_size     Frame size in bytes.
 *                 mode           NORMAL or THROTTLE.
 *  Return Value : None.
 **********************************************************************************************************************/
static void psfp_example_send_msdu_stream(bool filtered, uint32_t frame_size, psfp_ep_filter_mode_t mode)
{
    fsp_err_t err;
    uint32_t  elapsed_ms;
    uint32_t  sent_count = 0U;

    if (PSFP_EP_FILTER_MODE_THROTTLE == mode)
    {
        err = psfp_ep_clear_error_status();
        psfp_example_handle_error(err, "PSFP error status clear");
        if (FSP_SUCCESS != err)
        {
            return;
        }

        printf("\r\nCleared error status\r\n");
    }

    err = psfp_ep_set_test_frame_size(frame_size);
    psfp_example_handle_error(err, "UC2 test frame size set");
    if (FSP_SUCCESS != err)
    {
        return;
    }

    if (filtered)
    {
        psfp_ep_select_filtered_stream();
        printf(UC2_MSDU_FILTERED_START_MSG, (unsigned int) frame_size,
               (unsigned int) PSFP_CONFIG_UC2_MSDU_STREAM_DURATION_S);
    }
    else
    {
        psfp_ep_select_unfiltered_stream();
        printf(UC2_MSDU_UNFILTERED_START_MSG, (unsigned int) frame_size,
               (unsigned int) PSFP_CONFIG_UC2_MSDU_STREAM_DURATION_S);
    }

    psfp_ep_timer_start();
    do
    {
        err = psfp_ep_send_test_frame();
        psfp_example_handle_error(err, "UC2 test frame send");
        if (FSP_SUCCESS != err)
        {
            return;
        }
        sent_count++;
        if (FSP_SUCCESS != s_use_case_error)
        {
            return;
        }

        psfp_ep_wait_send_interval();
        elapsed_ms = psfp_ep_timer_elapsed_ms();
    } while (elapsed_ms < (PSFP_CONFIG_UC2_MSDU_STREAM_DURATION_S * 1000U));

    printf(UC2_MSDU_DONE_MSG, (unsigned int) sent_count);
}
/***********************************************************************************************************************
* End of function psfp_example_send_msdu_stream.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_example_run_uc2_msdu_streams
 *  Description  : UC2 MSDU stream menu. Asks the stream, then the frame size, then sends that stream for the run time
 *                 and returns to the stream prompt. b returns to the Main menu; frame size 0 returns to the stream prompt.
 *  Arguments    : mode           NORMAL or THROTTLE.
 *  Return Value : None.
 **********************************************************************************************************************/
static void psfp_example_run_uc2_msdu_streams(psfp_ep_filter_mode_t mode)
{
    char     stream_key;
    uint32_t frame_size;

    printf(BACK_HINT_MSG);

    while (1)
    {
        stream_key = psfp_example_read_stream_choice();
        if (('b' == stream_key) || ('B' == stream_key))
        {
            return;
        }

        if (FSP_SUCCESS != s_use_case_error)
        {
            return;
        }
        frame_size = psfp_example_read_frame_size();
        if (0U != frame_size)
        {
            psfp_example_send_msdu_stream(('2' == stream_key), frame_size, mode);
        }
    }
}
/***********************************************************************************************************************
* End of function psfp_example_run_uc2_msdu_streams.
***********************************************************************************************************************/
