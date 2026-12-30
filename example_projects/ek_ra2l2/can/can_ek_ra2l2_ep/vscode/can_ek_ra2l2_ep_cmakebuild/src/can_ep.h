/***********************************************************************************************************************
 * File Name    : can_ep.h
 * Description  : Contains macros, variables, and functions used in can_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef CAN_EP_H_
#define CAN_EP_H_

#include <stdbool.h>
#include "hal_data.h"

/* Macro for the reset value */
#define RESET_VALUE                     (0x00)

/* Macro for the number of loops to wait for a CAN transmission to complete */
#define WAIT_TIME                       (5000U)

/* Macro for the boards that use the CGC module to start the main oscillator */
#if defined (BOARD_RA2A1_EK) || defined (BOARD_RA2L1_EK) || defined (BOARD_RA2L2_EK)
#define CAN_USE_CGC
#endif /* Specific boards */

/* Macros for the CAN frame */
#define CAN_DESTINATION_MAILBOX_3       (3U)
#define CAN_MAILBOX_NUMBER_0            (0U)
#define CAN_FRAME_TRANSMIT_DATA_BYTES   (8U)

/* External variables - Defined in can_ep.c */
extern volatile bool g_b_can_tx;
extern volatile bool g_b_can_rx;
extern can_frame_t g_can_rx_frame;

/* Function declarations */
fsp_err_t can_init(void);
fsp_err_t can_write(can_frame_t * const p_frame);
void can_deinit(void);
#if defined (CAN_USE_CGC)
fsp_err_t cgc_init(void);
void cgc_deinit(void);
#endif /* CAN_USE_CGC */

#endif /* CAN_EP_H_ */
