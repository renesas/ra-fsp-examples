/***********************************************************************************************************************
 * File Name    : board_qspi.c
 * Description  : Contains data structures and functions used in board_qspi.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2024 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "board_qspi.h"
#include "littlefs_qspi_ep.h"

/* Private function */
static fsp_err_t qspi_wait_operation(uint32_t timeout);

/***********************************************************************************************************************
 * Function Name: qspi_init.
 * Description  : This function initializes the QSPI module and the QSPI flash device.
 * Arguments    : None.
 * Return Value : FSP_SUCCESS               Initialized successfully.
 *                Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
fsp_err_t qspi_init(void)
{
    fsp_err_t err = FSP_SUCCESS;
    uint8_t write_data[DATA_SIZE] = {RESET_VALUE};
    uint8_t status_reg = RESET_VALUE;
    uint8_t config_reg = RESET_VALUE;
    spi_flash_status_t wip = {RESET_VALUE};

    /* Open the QSPI module */
    err = R_QSPI_Open(&g_qspi_ctrl, &g_qspi_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Exit the Quad mode in the QSPI flash device if any
     * This enables the RESET function of the RESET#/SIO3 pin */
    write_data[0] = EXIT_QPI;
    err = R_QSPI_DirectWrite(&g_qspi_ctrl, write_data, 1, false);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Set the RESET#/SIO3 pin in I/O mode */
    err = R_IOPORT_PinCfg(&g_ioport_ctrl, RESET_SIO3_PIN, IOPORT_CFG_PORT_DIRECTION_OUTPUT |
                          IOPORT_CFG_PORT_OUTPUT_HIGH);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Reset the QSPI flash device */
    err = R_IOPORT_PinWrite(&g_ioport_ctrl, RESET_SIO3_PIN, BSP_IO_LEVEL_LOW);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Wait 10 ms */
    R_BSP_SoftwareDelay(QSPI_TIME_RESET, QSPI_TIME_UNIT);

    err = R_IOPORT_PinWrite(&g_ioport_ctrl, RESET_SIO3_PIN, BSP_IO_LEVEL_HIGH);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Set the RESET#/SIO3 pin in peripheral mode */
    err = R_IOPORT_PinCfg(&g_ioport_ctrl, RESET_SIO3_PIN, ((uint32_t)IOPORT_CFG_DRIVE_HIGH |
                          (uint32_t)IOPORT_CFG_PERIPHERAL_PIN | (uint32_t)IOPORT_PERIPHERAL_QSPI));
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Set the QSPI protocol to the extended mode */
    R_QSPI->SFMSPC_b.SFMSPI = QSPI_EXTENDED_SPI_PROTOCOL;

    /* Read the configuration register */
    write_data[0] = READ_CONFIG_REG;
    err = R_QSPI_DirectWrite(&g_qspi_ctrl, write_data, 1, true);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    err = R_QSPI_DirectRead(&g_qspi_ctrl, &config_reg, 1);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Read the status register */
    write_data[0] = READ_STATUS_REG;
    err = R_QSPI_DirectWrite(&g_qspi_ctrl, write_data, 1, true);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    err = R_QSPI_DirectRead(&g_qspi_ctrl, &status_reg, 1);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Set the QE bit in the status register if it has not been set up yet */
    if (QE_BIT_ENABLE != (status_reg & QE_BIT_ENABLE))
    {
        /* Write enable */
        write_data[0] = WRITE_ENABLE;
        err = R_QSPI_DirectWrite(&g_qspi_ctrl, write_data, 1, false);
        if (FSP_SUCCESS != err)
        {
            return err;
        }

        /* Write the status register and set the QE bit to 1 */
        write_data[0] = WRITE_STATUS_REG;
        write_data[1] = (uint8_t)(status_reg | QE_BIT_ENABLE);
        write_data[2] = config_reg;
        err = R_QSPI_DirectWrite(&g_qspi_ctrl, write_data, 3, false);
        if (FSP_SUCCESS != err)
        {
            return err;
        }

        /* Wait until the write operation completes */
        wip.write_in_progress = true;
        while (wip.write_in_progress)
        {
            err = R_QSPI_StatusGet(&g_qspi_ctrl, &wip);
            if (FSP_SUCCESS != err)
            {
                return err;
            }
        }

        /* Write disable */
        write_data[0] = WRITE_DISABLE;
        err = R_QSPI_DirectWrite(&g_qspi_ctrl, write_data, 1, false);
        if (FSP_SUCCESS != err)
        {
            return err;
        }
    }

    /* Enter the 4-byte mode in the QSPI flash device */
    write_data[0] = ENTER_4BYTE_MODE;
    err = R_QSPI_DirectWrite(&g_qspi_ctrl, write_data, 1, false);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Read the configuration register to verify the 4-byte mode bit */
    write_data[0] = READ_CONFIG_REG;
    err = R_QSPI_DirectWrite(&g_qspi_ctrl, write_data, 1, true);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    err = R_QSPI_DirectRead(&g_qspi_ctrl, &config_reg, 1);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    if (FOUR_BYTE_BIT_ENABLE != (config_reg & FOUR_BYTE_BIT_ENABLE))
    {
        return FSP_ERR_ABORTED;
    }

    /* Enable the QPI mode in the QSPI flash device */
    write_data[0] = ENABLE_QPI;
    err = R_QSPI_DirectWrite(&g_qspi_ctrl, write_data, 1, false);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Set the QSPI protocol to the Quad mode */
    R_QSPI->SFMSPC_b.SFMSPI = QSPI_QUAD_SPI_PROTOCOL;

    /* Close the QSPI module */
    err = R_QSPI_Close(&g_qspi_ctrl);

    return err;
}
/***********************************************************************************************************************
 * End of function qspi_init
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: erase_qspi_flash.
 * Description  : This function erases the QSPI flash device using the lower-level flash APIs.
 * Arguments    : erase_size                The size of the flash area to be erased.
 * Return Value : FSP_SUCCESS               Erased successfully.
 *                Any other error codes     Failed to erase.
 **********************************************************************************************************************/
fsp_err_t erase_qspi_flash(uint32_t erase_size)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Open the QSPI module if it is not open yet */
    if (RESET_VALUE == g_qspi_ctrl.open)
    {
        err = R_QSPI_Open(&g_qspi_ctrl, &g_qspi_cfg);
        if (FSP_SUCCESS != err)
        {
            return err;
        }
    }

    if (SPI_FLASH_ERASE_SIZE_CHIP_ERASE == erase_size)
    {
        /* Erase the entire flash */
        err = R_QSPI_Erase(&g_qspi_ctrl, (uint8_t *)QSPI_START_ADDRESS, SPI_FLASH_ERASE_SIZE_CHIP_ERASE);
        if (FSP_SUCCESS != err)
        {
            return err;
        }

        err = qspi_wait_operation(UINT32_MAX);
        if (FSP_SUCCESS != err)
        {
            return err;
        }
    }
    else if (QSPI_32KB_BLOCK_SIZE == erase_size)
    {
        /* Erase the first 32 KB of the flash */
        err = R_QSPI_Erase(&g_qspi_ctrl, (uint8_t *)QSPI_START_ADDRESS, QSPI_32KB_BLOCK_SIZE);
        if (FSP_SUCCESS != err)
        {
            return err;
        }

        err = qspi_wait_operation(QSPI_TIME_32KB_BLOCK_ERASE);
        if (FSP_SUCCESS != err)
        {
            return err;
        }
    }
    else
    {
        return FSP_ERR_INVALID_ARGUMENT;
    }

    return err;
}
/***********************************************************************************************************************
 * End of function erase_qspi_flash
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: qspi_wait_operation.
 * Description  : This function waits until the QSPI operation completes.
 * Arguments    : timeout                   The maximum waiting time.
 * Return Value : FSP_SUCCESS               The operation completed successfully.
 *                Any other error codes     Failed to get the status of the QSPI flash device.
 **********************************************************************************************************************/
static fsp_err_t qspi_wait_operation(uint32_t timeout)
{
    fsp_err_t err = FSP_SUCCESS;
    spi_flash_status_t status = {RESET_VALUE};

    status.write_in_progress = true;
    while (status.write_in_progress)
    {
        /* Get the status of the QSPI flash device */
        err = R_QSPI_StatusGet(&g_qspi_ctrl, &status);
        if (FSP_SUCCESS != err)
        {
            return err;
        }

        if (RESET_VALUE == timeout)
        {
            return FSP_ERR_TIMEOUT;
        }

        R_BSP_SoftwareDelay(1, QSPI_TIME_UNIT);
        timeout--;
    }

    return err;
}
/***********************************************************************************************************************
 * End of function qspi_wait_operation
 **********************************************************************************************************************/
