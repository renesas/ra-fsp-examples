 /**********************************************************************************************************************
 * File Name    : usbx_hmsc_ep.h
 * Description  : Contains macros, data structures, and functions used in usbx_hmsc_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef USBX_HMSC_EP_H_
#define USBX_HMSC_EP_H_

#include <stdbool.h>
#include "usbx_hmsc_thread.h"
#include "terminal.h"

/* Macro for the reset value */
#define RESET_VALUE                 (0x00)

/* Macro for the null char */
#define NULL_CHAR                   ('\0')

/* Macro for USBX memory configuration */
#if defined BOARD_RA4L1_EK
#define MEMPOOL_SIZE                (32768U)
#else
#define MEMPOOL_SIZE                (63488U)
#endif /* BOARD_RA4L1_EK */

/* Macros for USB device events */
#define EVENT_USB_PLUG_IN           (1UL << 0)
#define EVENT_USB_PLUG_OUT          (1UL << 1)
#define UX_FSP_DEVICE_INSERTION     (0x01U)
#define UX_FSP_DEVICE_REMOVAL       (0x02U)

/* Macros for file operations */
#define DATA_LEN                    (32U)
#define TRUNCATION_VALUE            (0U)
#define FILE_DATA_SIZE              (32U)
#define FILE_NAME_SIZE              (16U)
#define DIR_SPACE_REQUIRED          (512U)

/* Macros for directory and volume information */
#define FILE_INFO_STR_SIZE          (20U)
#define VOLUME_NAME_SIZE            (32U)

/* Macro for date and time */
#define MAX_BYTES                   (32U)

/* Macros for ASCII characters */
#define ASCII_LOWER_A               (0x61)
#define ASCII_LOWER_N               (0x6E)
#define ASCII_LOWER_R               (0x72)
#define ASCII_LOWER_P               (0x70)

/* Macros for month identification */
#define JAN_JUN_JUL                 (0x4A)
#define FEB                         (0x46)
#define MAR_MAY                     (0x4D)
#define APR_AUG                     (0x41)
#define SEP                         (0x53)
#define OCT                         (0x4F)
#define NOV                         (0x4E)
#define DEC                         (0x44)

/* Macros for user menu selections */
#define CREATE                      (1U)
#define WRITE                       (2U)
#define READ                        (3U)
#define DISPLAY                     (4U)
#define EJECT                       (5U)

/* Macros to print info and error messages and to trap the error */
#define PRINT_INFO_STR(str)         (term_print_data(TERM_OP_MSG_INFO_STR, sizeof(str), (str)))
#define PRINT_ERR_STR(str)          (term_print_data(TERM_OP_MSG_ERR_STR, (strlen(str) + 1U), (void *)(str)))
#define ERROR_TRAP(err)             ({\
                                        UINT err_code_ = (UINT)(err);\
                                        term_print_data(TERM_OP_MSG_ERR_TRAP, sizeof(err_code_), &err_code_);\
                                    })

/* Structure to store time */
typedef struct st_time_format_params
{
    UINT month;
    UINT date;
    UINT year;
    UINT hour;
    UINT min;
    UINT sec;
} time_format_t;

/* Structure to store file details */
typedef struct st_file_info
{
    CHAR directory_name[FILE_INFO_STR_SIZE];
    CHAR attributes[FILE_INFO_STR_SIZE];
    ULONG size;
    time_format_t time_stamp;
} file_info_t;

/* Enumeration for month values */
typedef enum e_month_numbers
{
    JANUARY = 1,
    FEBRUARY = 2,
    MARCH = 3,
    APRIL = 4,
    MAY = 5,
    JUNE = 6,
    JULY = 7,
    AUGUST = 8,
    SEPTEMBER = 9,
    OCTOBER = 10,
    NOVEMBER = 11,
    DECEMBER = 12
} month_numbers_t;

/* Function declarations */
fsp_err_t usb_init(void);
fsp_err_t usb_uninit(void);

#endif /* USBX_HMSC_EP_H_ */
