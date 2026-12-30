/***********************************************************************************************************************
 * File Name    : terminal_thread_entry.c
 * Description  : Runs the gPTP example application from the terminal thread.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#include "terminal_thread.h"
#include "gptp_example.h"

/***********************************************************************************************************************
 *  Function Name: terminal_thread_entry
 *  Description  : Starts the gPTP example application.
 *  Arguments    : pvParameters   FreeRTOS thread parameter (unused).
 *  Return Value : None.
 **********************************************************************************************************************/
void terminal_thread_entry(void *pvParameters)
{
    FSP_PARAMETER_NOT_USED (pvParameters);
    gptp_example_run();
}
/***********************************************************************************************************************
* End of function terminal_thread_entry.
***********************************************************************************************************************/
