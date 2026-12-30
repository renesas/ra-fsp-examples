/***********************************************************************************************************************
 * File Name    : emwin_thread_entry.c
 * Description  : Contains variables and functions used in emwin_thread_entry.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#include "emwin_thread.h"
#include "oled_drivers.h"
#include "GUI.h"
#include "Application.h"

BaseType_t xHigherPriorityTaskWoken = pdFALSE;

/* emWin Thread entry function */
/* pvParameters contains TaskHandle_t */
void emwin_thread_entry(void *pvParameters)
{
    FSP_PARAMETER_NOT_USED (pvParameters);

    /* Start up emWin. */
    MainTask();

    while (1)
    {
        GUI_Exec();

        vTaskDelay (1);
    }
}

void sci_spi_callback (spi_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case SPI_EVENT_TRANSFER_COMPLETE:
        {
            xHigherPriorityTaskWoken = pdFALSE;
            xSemaphoreGiveFromISR(g_spi_done_semaphore, &xHigherPriorityTaskWoken);
            portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
            break;
        }
        default:
            break;
    }

}
