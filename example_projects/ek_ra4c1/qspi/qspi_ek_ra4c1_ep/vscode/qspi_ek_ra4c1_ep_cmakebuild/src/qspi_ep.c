/***********************************************************************************************************************
 * File Name    : qspi_ep.c
 * Description  : Contains data structures and functions used in qspi_ep.c
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "qspi_ep.h"

/* Private function */
static fsp_err_t get_flash_status(void);

/*******************************************************************************************************************//**
 * @brief     This function initializes the QSPI module.
 * @param[in] p_cfg                     Pointer to the QSPI configuration.
 * @retval    FSP_SUCCESS               Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
fsp_err_t init_qspi(spi_flash_cfg_t const * const p_cfg)
{
    return R_QSPI_Open(&g_qspi_ctrl, p_cfg);
}

/*******************************************************************************************************************//**
 * @brief     This function de-initializes the QSPI module.
 * @param[in] spi_protocol_mode         Current SPI flash protocol mode.
 * @retval    None.
 **********************************************************************************************************************/
void deinit_qspi(const spi_flash_protocol_t spi_protocol_mode)
{
    if (g_qspi_ctrl.open)
    {
        /* If QPI is active mode then Exit QPI mode from flash device before QSPI close */
        if (SPI_FLASH_PROTOCOL_QPI == spi_protocol_mode)
        {
#ifndef QSPI_DEVICE_AT25SF128A
            uint8_t data_exit_qpi = QSPI_MX25L_CMD_EXIT_QPI_MODE;
            R_QSPI_DirectWrite(&g_qspi_ctrl, &data_exit_qpi, 1U, false);
#endif /* QSPI_DEVICE_AT25SF128A */
        }

        /* Close QSPI module */
        R_QSPI_Close(&g_qspi_ctrl);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function enables write operations on the QSPI flash device.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Enabled successfully.
 * @retval    Any other error codes     Failed to enable.
 **********************************************************************************************************************/
fsp_err_t enable_write_qspi(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Write enable for further operations */
    err = R_QSPI_DirectWrite(&g_qspi_ctrl, &(g_qspi_cfg.write_enable_command), 1U, false);
    if (FSP_SUCCESS == err)
    {
        err = get_flash_status();
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function writes and verifies the QSPI flash status register.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Written and verified successfully.
 * @retval    Any other error codes     Failed to write or verify.
 **********************************************************************************************************************/
fsp_err_t write_read_status_reg(void)
{
    fsp_err_t err = FSP_SUCCESS;
    uint8_t data_sreg[SREG_SIZE] = STATUS_REG_PAYLOAD;
    uint8_t data_sreg_read = RESET_VALUE;

    /* Write QSPI flash status register
     * This is required to make sure the device is ready for general
     * read write operation,
     * This performs settings such as physical reset, WP hardware pin disable,
     * block protection lock bits clearing.
     * for more details please refer Mx25L data sheet. (EK-RA6E2 please refer AT25SF128A data sheet). */
    err = R_QSPI_DirectWrite(&g_qspi_ctrl, data_sreg, SREG_SIZE, false);
    if (FSP_SUCCESS != err)
    {
        return err;
    }
    
    err = get_flash_status();
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Verifying data written to QSPI flash status register
     * Step 1: - send command byte - 0x05
     * through R_QSPI_DirectWrite with last argument set as true
     * Step 2 - read data through R_QSPI_DirectRead */
    err = R_QSPI_DirectWrite(&g_qspi_ctrl, &(g_qspi_cfg.status_command), 1U, true);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* We should not call function get_flash_status here
     * because the CS line should not get interrupted between write read
     *
     * Also MCU <SFMCD register> is set as 0 when status register is read
     * to resume in ROM access mode hence API direct read returns error as part
     * of parameter check itself */
    err = R_QSPI_DirectRead(&g_qspi_ctrl, &data_sreg_read, 1U);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Check for status check operation here */
    err = get_flash_status();
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Verify read status register data */
    if (SET_SREG_VALUE != data_sreg_read)
    {
        return FSP_ERR_INVALID_DATA;
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function exits QPI and 4-byte address modes and resets the QSPI flash device.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void exit_qpi_and_reset(void)
{
    uint8_t data_exit_4byte = 0xE9U;      /* EX4B: exit 4-byte address mode */
#ifndef QSPI_DEVICE_AT25SF128A
    uint8_t data_exit_qpi = QSPI_MX25L_CMD_EXIT_QPI_MODE;

    /* MCU in QPI protocol: a flash device in QPI mode understands the command,
     * one in extended SPI mode ignores it */
    (void) R_QSPI_SpiProtocolSet(&g_qspi_ctrl, SPI_FLASH_PROTOCOL_QPI);
    (void) R_QSPI_DirectWrite(&g_qspi_ctrl, &data_exit_qpi, 1U, false);
    (void) R_QSPI_SpiProtocolSet(&g_qspi_ctrl, SPI_FLASH_PROTOCOL_EXTENDED_SPI);
#endif /* QSPI_DEVICE_AT25SF128A */

    /* The 3-byte addresses of this EP need the flash device out of 4-byte
     * address mode (littlefs_qspi leaves it in it) */
    (void) R_QSPI_DirectWrite(&g_qspi_ctrl, &data_exit_4byte, 1U, false);

    /* RESET#/SIO3 as output: low for 10 milliseconds resets the flash device */
    (void) R_IOPORT_PinCfg(&g_ioport_ctrl, QSPI_SIO3, (uint32_t) IOPORT_CFG_PORT_DIRECTION_OUTPUT |
                           (uint32_t) IOPORT_CFG_PORT_OUTPUT_HIGH);
    (void) R_IOPORT_PinWrite(&g_ioport_ctrl, QSPI_SIO3, BSP_IO_LEVEL_LOW);
    R_BSP_SoftwareDelay(10000U, BSP_DELAY_UNITS_MICROSECONDS);
    (void) R_IOPORT_PinWrite(&g_ioport_ctrl, QSPI_SIO3, BSP_IO_LEVEL_HIGH);
    R_BSP_SoftwareDelay(10000U, BSP_DELAY_UNITS_MICROSECONDS);

    /* RESET#/SIO3 back to the QSPI peripheral */
    (void) R_IOPORT_PinCfg(&g_ioport_ctrl, QSPI_SIO3, (uint32_t) IOPORT_CFG_DRIVE_HIGH |
                           (uint32_t) IOPORT_CFG_PERIPHERAL_PIN | (uint32_t) IOPORT_PERIPHERAL_QSPI);
}

/*******************************************************************************************************************//**
 * @brief     This function enables QPI mode on the QSPI flash device and MCU.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Enabled successfully.
 * @retval    Any other error codes     Failed to enable.
 **********************************************************************************************************************/
fsp_err_t set_qpi_mode(void)
{
    fsp_err_t err = FSP_SUCCESS;

#ifndef QSPI_DEVICE_AT25SF128A
    /* Write enable once again section 9-1 states that
     * we should do it before sending 0x35 to flash device */
    err = enable_write_qspi();
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Send QPI mode enable command in flash device
     * Note - no status register read after this operation
     * because flash device has gone in QPI mode
     * and MCU at this point is in extended SPI mode only.
     * vice versa same is applicable while exiting QPI mode too */
    uint8_t data_qpi_en = QSPI_MX25L_CMD_ENTER_QPI_MODE;
    err = R_QSPI_DirectWrite(&g_qspi_ctrl, &data_qpi_en, 1U, false);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Command byte transferred to flash-> NOW  set the QPI protocol in MCU run time */
    err = R_QSPI_SpiProtocolSet(&g_qspi_ctrl, SPI_FLASH_PROTOCOL_QPI);
#endif /* QSPI_DEVICE_AT25SF128A */

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function erases and verifies a sector of the QSPI flash device.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Erased and verified successfully.
 * @retval    Any other error codes     Failed to erase or verify.
 **********************************************************************************************************************/
fsp_err_t erase_qspi(void)
{
    fsp_err_t err = FSP_SUCCESS;
    uint8_t *p_mem_addr = (uint8_t *)QSPI_DEVICE_START_ADDRESS;

    err = R_QSPI_Erase(&g_qspi_ctrl, p_mem_addr, SECTOR_SIZE);
    if (FSP_SUCCESS == err)
    {
        err = get_flash_status();
        if (FSP_SUCCESS != err)
        {
            return err;
        }

        /* Validating erase */
        for (uint16_t mem_index = RESET_VALUE; mem_index < SECTOR_SIZE; mem_index++)
        {
            if (DEFAULT_MEM_VAL != p_mem_addr[mem_index])
            {
                return FSP_ERR_ERASE_FAILED;
            }
        }
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function writes and verifies data in the QSPI flash device.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Written and verified successfully.
 * @retval    Any other error codes     Failed to write or verify.
 **********************************************************************************************************************/
fsp_err_t write_qspi(void)
{
    fsp_err_t err = FSP_SUCCESS;
    uint8_t data_write[PAGE_WRITE_SIZE] = {RESET_VALUE,};
    uint8_t verify_written_data[PAGE_WRITE_SIZE] = {RESET_VALUE,};

    /* Fill the data write buffer further to be written in QSPI flash device */
    for (uint16_t write_index = RESET_VALUE; write_index < PAGE_WRITE_SIZE; write_index++)
    {
        data_write[write_index] = (uint8_t)write_index;
    }

    /* Write data to QSPI Flash */
    err = R_QSPI_Write(&g_qspi_ctrl, data_write, (uint8_t *)QSPI_FLASH_ADDRESS(PAGE_FIRST), PAGE_WRITE_SIZE);
    if (FSP_SUCCESS == err)
    {
        err = get_flash_status();
        if (FSP_SUCCESS != err)
        {
            return err;
        }

        /* Read data from QSPI memory region */
        memcpy(verify_written_data, (uint8_t *)QSPI_FLASH_ADDRESS(PAGE_FIRST), PAGE_WRITE_SIZE);

        /* Verify the written data */
        if (0 != memcmp(verify_written_data, data_write, PAGE_WRITE_SIZE))
        {
            return FSP_ERR_INVALID_DATA;
        }
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function waits until the QSPI flash device is ready.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Flash device is ready.
 * @retval    Any other error codes     Failed to get.
 **********************************************************************************************************************/
static fsp_err_t get_flash_status(void)
{
    spi_flash_status_t status = {.write_in_progress = true};
    int32_t time_out = INT32_MAX;
    fsp_err_t err = FSP_SUCCESS;

    do
    {
        /* Get status from QSPI flash device */
        err = R_QSPI_StatusGet(&g_qspi_ctrl, &status);
        if (FSP_SUCCESS != err)
        {
            return err;
        }

        /* Decrement time out to avoid infinite loop in case of consistent failure */
        --time_out;

        if (RESET_VALUE >= time_out)
        {
            return FSP_ERR_TIMEOUT;
        }

    }while (false != status.write_in_progress);

    return err;
}
