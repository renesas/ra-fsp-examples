/***********************************************************************************************************************
 * File Name    : usbx_hprn_ep.h
 * Description  : Contains macros and functions used in usbx_hprn_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2022 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef USBX_HPRN_EP_H_
#define USBX_HPRN_EP_H_

#include <stdbool.h>
#include "terminal.h"
#include "usbx_hprn_thread.h"

/* Macro for the reset value */
#define RESET_VALUE                 (0x00)

/* Macro for the null char */
#define NULL_CHAR                   ('\0')

/* Macro for USBX memory configuration */
#if defined BOARD_RA4L1_EK
#define MEMPOOL_SIZE                (10240)
#else
#define MEMPOOL_SIZE                (18432)
#endif /* BOARD_RA4L1_EK */

/* Macros for USB device events */
#define HPRN_FLAG                   ((uint32_t)0x0001)
#define UX_FSP_DEVICE_INSERTION     (0x01U)
#define UX_FSP_DEVICE_REMOVAL       (0x02U)

/* Macros for printer data transfer */
#define DATA_MIN                    (2U)
#define DATA_MAX                    (32U)

/* Macros to print info and error messages and to trap the error */
#define PRINT_INFO_STR(str)         (term_print_data(TERM_OP_MSG_INFO_STR, sizeof(str), (str)))
#define PRINT_ERR_STR(str)          (term_print_data(TERM_OP_MSG_ERR_STR, (strlen(str) + 1U), (void *)(str)))
#define PRINT_DATA(data)            (term_print_data(TERM_OP_MSG_PRINT_DATA, sizeof(data), &(data)))
#define ERROR_TRAP(err)             ({\
                                        UINT err_code_ = (UINT)(err);\
                                        term_print_data(TERM_OP_MSG_ERR_TRAP, sizeof(err_code_), &err_code_);\
                                    })

/* Function declarations */
fsp_err_t usb_init(void);
fsp_err_t usb_uninit(void);

#endif /* USBX_HPRN_EP_H_ */
