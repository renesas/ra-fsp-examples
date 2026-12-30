/***********************************************************************************************************************
 * File Name    : board_qspi.c
 * Description  : Contains data structures and functions used in board_qspi.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdbool.h>
#include "board_qspi.h"

/*******************************************************************************************************************//**
 * @brief     This function initializes the QSPI flash device, enables the Quad mode and checks the device ID.
 * @param[in] p_ctrl                    Pointer to the QSPI control block.
 * @param[in] p_cfg                     Pointer to the QSPI configuration.
 * @retval    FSP_SUCCESS               Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
fsp_err_t qspi_setup(spi_flash_ctrl_t * p_ctrl, spi_flash_cfg_t const * const p_cfg)
{
    fsp_err_t err = FSP_SUCCESS;
    uint8_t write_data[8];
    uint8_t read_data[8];
    uint8_t status_reg;
    uint8_t config_reg;

    err = R_QSPI_Open(p_ctrl, p_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Exit QPI mode, if enabled, to restore the RESET function of the RESET#/SIO3 pin */
#ifdef QSPI_DEVICE_MX25L
    write_data[0] = EXIT_QPI;
    err = R_QSPI_DirectWrite(p_ctrl, write_data, 1, false);
    if (FSP_SUCCESS != err)
    {
        return err;
    }
#endif /* QSPI_DEVICE_MX25L */

    /* Set RESET#/SIO3 pin in I/O mode */
    err = R_IOPORT_PinCfg(&g_ioport_ctrl, QSPI_SIO3, IOPORT_CFG_PORT_DIRECTION_OUTPUT | IOPORT_CFG_PORT_OUTPUT_HIGH);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Reset QSPI flash device */
    err = R_IOPORT_PinWrite(&g_ioport_ctrl, QSPI_SIO3, BSP_IO_LEVEL_LOW);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Wait 10 ms */
    R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);
    err = R_IOPORT_PinWrite(&g_ioport_ctrl, QSPI_SIO3, BSP_IO_LEVEL_HIGH);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Set RESET#/SIO3 pin in Peripheral mode */
    err = R_IOPORT_PinCfg(&g_ioport_ctrl, QSPI_SIO3,
                          ((uint32_t)IOPORT_CFG_DRIVE_HIGH |
                           (uint32_t)IOPORT_CFG_PERIPHERAL_PIN |
                           (uint32_t)IOPORT_PERIPHERAL_QSPI));
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Set QSPI protocol to Extended mode */
    R_QSPI->SFMSPC_b.SFMSPI = QSPI_EXTENDED_SPI_PROTOCOL;

    /* Read ID */
    write_data[0] = RDID;
    memset(read_data, 0, sizeof(read_data));
    err = R_QSPI_DirectWrite(p_ctrl, write_data, 1, true);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    err = R_QSPI_DirectRead(p_ctrl, read_data, 3);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    if ((MX_MANUFACTURER_ID != read_data[0]) || (MEMORY_TYPE != read_data[1]) || (MEMORY_DENSITY != read_data[2]))
    {
        return FSP_ERR_ASSERTION;
    }

#ifdef QSPI_DEVICE_MX25L
    /* Read configure register */
    write_data[0] = READ_CONFIG_REG;
    err = R_QSPI_DirectWrite(p_ctrl, write_data, 1, true);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    err = R_QSPI_DirectRead(p_ctrl, &config_reg, 1);
    if (FSP_SUCCESS != err)
    {
        return err;
    }
    /* Read status register */
    write_data[0] = READ_STATUS_REG;
#elif QSPI_DEVICE_AT25SF128A
    /* Read status register */
    write_data[0] = READ_STATUS_REG_2;
#endif /* Specific QSPI device */

    err = R_QSPI_DirectWrite(p_ctrl, write_data, 1, true);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    err = R_QSPI_DirectRead(p_ctrl, &status_reg, 1);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

#ifdef QSPI_DEVICE_MX25L
    /* Set the QE bit in the status register if not already set */
    if ((1U << 6) != (status_reg & (1U << 6)))
    {
        /* Write enable */
        write_data[0] = WRITE_ENABLE;
        err = R_QSPI_DirectWrite(p_ctrl, write_data, 1, false);
        if (FSP_SUCCESS != err)
        {
            return err;
        }

        /* Write status register */
        write_data[0] = WRITE_STATUS_REG;

        /* Set QE bit = 1 */
        write_data[1] = (uint8_t)(status_reg | (1U << 6));
        write_data[2] = config_reg;
        err = R_QSPI_DirectWrite(p_ctrl, write_data, 3, false);
        if (FSP_SUCCESS != err)
        {
            return err;
        }

        spi_flash_status_t wip;
        wip.write_in_progress = 1;
        while (1 == wip.write_in_progress)
        {
            err = R_QSPI_StatusGet(p_ctrl, &wip);
            if (FSP_SUCCESS != err)
            {
                return err;
            }
        }

        /* Write disable */
        write_data[0] = WRITE_DISABLE;
        err = R_QSPI_DirectWrite(p_ctrl, write_data, 1, false);
        if (FSP_SUCCESS != err)
        {
            return err;
        }
    }

    /* Enable 4 Byte addressing in the QSPI device */
    write_data[0] = ENABLE_4BYTE;
    err = R_QSPI_DirectWrite(p_ctrl, write_data, 1, false);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Enable QPI in the QSPI device */
    write_data[0] = ENABLE_QPI;
    err = R_QSPI_DirectWrite(p_ctrl, write_data, 1, false);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Set QSPI protocol to Quad mode */
    R_QSPI->SFMSPC_b.SFMSPI = QSPI_QUAD_SPI_PROTOCOL;

    /* Check we can still communicate with the QSPI memory */
    /* Read ID in QPI */
    write_data[0] = QPIID;
    memset(read_data, 0, sizeof(read_data));
    err = R_QSPI_DirectWrite(p_ctrl, write_data, 1, true);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    err = R_QSPI_DirectRead(p_ctrl, read_data, 3);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    if ((MX_MANUFACTURER_ID != read_data[0]) || (MEMORY_TYPE != read_data[1]) || (MEMORY_DENSITY != read_data[2]))
    {
        return FSP_ERR_ASSERTION;
    }
#elif QSPI_DEVICE_AT25SF128A
    /* Set the QE bit in the status register if not already set */
    if ((1U << 1) != (status_reg & (1U << 1)))
    {
        /* Write enable */
        write_data[0] = WRITE_ENABLE;
        err = R_QSPI_DirectWrite(p_ctrl, write_data, 1, false);
        if (FSP_SUCCESS != err)
        {
            return err;
        }

        /* Write status register */
        write_data[0] = WRITE_STATUS_REG_2;

        /* Set QE bit = 1 */
        write_data[1] = (uint8_t)(status_reg | (1U << 1));
        err = R_QSPI_DirectWrite(p_ctrl, write_data, 2, false);
        if (FSP_SUCCESS != err)
        {
            return err;
        }

        spi_flash_status_t wip;
        wip.write_in_progress = 1;
        while (1 == wip.write_in_progress)
        {
            err = R_QSPI_StatusGet(p_ctrl, &wip);
            if (FSP_SUCCESS != err)
            {
                return err;
            }
        }

        /* Write disable */
        write_data[0] = WRITE_DISABLE;
        err = R_QSPI_DirectWrite(p_ctrl, write_data, 1, false);
        if (FSP_SUCCESS != err)
        {
            return err;
        }
    }
#endif /* Specific QSPI device */

    err = R_QSPI_Close(p_ctrl);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    return err;
}
