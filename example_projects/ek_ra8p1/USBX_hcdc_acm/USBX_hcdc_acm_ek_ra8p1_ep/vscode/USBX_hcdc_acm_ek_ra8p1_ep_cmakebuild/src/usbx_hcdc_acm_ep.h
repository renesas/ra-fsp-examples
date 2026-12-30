/***********************************************************************************************************************
 * File Name    : usbx_hcdc_acm_ep.h
 * Description  : Contains macros and functions used in usbx_hcdc_acm_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef USBX_HCDC_ACM_EP_H_
#define USBX_HCDC_ACM_EP_H_

#include <stdbool.h>
#include "usbx_hcdc_acm_thread.h"
#include "terminal.h"

/* Macro for the reset value */
#define RESET_VALUE                         (0x00)

/* Macro for the null char */
#define NULL_CHAR                           ('\0')

/* Macros for USBX memory configuration */
#define MEMPOOL_SIZE                        (18432U)
#define BYTES_PER_WORD                      (4U)

/* Macros for USB CDC ACM data transfer */
#define DATA_LEN                            (1030U)
#define MAX_PACKET_SIZE                     (2048U)
#define READ_LEN                            (64U)

/* Macros for USB CDC ACM events */
#define CDCACM_FLAG                         ((uint32_t)0x0001)
#define UX_FSP_DEVICE_INSERTION             (0x01U)
#define UX_FSP_DEVICE_REMOVAL               (0x02U)

/* Macro for thread delay */
#define WAIT_TIME                           (50U)

/* Macros for printing information and error messages */
#define PRINT_INFO_STR(str)                 (term_print_data(TERM_OP_MSG_INFO_STR, sizeof(str), (str)))
#define PRINT_ERR_STR(str)                  (term_print_data(TERM_OP_MSG_ERR_STR, sizeof(str), (str)))
#define ERROR_TRAP(err)                     (term_print_data(TERM_OP_MSG_ERR_TRAP, sizeof(UINT), &(err)))

/* Function declarations */
fsp_err_t usb_init(void);
fsp_err_t usb_uninit(void);

#endif /* USBX_HCDC_ACM_EP_H_ */
