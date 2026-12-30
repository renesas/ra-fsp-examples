/***********************************************************************************************************************
 * File Name    : can_fifo_ep.h
 * Description  : Contains macros, variables, and functions used in can_fifo_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef CAN_FIFO_EP_H_
#define CAN_FIFO_EP_H_

#include <stdbool.h>
#include "hal_data.h"

/* Macro for the reset value */
#define RESET_VALUE                     (0x00)

/* Macro for the boards that use the CGC module to start the main oscillator */
#if defined (BOARD_RA2A1_EK) || defined (BOARD_RA2L1_EK) || defined (BOARD_RA2L2_EK)
#define CAN_USE_CGC
#endif /* Specific boards */

/* Macro for the CAN data length */
#define CAN_FRAME_TRANSMIT_DATA_BYTES   (8U)

/* Macros for the CAN IDs */
#define STANDARD_ID_EXAMPLE             (0)
#define EXTENDED_ID_EXAMPLE             (0x12345678)

/* Macros for the number of CAN messages */
#define ONE_MSG                         (1)
#define FOUR_MSG                        (4)
#define REQUIRED_MSG_COUNT              (4)

/* Macro for the CAN transmission timeout per message, in microseconds */
#define CAN_BUSY_DELAY                  (5000U)

/* External variables - Defined in can_fifo_ep.c */
extern volatile bool g_b_can_rx;
extern volatile bool g_b_can_err;
extern can_frame_t g_can_rx_frame;

/* Function declarations */
fsp_err_t can_init(void);
fsp_err_t can_write(uint8_t msg_num, can_frame_type_t frame_type, const uint8_t * p_data);
void can_deinit(void);
#if defined (CAN_USE_CGC)
fsp_err_t cgc_init(void);
void cgc_deinit(void);
#endif /* CAN_USE_CGC */

#endif /* CAN_FIFO_EP_H_ */
