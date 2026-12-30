/***********************************************************************************************************************
 * File Name    : cbs_example.c
 * Description  : Credit-Based Shaper example orchestration and UART console reporting.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "cbs_example.h"
#include "cbs_ep.h"
#include "console/uart_console.h"
#include <stdio.h>

/* Private functions declarations */
static void            cbs_example_handle_error(fsp_err_t err, const char * p_operation);
static void            cbs_example_print_banner(void);
static void            cbs_example_print_config(const cbs_info_t * p_info);
static cbs_use_case_t  cbs_example_select_use_case(void);
static bool            cbs_example_read_use_case(cbs_use_case_t * p_use_case);
static const char *    cbs_example_use_case_description(cbs_use_case_t use_case);

/***********************************************************************************************************************
 *  Function Name: cbs_example_handle_error
 *  Description  : Closes the switch, reports the failure, and idles the example.
 *  Arguments    : err           FSP status returned by the reusable CBS layer.
 *                 p_operation   Name of the failed operation.
 *  Return Value : None.
 **********************************************************************************************************************/
static void cbs_example_handle_error(fsp_err_t err, const char * p_operation)
{
    fsp_err_t close_err;

    if (FSP_SUCCESS != err)
    {
        close_err = cbs_close();
        printf("ERROR: %s failed (0x%X)\r\n", p_operation, (unsigned int) err);
        if (FSP_SUCCESS != close_err)
        {
            printf("ERROR: switch close failed (0x%X)\r\n", (unsigned int) close_err);
        }
        cbs_idle();
    }
}
/***********************************************************************************************************************
* End of function cbs_example_handle_error.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_example_print_banner
 *  Description  : Prints the boot banner and EP info directly from their macros.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void cbs_example_print_banner(void)
{
    printf(BANNER_INFO, EP_VERSION,
           (unsigned int) FSP_VERSION_MAJOR,
           (unsigned int) FSP_VERSION_MINOR,
           (unsigned int) FSP_VERSION_PATCH);
    printf(EP_INFO);
    printf("\r\n");
}
/***********************************************************************************************************************
* End of function cbs_example_print_banner.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_example_print_config
 *  Description  : Prints the effective CBS configuration from the reusable layer's snapshot.
 *  Arguments    : p_info        CBS configuration snapshot.
 *  Return Value : None.
 **********************************************************************************************************************/
static void cbs_example_print_config(const cbs_info_t * p_info)
{
    printf("Config: shaping=%s, source=Port %u, destination=Port %u\r\n",
           p_info->shaping_enabled ? "enabled" : "disabled",
           p_info->source_port,
           p_info->destination_port);

    for (uint8_t index = 0U; index < p_info->class_count; index++)
    {
        const cbs_class_info_t * p_class = &p_info->classes[index];

        printf("Config: IPV%u dst=%02X:%02X:%02X:%02X:%02X:%02X depth=%u "
               "bandwidth=%u Mbit/s (programmed=%u%%)\r\n",
               p_class->ipv_queue,
               p_class->destination_mac[0],
               p_class->destination_mac[1],
               p_class->destination_mac[2],
               p_class->destination_mac[3],
               p_class->destination_mac[4],
               p_class->destination_mac[5],
               p_class->queue_depth,
               (unsigned int) p_class->shaped_bandwidth_mbps,
               p_class->effective_bandwidth_percent);
    }
}
/***********************************************************************************************************************
* End of function cbs_example_print_config.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_example_select_use_case
 *  Description  : Prints the initial UART menu and waits until the user selects Use Case 1 or 2.
 *                 Invalid, empty, and multi-character lines are rejected and re-prompted.
 *  Arguments    : None.
 *  Return Value : CBS_USE_CASE_EXTERNAL_TRAFFIC   Use Case 1 was selected.
 *                 CBS_USE_CASE_CPU_GENERATED      Use Case 2 was selected.
 **********************************************************************************************************************/
static cbs_use_case_t cbs_example_select_use_case(void)
{
    cbs_use_case_t use_case;

    printf(MAIN_MENU);

    while (!cbs_example_read_use_case(&use_case))
    {
        cbs_wait_for_input();
    }

    return use_case;
}
/***********************************************************************************************************************
* End of function cbs_example_select_use_case.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_example_read_use_case
 *  Description  : Consumes one completed UART line as a use-case request without waiting for input.
 *  Arguments    : p_use_case    Receives a validated use case when the function returns true.
 *  Return Value : true          A valid Use Case 1 or 2 request was received.
 *                 false         No complete line is available, or the received line is invalid.
 **********************************************************************************************************************/
static bool cbs_example_read_use_case(cbs_use_case_t * p_use_case)
{
    char     input[8] = {0};
    uint32_t input_length;

    if ((NULL == p_use_case) || (0U == uart_console_has_line()))
    {
        return false;
    }

    input_length = uart_console_read(input, sizeof(input));
    if ((1U == input_length) && ('1' == input[0]))
    {
        *p_use_case = CBS_USE_CASE_EXTERNAL_TRAFFIC;
        return true;
    }
    if ((1U == input_length) && ('2' == input[0]))
    {
        *p_use_case = CBS_USE_CASE_CPU_GENERATED;
        return true;
    }

    printf("\r\n\r\nInvalid selection. Enter exactly 1 or 2.\r\n");
    printf(MAIN_MENU);
    return false;
}
/***********************************************************************************************************************
* End of function cbs_example_read_use_case.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_example_use_case_description
 *  Description  : Returns the banner description for a validated runtime selection.
 *  Arguments    : use_case      Validated use case.
 *  Return Value : Pointer to the constant descriptive string.
 **********************************************************************************************************************/
static const char * cbs_example_use_case_description(cbs_use_case_t use_case)
{
    return (CBS_USE_CASE_CPU_GENERATED == use_case) ?
           "CPU-generated (Port 2 GWCA injects frames -> Port 1 CBS egress)" :
           "external traffic (Port 0 ingress -> Port 1 CBS egress)";
}
/***********************************************************************************************************************
* End of function cbs_example_use_case_description.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_example_run
 *  Description  : Selects a use case through UART, initializes CBS with that profile, and accepts a new 1/2 request
 *                 while running. A changed request closes and reopens the switch before the next profile starts.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
void cbs_example_run(void)
{
    cbs_info_t            info = {0};
    fsp_err_t             err;
    cbs_use_case_t        use_case;
    cbs_profile_t const * p_profile;

    err = (fsp_err_t) uart_console_init();
    if (FSP_SUCCESS != err)
    {
        cbs_idle();
    }
    cbs_example_print_banner();

    use_case = cbs_example_select_use_case();

    while (1)
    {
        cbs_use_case_t requested_use_case;

        p_profile = cbs_config_get_profile(use_case);
        if (NULL == p_profile)
        {
            cbs_example_handle_error(FSP_ERR_INVALID_ARGUMENT, "use case profile");
        }
        printf("\r\n\r\nUse case %u: %s\r\n", (unsigned int) use_case,
               cbs_example_use_case_description(use_case));

        err = cbs_init(p_profile, &info);
        if (FSP_SUCCESS != err)
        {
            printf("ERROR: initialization failed (0x%X)\r\n", (unsigned int) err);
            if (FSP_SUCCESS != info.cleanup_error)
            {
                printf("ERROR: switch close failed (0x%X)\r\n", (unsigned int) info.cleanup_error);
            }
            cbs_idle();
        }
        cbs_example_print_config(&info);

        printf("Waiting for Port 1 egress link...\r\n");
        err = cbs_wait_links(p_profile);
        cbs_example_handle_error(err, "link wait");
        if (CBS_USE_CASE_CPU_GENERATED == use_case)
        {
            err = cbs_tx_queue_create(p_profile);
            cbs_example_handle_error(err, "TX queue creation");

            printf("\r\nStart: links up; transmitting near-full frames for IPV0 and IPV1\r\n");
            printf("\r\n");
            printf(MAIN_MENU);
            while (1)
            {
                if (cbs_example_read_use_case(&requested_use_case))
                {
                    if (use_case != requested_use_case)
                    {
                        break;
                    }

                    printf("\r\n\r\nUse case %u is already active.\r\n", (unsigned int) use_case);
                    printf(MAIN_MENU);
                }

                err = cbs_send_frames(p_profile);
                cbs_example_handle_error(err, "frame transmission");
            }
        }
        else
        {
            printf("\r\nStart: links up; send external IPV0 and IPV1 traffic into Port 0\r\n");
            printf("\r\n");
            printf(MAIN_MENU);
            while (1)
            {
                if (cbs_example_read_use_case(&requested_use_case))
                {
                    if (use_case != requested_use_case)
                    {
                        break;
                    }

                    printf("\r\n\r\nUse case %u is already active.\r\n", (unsigned int) use_case);
                    printf(MAIN_MENU);
                }

                cbs_wait_for_input();
            }
        }

        printf("\r\n\r\nSwitching from use case %u to use case %u.\r\n",
               (unsigned int) use_case, (unsigned int) requested_use_case);
        err = cbs_close();
        cbs_example_handle_error(err, "switch close");
        use_case = requested_use_case;
    }
}
/***********************************************************************************************************************
* End of function cbs_example_run.
***********************************************************************************************************************/
