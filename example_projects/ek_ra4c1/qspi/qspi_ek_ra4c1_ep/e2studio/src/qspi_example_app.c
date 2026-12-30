/***********************************************************************************************************************
 * File Name    : qspi_example_app.c
 * Description  : Example application layer for the QSPI EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - hal_entry.c calls a single function: qspi_example_app_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "qspi_ep.h"
#include "console/uart_console.h"
#include "qspi_example_app.h"

/* Private function */
static void handle_error(fsp_err_t err, const char * err_str, const spi_flash_protocol_t spi_protocol_mode);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the QSPI example application.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void qspi_example_app_run(void)
{
    fsp_err_t err = FSP_SUCCESS;
    fsp_pack_version_t version = {RESET_VALUE};

    uint32_t status = uart_console_init();
    if (FSP_SUCCESS != status)
    {
        return;     /* UART failed to open — cannot print anything */
    }

    /* Get FLEX pack version information */
    R_FSP_VersionGet(&version);

    /* Example project information printed on the terminal */
    printf(BANNER_INFO, version.version_id_b.major, version.version_id_b.minor, version.version_id_b.patch);
    printf(EP_INFO);

    if (SPI_FLASH_PROTOCOL_QPI == g_qspi_cfg.spi_protocol)
    {
#ifdef QSPI_DEVICE_AT25SF128A
        handle_error(FSP_ERR_UNSUPPORTED, "AT25SF128A does not support QPI mode", g_qspi_cfg.spi_protocol);
#endif /* QSPI_DEVICE_AT25SF128A */

        /* This needs to be done since QPI is set by user in configuration
         * and it sets QPI only in MCU but not in flash device
         * so as a system (MCU + QSPI flash device) QPI mode does not get set by
         * simply calling only R_QSPI_Open in QPI mode.
         * Rather QPI mode enabling has to be done in Flash device as well
         * So opening the driver in extended SPI mode only
         * and QPI mode is enabled when set_qpi_mode sub-function is called */
        spi_flash_cfg_t l_qspi_cfg;

        memcpy((spi_flash_cfg_t *)&l_qspi_cfg, (spi_flash_cfg_t *)&g_qspi_cfg, sizeof (spi_flash_cfg_t));
        l_qspi_cfg.spi_protocol = SPI_FLASH_PROTOCOL_EXTENDED_SPI;

        printf("\r\n\r\nUser selected QPI mode");

        /* Open QSPI with local configuration */
        err = init_qspi(&l_qspi_cfg);
        handle_error(err, "qspi_init QPI mode failed", g_qspi_cfg.spi_protocol);
    }
    else
    {
        printf("\r\n\r\nUser selected extended SPI mode");

        /* Open QSPI in extended SPI mode */
        err = init_qspi(&g_qspi_cfg);
        handle_error(err, "qspi_init extended SPI mode failed", g_qspi_cfg.spi_protocol);
    }

    /* Another EP (littlefs_qspi, FileX_block_media_qspi_LevelX,...) can have left the flash device in QPI mode:
     * the commands below are sent in extended SPI mode, so put the flash device in extended SPI mode first
     * and reset it */
    exit_qpi_and_reset();

    /* Write enable for further operations */
    err = enable_write_qspi();
    handle_error(err, "enable_write_qspi failed", SPI_FLASH_PROTOCOL_EXTENDED_SPI);

    /* Write, read and verify status register */
    err = write_read_status_reg();
    handle_error(err, "write_read_status_reg failed", SPI_FLASH_PROTOCOL_EXTENDED_SPI);
#ifndef QSPI_DEVICE_AT25SF128A
    /* Set QPI mode in flash and MCU device */
    if (SPI_FLASH_PROTOCOL_QPI == g_qspi_cfg.spi_protocol)
    {
        err = set_qpi_mode();
        handle_error(err, "qpi_mode_set failed", SPI_FLASH_PROTOCOL_EXTENDED_SPI);
        printf("\r\n\r\nSetting QPI mode: Sent QPI enabling command byte to flash");
        printf("\r\n\r\nSetting QPI mode: Set QPI mode in MCU");
    }
#endif /* QSPI_DEVICE_AT25SF128A */
    /* Erase QSPI flash */
    err = erase_qspi();
    handle_error(err, "erase_qspi failed", g_qspi_cfg.spi_protocol);

    /* Write data to QSPI flash */
    err = write_qspi();
    handle_error(err, "write_qspi failed", g_qspi_cfg.spi_protocol);
    printf("\r\n\r\nData read matches with written data"
           "\r\n\r\nQSPI operation successful\r\n");

    /* Close QSPI module */
    deinit_qspi(g_qspi_cfg.spi_protocol);
}

/*******************************************************************************************************************//**
 * @brief     This function handles an error by printing error message and code, de-initializing the related modules,
 *            and entering a trap state.
 * @param[in] err                       Error code.
 * @param[in] err_str                   Error message.
 * @param[in] spi_protocol_mode         SPI protocol mode.
 * @retval    None.
 **********************************************************************************************************************/
static void handle_error(fsp_err_t err, const char * err_str, const spi_flash_protocol_t spi_protocol_mode)
{
    if (FSP_SUCCESS != err)
    {
        printf("\r\n\r\n[ERR] %s", err_str);
        printf("\r\n\r\nReturned Error Code: 0x%x", (unsigned int)err);
        uart_console_flush();
        deinit_qspi(spi_protocol_mode);
        __BKPT(0);
    }
}
