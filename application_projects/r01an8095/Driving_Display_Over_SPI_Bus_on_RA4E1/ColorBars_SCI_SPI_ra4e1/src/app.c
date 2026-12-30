/***********************************************************************************************************************
 * File Name    : app.c
 * Description  : Contains variables and functions used in app.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#include "app_data.h"
#include "oled_drivers.h"
#include "bsp_api.h"

void app_entry(void)
{
    fsp_err_t err = FSP_SUCCESS;
    g_transfer_complete = false;

    /* Initialize MCU hardware */
    err = R_SCI_SPI_Open(&g_spi_ctrl, &g_spi_cfg);
    APP_ERR_TRAP(err);

    /* Make sure OLED's CS is low. */
    pin_set(OLED_CS, BSP_IO_LEVEL_LOW);

    /* Initialize LCD */
    OLED_Init_128128_SSD1351();

    /* Send color bars to the OLED's GDDRAM */
    OLED_FillScreen_ColorBars();

    while(1)
    {
        ;
    }

}

void sci_spi_callback (spi_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case SPI_EVENT_TRANSFER_COMPLETE:
            g_transfer_complete = true;
            break;

        default:
            break;
    }

}
