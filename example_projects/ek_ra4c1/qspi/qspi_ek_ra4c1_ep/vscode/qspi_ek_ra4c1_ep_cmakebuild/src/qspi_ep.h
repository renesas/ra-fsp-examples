/***********************************************************************************************************************
 * File Name    : qspi_ep.h
 * Description  : Contains data structures and functions used in qspi_ep.c
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef QSPI_EP_H_
#define QSPI_EP_H_

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "hal_data.h"

/* Macro for the reset value */
#define RESET_VALUE                     (0x00)

/* Macro for QSPI flash device pin */
#ifdef BOARD_RA6E2_EK
#define QSPI_SIO3                       (BSP_IO_PORT_01_PIN_03)
#elif defined BOARD_RA4L1_EK || defined BOARD_RA4C1_EK || defined BOARD_RA4M2_EK
#define QSPI_SIO3                       (BSP_IO_PORT_05_PIN_05)
#else
#define QSPI_SIO3                       (BSP_IO_PORT_03_PIN_10)
#endif /* Specific board */

/* Macro for QSPI device */
#ifdef BOARD_RA6E2_EK
#define QSPI_DEVICE_AT25SF128A          (1U)
#define STATUS_REG_PAYLOAD              {0x01,0x00}         /* Status register payload */
#define SET_SREG_VALUE                  (0x00)              /* Data written to status register */
#define SREG_SIZE                       (0x02)              /* SREG payload size */
#define QSPI_CHIP                       "Adesto AT25S in extended SPI mode"
#else
#define QSPI_DEVICE_MX25L               (1U)
#define STATUS_REG_PAYLOAD              {0x01,0x40,0x00}    /* Status register payload */
#define SET_SREG_VALUE                  (0x40)              /* Data written to status register */
#define QSPI_MX25L_CMD_EXIT_QPI_MODE    (0xF5)              /* QPI mode exit command */
#define QSPI_MX25L_CMD_ENTER_QPI_MODE   (0x35)              /* QPI mode entry command */
#define SREG_SIZE                       (0x03)              /* SREG payload size */
#define QSPI_CHIP                       "Macronix MX25L in QPI mode and extended SPI mode"
#endif /* BOARD_RA6E2_EK */

/* QSPI flash page number to be written */
#define PAGE_FIRST                      (0U)

/* QSPI flash page size */
#define PAGE_WRITE_SIZE                 (256U)

/* QSPI flash address through page */
#define QSPI_FLASH_ADDRESS(page_no)     ((uint8_t *) (QSPI_DEVICE_START_ADDRESS + ((page_no) * PAGE_WRITE_SIZE)))

/* Sector size of QSPI flash device */
#define SECTOR_SIZE                     (4096U)

/* Default memory value */
#define DEFAULT_MEM_VAL                 (0xFF)

/* Function declarations */
fsp_err_t init_qspi(spi_flash_cfg_t const * const p_cfg);
fsp_err_t enable_write_qspi(void);
fsp_err_t write_read_status_reg(void);
fsp_err_t erase_qspi(void);
fsp_err_t write_qspi(void);
fsp_err_t set_qpi_mode(void);
void deinit_qspi(const spi_flash_protocol_t spi_protocol_mode);
void exit_qpi_and_reset(void);

#endif /* QSPI_EP_H_ */
