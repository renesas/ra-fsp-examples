/***********************************************************************************************************************
* Copyright (c) 2023 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/
/**********************************************************************************************************************
 * File Name    : menu_thread_entry.c
 * Version      : .
 * Description  : .
 *********************************************************************************************************************/

#include "hal_data.h"
#include "common_init.h"
#include "common_data.h"
#include "common_utils.h"
#include "console.h"
#include "board_cfg.h"

#include "menu_thread.h"
#include "menu_main.h"

/* Menu Thread entry function */
/* pvParameters contains TaskHandle_t */
/**********************************************************************************************************************
 * Function Name: menu_thread_entry
 * Description  : .
 * Argument     : pvParameters
 * Return Value : .
 *********************************************************************************************************************/
void menu_thread_entry(void *pvParameters)
{
    FSP_PARAMETER_NOT_USED (pvParameters);

    if (open_console() == FSP_SUCCESS)
    {
        /* Initialize GPT, ICU, ADC modules */
        if (common_init () != FSP_SUCCESS)
        {
            /* Fatal error */
            SYSTEM_ERROR
        }

        while (1)
        {
            main_display_menu();
            vTaskDelay(50);
        }
    }
}
/**********************************************************************************************************************
 End of function menu_thread_entry
 *********************************************************************************************************************/

