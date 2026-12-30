/***********************************************************************************************************************
 * File Name    : kint_ep.h
 * Description  : Contains declarations of data structures and functions used in kint_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef KINT_EP_H_
#define KINT_EP_H_

#include "hal_data.h"

/* Macro for the reset value */
#define RESET_VALUE                 (0x00)

/* Channel masks */
typedef enum
{
    CH_MASK_0 = 0x01,
    CH_MASK_1 = 0x02,
    CH_MASK_2 = 0x04,
    CH_MASK_3 = 0x08,
    CH_MASK_4 = 0x10,
    CH_MASK_5 = 0x20,
    CH_MASK_6 = 0x40,
    CH_MASK_7 = 0x80
} channel_mask_t;

#if defined (BOARD_RA2A1_EK)
#define KEYPAD_PORT                 ((bsp_io_port_t) BSP_IO_PORT_03)

/* Keypad pin details */
#define ROW_A                       ((bsp_io_port_pin_t) BSP_IO_PORT_03_PIN_01)
#define ROW_B                       ((bsp_io_port_pin_t) BSP_IO_PORT_03_PIN_02)
#define COL_A                       ((bsp_io_port_pin_t) BSP_IO_PORT_03_PIN_03)
#define COL_B                       ((bsp_io_port_pin_t) BSP_IO_PORT_03_PIN_04)

/* Row and column bit position */
#define COL_A_BIT                   (3U)  /* P303 */
#define COL_B_BIT                   (4U)  /* P304 */
#define ROW_A_BIT                   (1U)  /* P301 */
#define ROW_B_BIT                   (2U)  /* P302 */

/* KINT channel mask of the columns */
#define COL_A_CH_MASK               (CH_MASK_6)
#define COL_B_CH_MASK               (CH_MASK_7)

#elif defined (BOARD_RA6T1_RSSK)
#define KEYPAD_PORT                 ((bsp_io_port_t) BSP_IO_PORT_01)

/* Keypad pin details */
#define ROW_A                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_01)
#define ROW_B                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_02)
#define COL_A                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_00)
#define COL_B                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_03)

/* Row and column bit position */
#define COL_A_BIT                   (0U)  /* P100 */
#define COL_B_BIT                   (3U)  /* P103 */
#define ROW_A_BIT                   (1U)  /* P101 */
#define ROW_B_BIT                   (2U)  /* P102 */

/* KINT channel mask of the columns */
#define COL_A_CH_MASK               (CH_MASK_0)
#define COL_B_CH_MASK               (CH_MASK_3)

#elif defined (BOARD_RA2E2_EK)
#define KEYPAD_PORT                 ((bsp_io_port_t) BSP_IO_PORT_01)

/* Keypad pin details */
#define ROW_A                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_11)
#define ROW_B                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_12)
#define COL_A                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_10)
#define COL_B                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_09)

/* Row and column bit position */
#define COL_A_BIT                   (10U) /* P110 */
#define COL_B_BIT                   (9U)  /* P109 */
#define ROW_A_BIT                   (11U) /* P111 */
#define ROW_B_BIT                   (12U) /* P112 */

/* KINT channel mask of the columns */
#define COL_A_CH_MASK               (CH_MASK_0)
#define COL_B_CH_MASK               (CH_MASK_1)

#elif defined (BOARD_RA6T2_MCK)
#define KEYPAD_PORT                 ((bsp_io_port_t) BSP_IO_PORT_10)

/* Keypad pin details */
#define ROW_A                       ((bsp_io_port_pin_t) BSP_IO_PORT_10_PIN_10)
#define ROW_B                       ((bsp_io_port_pin_t) BSP_IO_PORT_10_PIN_11)
#define COL_A                       ((bsp_io_port_pin_t) BSP_IO_PORT_10_PIN_08)
#define COL_B                       ((bsp_io_port_pin_t) BSP_IO_PORT_10_PIN_09)

/* Row and column bit position */
#define COL_A_BIT                   (8U)  /* PA08 */
#define COL_B_BIT                   (9U)  /* PA09 */
#define ROW_A_BIT                   (10U) /* PA10 */
#define ROW_B_BIT                   (11U) /* PA11 */

/* KINT channel mask of the columns */
#define COL_A_CH_MASK               (CH_MASK_0)
#define COL_B_CH_MASK               (CH_MASK_1)

#elif defined (BOARD_RA2E3_FPB) || defined (BOARD_RA2T1_FPB)
#define KEYPAD_PORT                 ((bsp_io_port_t) BSP_IO_PORT_01)

/* Keypad pin details */
#define ROW_A                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_02)
#define ROW_B                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_03)
#define COL_A                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_00)
#define COL_B                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_01)

/* Row and column bit position */
#define COL_A_BIT                   (0U)  /* P100 */
#define COL_B_BIT                   (1U)  /* P101 */
#define ROW_A_BIT                   (2U)  /* P102 */
#define ROW_B_BIT                   (3U)  /* P103 */

/* KINT channel mask of the columns */
#define COL_A_CH_MASK               (CH_MASK_0)
#define COL_B_CH_MASK               (CH_MASK_1)

#elif defined (BOARD_RA2L2_EK)
#define KEYPAD_PORT                 ((bsp_io_port_t) BSP_IO_PORT_01)

/* Keypad pin details */
#define ROW_A                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_01)
#define ROW_B                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_02)
#define COL_A                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_03)
#define COL_B                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_06)

/* Row and column bit position */
#define COL_A_BIT                   (3U)  /* P103 */
#define COL_B_BIT                   (6U)  /* P106 */
#define ROW_A_BIT                   (1U)  /* P101 */
#define ROW_B_BIT                   (2U)  /* P102 */

/* KINT channel mask of the columns */
#define COL_A_CH_MASK               (CH_MASK_3)
#define COL_B_CH_MASK               (CH_MASK_6)

#else
#define KEYPAD_PORT                 ((bsp_io_port_t) BSP_IO_PORT_01)

/* Keypad pin details */
#define ROW_A                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_01)
#define ROW_B                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_02)
#define COL_A                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_06)
#define COL_B                       ((bsp_io_port_pin_t) BSP_IO_PORT_01_PIN_07)

/* Row and column bit position */
#define COL_A_BIT                   (6U)  /* P106 */
#define COL_B_BIT                   (7U)  /* P107 */
#define ROW_A_BIT                   (1U)  /* P101 */
#define ROW_B_BIT                   (2U)  /* P102 */

/* KINT channel mask of the columns */
#define COL_A_CH_MASK               (CH_MASK_6)
#define COL_B_CH_MASK               (CH_MASK_7)

#endif /* Specific board */

/* Read value of the bit from the variable */
#define READ_BIT(number, position)  ((uint8_t)((ioport_size_t)((number) >> (uint8_t)(position)) & 1U))

#define PORT_RAW_DATA               (0xFFFF)

/* Extern variable - Defined in kint_ep.c */
extern volatile uint32_t g_kint_signal;

/* Function declarations */
fsp_err_t kint_init(void);
uint32_t kint_signal_get(void);
fsp_err_t kint_pin_write(bsp_io_port_pin_t pin, bsp_io_level_t level);
fsp_err_t kint_port_read(bsp_io_port_t port, ioport_size_t * p_port_data);
void kint_deinit(void);

#endif /* KINT_EP_H_ */
