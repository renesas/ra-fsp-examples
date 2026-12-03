/***********************************************************************************************************************
 * File Name    : filex_sdmmc_ep.h
 * Description  : Contains macros, data structures, and functions used in filex_sdmmc_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef FILEX_SDMMC_EP_H_
#define FILEX_SDMMC_EP_H_

#include <stdlib.h>
#include "hal_data.h"
#include "filex_thread.h"
#include "terminal.h"

/* Macros for FileX */
#define G_FX_MEDIA0_HEADS               (1U)
#define G_FX_MEDIA0_SECTORS_PER_TRACK   (1U)

/* Macros for directory and file names */
#define DIR_NAME_ONE                    "test_dir"
#define FILE_NAME_ONE                   "/file_one.txt"
#define FILE_NAME_TWO                   "/file_two.txt"
#define FILE_NAME_THREE                 "/file_three.txt"

/* Macros for file operations */
#define TRUNCATE_VALUE                  (0U)
#define WRITE_ITEM_SIZE                 (10240U)
#define DIR_SPACE_REQUIRED              (512U)
#define OPERATION_TIME_OUT              (2000U)
#define CARD_INSERT_TIME_OUT            (2000U)

/* Macros for the user options */
#define FORMAT_CARD                     (1U)
#define FILE_CREATION                   (2U)
#define DISPLAY_CONTENT                 (3U)

/* Macros for system date and time */
#define MONTH_STR_LEN                   (3U)
#define MONTH_INDEX                     (0U)
#define DATE_INDEX                      (4U)
#define YEAR_INDEX                      (7U)
#define HOUR_INDEX                      (0U)
#define MIN_INDEX                       (3U)
#define SEC_INDEX                       (6U)

/* Enumerate for month values */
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

/* Structure to store file or directory entry details */
typedef struct st_entry_info
{
    CHAR name[FX_MAX_LONG_NAME_LEN];
    UINT attr;
    ULONG size;
    date_time_t time;
} entry_info_t;

/* External variable */
extern bool g_media_open_flag;

/* Function declarations */
UINT file_system_init(void);
void filex_deinit(void);
bool card_removal_check(void);
bool card_insertion_check(void);
UINT media_open(void);
UINT media_format(void);
UINT media_space_get(ULONG * p_space);
UINT dir_create(CHAR * p_dir_name);
UINT file_create(CHAR * p_file_name);
UINT file_write(CHAR * p_file_name);
UINT file_read(CHAR * p_file_name);
UINT entry_first_get(entry_info_t * p_entry);
UINT entry_next_get(entry_info_t * p_entry);

#endif /* FILEX_SDMMC_EP_H_ */
