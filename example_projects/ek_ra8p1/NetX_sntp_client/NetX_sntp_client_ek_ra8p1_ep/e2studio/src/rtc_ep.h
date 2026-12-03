/***********************************************************************************************************************
 * File Name    : rtc_ep.h
 * Description  : Contains macros and functions used in rtc_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef RTC_EP_H_
#define RTC_EP_H_

#include "sntp_client_ep.h"

/* Macro for the size of the buffers storing a date and time string */
#define TIME_BUFFER_SIZE        (32U)

/* Macro for the maximum number of fields of a network date and time string */
#define TIME_FIELD_COUNT        (10U)

/* Macros to adjust the month and year values */
#define MON_ADJUST_VALUE        (1)
#define YEAR_ADJUST_VALUE       (1900)

/* The time zone offset value can be modified as needed.
 * To change the offset, refer to:
 * https://www.epochconverter.com/timezones
 * The offset values for all regions are listed on the above website.
 * The default offset below corresponds to IST (Indian Standard Time). */
#define TIME_ZONE_OFFSET        (19800)

/* Enumeration for ASCII codes used in month parsing */
typedef enum ascii_codes
{
    ASCII_LOWER_A = 0x61,
    ASCII_LOWER_N = 0x6E,
    ASCII_LOWER_R = 0x72,
    ASCII_LOWER_P = 0x70
} ascii_codes_t;

/* Enumeration for month conversion processing */
typedef enum month_convert_val
{
    JAN_JUN_JUL = 0x4A,
    FEB         = 0x46,
    MAR_MAY     = 0x4D,
    APR_AUG     = 0x41,
    SEP         = 0x53,
    OCT         = 0x4F,
    NOV         = 0x4E,
    DEC         = 0x44
} month_convert_val_t;

/* Function declarations */
fsp_err_t rtc_init(void);
fsp_err_t rtc_build_time_set(void);
fsp_err_t rtc_calendar_time_set(rtc_time_t * const p_time);
fsp_err_t rtc_calendar_time_get(rtc_time_t * const p_time);
void rtc_deinit(void);
void rtc_month_year_readability_update(rtc_time_t * const p_time);
void rtc_month_year_time_format_update(rtc_time_t * const p_time);
void network_time_convert(char * p_time_data, rtc_time_t * const p_time);

#endif /* RTC_EP_H_ */
