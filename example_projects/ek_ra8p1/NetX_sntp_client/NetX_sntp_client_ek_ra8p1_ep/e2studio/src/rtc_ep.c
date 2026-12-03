/***********************************************************************************************************************
 * File Name    : rtc_ep.c
 * Description  : Contains data structures and functions used in rtc_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "rtc_ep.h"

/* Private functions */
static void assign_month_value(rtc_time_t * const p_time, const char * p_read_buffer);
static void network_timestamp_parse(rtc_time_t * const p_time, char * p_read_buffer);

/*******************************************************************************************************************//**
 * @brief     This function opens the RTC module.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Opened successfully.
 * @retval    Any other error codes     Failed to open.
 **********************************************************************************************************************/
fsp_err_t rtc_init(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Open the RTC module */
    err = R_RTC_Open(&g_rtc_ctrl, &g_rtc_cfg);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function sets the project build time to the RTC.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Set successfully.
 * @retval    Any other error codes     Failed to set.
 **********************************************************************************************************************/
fsp_err_t rtc_build_time_set(void)
{
    fsp_err_t err = FSP_SUCCESS;
    rtc_time_t build_time = {0};
    char read_time[TIME_BUFFER_SIZE] = {NULL_CHAR};

    /* Extract the build date and time from the compiler macros */
    snprintf(read_time, sizeof(read_time), "%s %s", __DATE__, __TIME__);

    /* The date and time extracted from the macros are converted to the time format
     * so that they can be used to set the RTC time */
    build_time.tm_mday = atoi(&read_time[4]);
    build_time.tm_year = atoi(&read_time[7]);
    build_time.tm_hour = atoi(&read_time[12]);
    build_time.tm_min  = atoi(&read_time[15]);
    build_time.tm_sec  = atoi(&read_time[18]);

    /* Convert the month name to the month value */
    assign_month_value(&build_time, &read_time[0]);

    /* Adjust the month and year to the RTC time format */
    rtc_month_year_time_format_update(&build_time);

    /* Set the project build time to the RTC */
    err = rtc_calendar_time_set(&build_time);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function sets the calendar time in the RTC module.
 * @param[in] p_time                    Pointer to the time structure containing the calendar time to set.
 * @retval    FSP_SUCCESS               Set successfully.
 * @retval    Any other error codes     Failed to set.
 **********************************************************************************************************************/
fsp_err_t rtc_calendar_time_set(rtc_time_t * const p_time)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Set the calendar time */
    err = R_RTC_CalendarTimeSet(&g_rtc_ctrl, p_time);

    return err;
}

/*******************************************************************************************************************//**
 * @brief      This function gets the current calendar time of the RTC module.
 * @param[out] p_time                   Pointer to the time structure storing the current calendar time.
 * @retval     FSP_SUCCESS              Got successfully.
 * @retval     Any other error codes    Failed to get.
 **********************************************************************************************************************/
fsp_err_t rtc_calendar_time_get(rtc_time_t * const p_time)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Get the current calendar time */
    err = R_RTC_CalendarTimeGet(&g_rtc_ctrl, p_time);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function closes the RTC module if it is opened.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void rtc_deinit(void)
{
    /* Close the opened RTC module */
    if (g_rtc_ctrl.open)
    {
        R_RTC_Close(&g_rtc_ctrl);
    }
}

/*******************************************************************************************************************//**
 * @brief         This function adjusts the month and year of a time to a user-readable format.
 * @param[in,out] p_time                Pointer to the time structure whose month and year are adjusted.
 * @retval        None.
 **********************************************************************************************************************/
void rtc_month_year_readability_update(rtc_time_t * const p_time)
{
    p_time->tm_mon  += MON_ADJUST_VALUE;
    p_time->tm_year += YEAR_ADJUST_VALUE;
}

/*******************************************************************************************************************//**
 * @brief         This function adjusts the month and year of a time to the RTC time format.
 * @param[in,out] p_time                Pointer to the time structure whose month and year are adjusted.
 * @retval        None.
 **********************************************************************************************************************/
void rtc_month_year_time_format_update(rtc_time_t * const p_time)
{
    p_time->tm_mon  -= MON_ADJUST_VALUE;
    p_time->tm_year -= YEAR_ADJUST_VALUE;
}

/*******************************************************************************************************************//**
 * @brief         This function converts a network date and time string to a user-readable time, adjusted to the
 *                configured time zone.
 * @param[in,out] p_time_data           Pointer to the network date and time string (the string is modified).
 * @param[out]    p_time                Pointer to the time structure storing the user-readable time.
 * @retval        None.
 **********************************************************************************************************************/
void network_time_convert(char * p_time_data, rtc_time_t * const p_time)
{
    rtc_time_t set_time = {0};
    time_t epoch_val = (time_t)0;

    /* The date and time queried by the SNTP client are converted to the time format
     * so that they can be compared with the current RTC time */
    network_timestamp_parse(&set_time, p_time_data);

    /* Convert the month name to the month value */
    assign_month_value(&set_time, p_time_data);

    /* Adjust the month and year to the standard time format */
    rtc_month_year_time_format_update(&set_time);

    /* Convert the SNTP client time to the epoch value and update it according to the time zone */
    epoch_val = mktime(&set_time);
    epoch_val += TIME_ZONE_OFFSET;

    /* Convert the epoch value to a user-readable format */
    *p_time = *localtime(&epoch_val);
    rtc_month_year_readability_update(p_time);
}

/*******************************************************************************************************************//**
 * @brief      This function assigns the month value based on the month name of a date and time string.
 * @param[out] p_time                    Pointer to the time structure storing the month value.
 * @param[in]  p_read_buffer             Pointer to the date and time string starting with the month name.
 * @retval     None.
 **********************************************************************************************************************/
static void assign_month_value(rtc_time_t * const p_time, const char * p_read_buffer)
{
    /* The month name is identified from its first characters */
    switch (p_read_buffer[0])
    {
        case JAN_JUN_JUL:
        {
            if (ASCII_LOWER_A == p_read_buffer[1])
            {
                p_time->tm_mon = JANUARY;
            }
            else if (ASCII_LOWER_N == p_read_buffer[2])
            {
                p_time->tm_mon = JUNE;
            }
            else
            {
                p_time->tm_mon = JULY;
            }
            break;
        }

        case FEB:
        {
            p_time->tm_mon = FEBRUARY;
            break;
        }

        case MAR_MAY:
        {
            if (ASCII_LOWER_R == p_read_buffer[2])
            {
                p_time->tm_mon = MARCH;
            }
            else
            {
                p_time->tm_mon = MAY;
            }
            break;
        }

        case APR_AUG:
        {
            if (ASCII_LOWER_P == p_read_buffer[1])
            {
                p_time->tm_mon = APRIL;
            }
            else
            {
                p_time->tm_mon = AUGUST;
            }
            break;
        }

        case SEP:
        {
            p_time->tm_mon = SEPTEMBER;
            break;
        }

        case OCT:
        {
            p_time->tm_mon = OCTOBER;
            break;
        }

        case NOV:
        {
            p_time->tm_mon = NOVEMBER;
            break;
        }

        case DEC:
        {
            p_time->tm_mon = DECEMBER;
            break;
        }

        default:
        {
            /* Do nothing */
            break;
        }
    }
}

/*******************************************************************************************************************//**
 * @brief         This function converts the fields of a network date and time string to the time structure.
 * @param[out]    p_time                Pointer to the time structure storing the day, year, hour, minute and second.
 * @param[in,out] p_read_buffer         Pointer to the network date and time string (the string is modified).
 * @retval        None.
 **********************************************************************************************************************/
static void network_timestamp_parse(rtc_time_t * const p_time, char * p_read_buffer)
{
    char * p_token = NULL;
    char * p_save = NULL;
    int time_data[TIME_FIELD_COUNT] = {RESET_VALUE};
    uint8_t cnt = RESET_VALUE;

    /* Extract all fields separated by the delimiters */
    p_token = strtok_r(p_read_buffer, " ,:.", &p_save);
    while ((NULL != p_token) && (TIME_FIELD_COUNT > cnt))
    {
        time_data[cnt++] = atoi(p_token);
        p_token = strtok_r(NULL, " ,:.", &p_save);
    }

    /* Update the extracted fields to the time structure */
    p_time->tm_mday = time_data[1];
    p_time->tm_year = time_data[2];
    p_time->tm_hour = time_data[3];
    p_time->tm_min  = time_data[4];
    p_time->tm_sec  = time_data[5];
}
