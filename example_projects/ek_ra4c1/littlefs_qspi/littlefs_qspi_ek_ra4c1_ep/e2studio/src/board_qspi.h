/***********************************************************************************************************************
 * File Name    : board_qspi.h
 * Description  : Contains macros, data structures, and functions used in board_qspi.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2024 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef BOARD_QSPI_H_
#define BOARD_QSPI_H_

#include <stdint.h>
#include "hal_data.h"

/* Macro for the RESET#/SIO3 pin of the QSPI flash device */
#if defined (BOARD_RA4C1_EK)
#define RESET_SIO3_PIN              (BSP_IO_PORT_05_PIN_05)
#else
#define RESET_SIO3_PIN              (BSP_IO_PORT_03_PIN_10)
#endif /* Specific board */

/* Macros for the commands of the QSPI flash device */
#define WRITE_ENABLE                (0x06)
#define WRITE_DISABLE               (0x04)
#define READ_STATUS_REG             (0x05)
#define READ_CONFIG_REG             (0x15)
#define WRITE_STATUS_REG            (0x01)
#define ENABLE_QPI                  (0x35)
#define EXIT_QPI                    (0xF5)
#define ENTER_4BYTE_MODE            (0xB7)

/* Macro for the QE bit in the status register of the QSPI flash device */
#define QE_BIT_ENABLE               (0x40)

/* Macro for the 4-byte mode bit in the configuration register of the QSPI flash device */
#define FOUR_BYTE_BIT_ENABLE        (0x20)

/* Macro for the start address of the QSPI flash device */
#define QSPI_START_ADDRESS          (0x60000000)

/* Macro for the 32 KB block size of the QSPI flash device */
#define QSPI_32KB_BLOCK_SIZE        (0x8000)

/* Macro for the size of the data buffer used for the QSPI flash device commands */
#define DATA_SIZE                   (8U)

/* Macro for the time unit of the QSPI flash device */
#define QSPI_TIME_UNIT              (BSP_DELAY_UNITS_MICROSECONDS)

/* Macro for the reset time of the QSPI flash device (10 ms) */
#define QSPI_TIME_RESET             (10000U)

/* Macro for the 32 KB block erase time of the QSPI flash device (Typical: 0.18 s, Max: 1 s) */
#define QSPI_TIME_32KB_BLOCK_ERASE  (1000000U)

/* Enumeration for the QSPI protocol */
typedef enum qspi_protocol
{
    QSPI_EXTENDED_SPI_PROTOCOL = 0,
    QSPI_DUAL_SPI_PROTOCOL     = 1,
    QSPI_QUAD_SPI_PROTOCOL     = 2
} qspi_protocol_t;

/* Function declarations */
fsp_err_t qspi_init(void);
fsp_err_t erase_qspi_flash(uint32_t erase_size);

#endif /* BOARD_QSPI_H_ */
