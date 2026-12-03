/***********************************************************************************************************************
* Copyright (c) 2023 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/
/**********************************************************************************************************************
 * File Name    : zmod_thread_entry.c
 * Version      : .
 * Description  : .
 *********************************************************************************************************************/
#include "zmod_thread.h"
#include "ra_zmod4xxx_common.h"
#include "common_utils.h"
#include "user_choice.h"

extern uint8_t g_zmod_init_flag;

/**********************************************************************************************************************
 * Function Name: zmod_thread_entry
 * Description  : Zmod Thread entry function
 * Argument     : pvParameters contains TaskHandle_t
 * Return Value : .
 *********************************************************************************************************************/
void zmod_thread_entry(void *pvParameters)
{
    FSP_PARAMETER_NOT_USED (pvParameters);

    while (1)
    {
        if (1 == g_zmod_init_flag)
        {
#if  ZMOD4410_SENSOR_ENABLE

        start_iaq_1st_gen_demo();
        vTaskDelay(10);
#endif
        }
        else
        {
            vTaskDelay(5);
        }
    }

}
/**********************************************************************************************************************
 End of function zmod_thread_entry
 *********************************************************************************************************************/

