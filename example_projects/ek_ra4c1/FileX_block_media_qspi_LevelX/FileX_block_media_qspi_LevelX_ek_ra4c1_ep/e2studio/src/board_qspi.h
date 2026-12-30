/***********************************************************************************************************************
 * File Name    : board_qspi.h
 * Description  : Contains macros, data structures, and functions used in board_qspi.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef BOARD_QSPI_H_
#define BOARD_QSPI_H_

#include "hal_data.h"

/* Macro for QSPI flash device pin */
#if defined (BOARD_RA6E2_EK)
#define QSPI_SIO3                   (BSP_IO_PORT_01_PIN_03)
#elif defined (BOARD_RA4L1_EK) || defined (BOARD_RA4C1_EK)
#define QSPI_SIO3                   (BSP_IO_PORT_05_PIN_05)
#else
#define QSPI_SIO3                   (BSP_IO_PORT_03_PIN_10)
#endif /* Specific board */

/* Macros for QSPI flash device commands */
#define READ_STATUS_REG             (0x05)
#define WRITE_ENABLE                (0x06)
#define WRITE_DISABLE               (0x04)
#define RDID                        (0x9F)

#if defined (BOARD_RA6E2_EK)
#define QSPI_DEVICE_AT25SF128A      (1)
#define MX_MANUFACTURER_ID          (0x1F)
#define MEMORY_TYPE                 (0x89)
#define MEMORY_DENSITY              (0x01)
#define READ_STATUS_REG_2           (0x35)
#define WRITE_STATUS_REG_2          (0x31)
#else
#define QSPI_DEVICE_MX25L           (1)
#define READ_CONFIG_REG             (0x15)
#define WRITE_STATUS_REG            (0x01)
#define QPIID                       (0xAF)
#define ENABLE_4BYTE                (0xB7)
#define ENABLE_QPI                  (0x35)
#define EXIT_QPI                    (0xF5)
#define MX_MANUFACTURER_ID          (0xC2)
#define MEMORY_TYPE                 (0x20)
#define MEMORY_DENSITY              (0x19)
#endif /* Specific board */

/* Enumeration for the QSPI protocol */
typedef enum qspi_protocol
{
    QSPI_EXTENDED_SPI_PROTOCOL = 0,
    QSPI_DUAL_SPI_PROTOCOL = 1,
    QSPI_QUAD_SPI_PROTOCOL = 2
} qspi_protocol;

/* Function declaration */
fsp_err_t qspi_setup(spi_flash_ctrl_t * p_ctrl, spi_flash_cfg_t const * const p_cfg);

#endif /* BOARD_QSPI_H_ */
