/***********************************************************************************************************************
 * File Name    : filex_qspi_ep.h
 * Description  : Contains macros, data structures, and functions used in filex_qspi_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef FILEX_QSPI_EP_H_
#define FILEX_QSPI_EP_H_

#include "filex_thread.h"
#include "board_qspi.h"
#include "terminal.h"

/* Macro for the reset value */
#define RESET_VALUE                 (0x00)

/* Macro for the null char */
#define NULL_CHAR                   ('\0')

/* Macros for sector information of the media */
#define MEDIA_SECTOR_HEADS_VALUE    (1U)
#define MEDIA_SECTORS_PER_HEAD      (1U)

/* Macros for file names */
#define FILE_NAME_ONE               "file_1.txt"
#define FILE_NAME_TWO               "file_2.txt"

/* Macro for the buffer size of read/write data */
#define WRITE_ITEM_SIZE             (10240U)

/* Macros for system date and time */
#define MONTH_STR_LEN               (3U)
#define MONTH_INDEX                 (0U)
#define DATE_INDEX                  (4U)
#define YEAR_INDEX                  (7U)
#define HOUR_INDEX                  (0U)
#define MIN_INDEX                   (3U)
#define SEC_INDEX                   (6U)

/* Enumeration for the menu options */
typedef enum menu_option
{
    ERASE_QSPI_FLASH          = 1,
    FORMAT_MEDIA              = 2,
    FILE_1_WRITE              = 3,
    FILE_2_WRITE_READ_COMPARE = 4
} menu_option_t;

/* Enumeration for month values */
typedef enum e_month
{
    JANUARY   = 1,
    FEBRUARY  = 2,
    MARCH     = 3,
    APRIL     = 4,
    MAY       = 5,
    JUNE      = 6,
    JULY      = 7,
    AUGUST    = 8,
    SEPTEMBER = 9,
    OCTOBER   = 10,
    NOVEMBER  = 11,
    DECEMBER  = 12
} month_t;

/* Structure to store date and time */
typedef struct st_date_time
{
    UINT month;
    UINT date;
    UINT year;
    UINT hour;
    UINT min;
    UINT sec;
} date_time_t;

/* Function declarations */
UINT levelx_init(void);
UINT system_date_time_set(void);
UINT erase_qspi_flash(void);
UINT media_open(void);
UINT media_close(void);
UINT media_format(void);
UINT file_create(CHAR * p_file_name);
UINT file_write(CHAR * p_file_name);
UINT file_read(CHAR * p_file_name);
UINT file_delete(CHAR * p_file_name);
void filex_deinit(void);

#endif /* FILEX_QSPI_EP_H_ */
