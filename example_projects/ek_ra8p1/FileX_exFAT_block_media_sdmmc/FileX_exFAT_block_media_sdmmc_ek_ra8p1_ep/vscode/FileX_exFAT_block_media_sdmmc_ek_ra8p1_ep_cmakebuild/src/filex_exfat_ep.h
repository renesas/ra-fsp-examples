/***********************************************************************************************************************
 * File Name    : filex_exfat_ep.h
 * Description  : Contains data structures and functions used in filex_exfat_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef FILEX_EXFAT_EP_H_
#define FILEX_EXFAT_EP_H_

#include "terminal.h"
#include "filex_thread.h"

/* Macro for card type */
#if defined (BOARD_RA8T2_MCK)
#define CARD_TYPE                   "MicroSD card"
#else
#define CARD_TYPE                   "SD card"
#endif /* Specific boards */

#define DIR_NAME_ONE                "dir_one"
#define FILE_NAME_ONE               "file_one.txt"

/* Macros for system date and time */
#define MONTH_STR_LEN          (3U)
#define MONTH_INDEX            (0U)
#define DATE_INDEX             (4U)
#define YEAR_INDEX             (7U)
#define HOUR_INDEX             (0U)
#define MIN_INDEX              (3U)
#define SEC_INDEX              (6U)

/* Macro for volume label length */
#define VOLUME_LABEL_LEN       (12U)

/* Macros for file write operation */
#define WRITE_BUFFER_SIZE      (102400U)
#define WRITE_TIMES            (42000U)
#define TRUNCATE_VALUE         (0UL)
#define OPERATION_TIME_OUT     (1000U)
#define WRITE_ONE_PERCENT      (WRITE_TIMES / 100U)
#define WRITE_LINE_SIZE        (128U)

#define WRITE_LINE_TEXT        "\r\nThe example project demonstrates the operation"\
                               " of the Azure FileX file system on block media"\
                               " via the SDHI driver on the RA MCU"

/* Macros for file read operation */
#define READ_BUFFER_SIZE       (1024U)
#define SEEK_VALUE             (0UL)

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
typedef struct st_time
{
    UINT month;
    UINT date;
    UINT year;
    UINT hour;
    UINT min;
    UINT sec;
} app_time_t;

/* Enumerate for media status */
typedef enum e_media_status
{
    MEDIA_INSERTED = 1U << 0,
    MEDIA_OPEN     = 1U << 1,
    MEDIA_OPENED   = 1U << 2,
} media_status_t;

typedef struct st_media_property
{
    ULONG64 phy_size;
    ULONG64 total_size;
    ULONG64 free_size;
} media_property_t;

/* Structure to store entry details */
typedef struct st_entry_info
{
    CHAR name[FX_MAX_LONG_NAME_LEN];
    UINT attr;
    ULONG size;
    app_time_t time;
} entry_info_t;

/* Structure to store volume details */
typedef struct st_volume_info
{
    CHAR label[VOLUME_LABEL_LEN];
    ULONG number;
} volume_info_t;

/* Structure to store directory property details */
typedef struct st_dir_property
{
    UINT file;
    UINT subdir;
    ULONG64 file_size;
} dir_property_t;

/* Enumerate for user requests */
typedef enum e_request_event
{
    REQUEST_START_CONSOLE     = 1U << 0,
    REQUEST_START_FILE_SYSTEM = 1U << 1,
    REQUEST_MEDIA_OPEN        = 1U << 2,
    REQUEST_MEDIA_PROPERTY    = 1U << 3,
    REQUEST_MEDIA_FORMAT      = 1U << 4,
    REQUEST_MEDIA_CLOSE       = 1U << 5,
    REQUEST_DIR_CREATE        = 1U << 6,
    REQUEST_DIR_PROPERTY      = 1U << 7,
    REQUEST_DIR_DELETE        = 1U << 8,
    REQUEST_FILE_CREATE       = 1U << 9,
    REQUEST_FILE_WRITE        = 1U << 10,
    REQUEST_FILE_READ         = 1U << 11,
    REQUEST_FILE_DELETE       = 1U << 12,
    REQUEST_COMPLETED         = 1U << 13
} request_event_t;

/* External variable */
extern volatile media_status_t g_fx_media_status;

/* Function declarations */
UINT file_system_init(void);
void file_deinit(void);
UINT media_open(void);
UINT media_get_property(media_property_t * media);
UINT media_format(void);
UINT media_close(void);
UINT media_flush(void);
UINT media_volume(volume_info_t * volume_name);
UINT dir_create(CHAR * dir_name);
UINT get_info(CHAR * dir_name, entry_info_t * entry);
UINT dir_first_entry(entry_info_t * entry);
UINT dir_next_entry(entry_info_t * entry);
UINT dir_delete(CHAR * directory_name);
UINT file_create(CHAR * file_name);
UINT file_open(CHAR * file_name, UINT open_type);
UINT file_write(app_time_t * time, CHAR * file_name, entry_info_t * entry);
UINT file_read(ULONG * actual_size, VOID *buffer_ptr, CHAR * file_name, entry_info_t * entry);
UINT file_delete(CHAR * file_name);

#endif /* FILEX_EXFAT_EP_H_ */
