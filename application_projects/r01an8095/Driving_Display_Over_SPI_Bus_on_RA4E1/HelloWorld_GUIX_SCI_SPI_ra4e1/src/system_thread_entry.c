/***********************************************************************************************************************
 * File Name    : system_thread_entry.c
 * Description  : Contains variables and functions used in system_thread_entry.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#include "system_thread.h"
#include "guix_oled_drivers.h"

/* SystemThread entry function */
void system_thread_entry(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Initialize MCU hardware. */
    err = R_SCI_SPI_Open(&g_spi_ctrl, &g_spi_cfg);
    APP_ERR_TRAP(err);

    /* Make sure OLED's chip select is low. */
    pin_set(OLED_CS, BSP_IO_LEVEL_LOW);

    /* Initialize GUIX. */
    guix_init();

    while (1)
    {
        tx_thread_sleep (1);
    }
}

void sci_spi_callback (spi_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case SPI_EVENT_TRANSFER_COMPLETE:
        {
            tx_semaphore_put(&g_spi_done_semaphore);
            break;
        }

        default:
            break;
    }

}
