/***********************************************************************************************************************
 * File Name    : filex_sdmmc_ep.c
 * Description  : Contains data structures and functions used in filex_sdmmc_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "filex_sdmmc_ep.h"

/* Global variable */
bool g_media_open_flag = false;

/* Private variables */
static FX_MEDIA s_fx_media0;
static uint8_t s_fx_media0_media_memory[G_FX_MEDIA0_MEDIA_MEMORY_SIZE];
static uint16_t s_write_data[WRITE_ITEM_SIZE] = {RESET_VALUE};
static uint16_t s_read_data[WRITE_ITEM_SIZE] = {RESET_VALUE};
static FX_FILE s_file;
static date_time_t s_time = {.month = RESET_VALUE, .date = RESET_VALUE, .year = RESET_VALUE,
                        .hour = RESET_VALUE, .min = RESET_VALUE, .sec = RESET_VALUE};

/* Private functions */
static void update_buffer(void);
static UINT get_month(const CHAR * p_month);

/*******************************************************************************************************************//**
 * @brief     This function initializes the FileX file system.
 * @param[in] None.
 * @retval    FX_SUCCESS                Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
UINT file_system_init(void)
{
    UINT status = FX_SUCCESS;
    ULONG actual_event = RESET_VALUE;

    /* Extract current date from compiler macros */
    s_time.month = get_month(&__DATE__[MONTH_INDEX]);
    s_time.date  = (UINT)atoi(&__DATE__[DATE_INDEX]);
    s_time.year  = (UINT)atoi(&__DATE__[YEAR_INDEX]);
    s_time.hour  = (UINT)atoi(&__TIME__[HOUR_INDEX]);
    s_time.min   = (UINT)atoi(&__TIME__[MIN_INDEX]);
    s_time.sec   = (UINT)atoi(&__TIME__[SEC_INDEX]);

    /* Open and configure FileX block media interface */
    status = (UINT)RM_FILEX_BLOCK_MEDIA_Open(&g_rm_filex_block_media_0_ctrl, &g_rm_filex_block_media_0_cfg);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Initialize the FileX system */
    fx_system_initialize();

    /* Check if the card inserted event is received */
    status = tx_event_flags_get(&g_media_event_flag, RM_BLOCK_MEDIA_EVENT_MEDIA_INSERTED,
                                TX_AND_CLEAR, &actual_event, CARD_INSERT_TIME_OUT);
    if ((TX_SUCCESS != status) || (RM_BLOCK_MEDIA_EVENT_MEDIA_INSERTED != actual_event))
    {
        return (UINT)FSP_ERR_TIMEOUT;
    }

    /* Set system date and time */
    status = fx_system_date_set(s_time.year, s_time.month, s_time.date);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    return fx_system_time_set(s_time.hour, s_time.min, s_time.sec);
}

/*******************************************************************************************************************//**
 * @brief     This function opens the media using the Azure FileX API.
 * @param[in] None.
 * @retval    FX_SUCCESS                Opened successfully.
 * @retval    Any other error codes     Failed to open.
 **********************************************************************************************************************/
UINT media_open(void)
{
    UINT status = FX_SUCCESS;

    status = fx_media_open(&s_fx_media0, "s_fx_media0", RM_FILEX_BLOCK_MEDIA_BlockDriver,
                        (void *)&g_rm_filex_block_media_0_instance, s_fx_media0_media_memory,
                        G_FX_MEDIA0_MEDIA_MEMORY_SIZE);
    if (FX_SUCCESS == status)
    {
        g_media_open_flag = true;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function de-initializes the opened FileX Block Media module.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void filex_deinit(void)
{
    if (g_rm_filex_block_media_0_ctrl.open)
    {
        RM_FILEX_BLOCK_MEDIA_Close(&g_rm_filex_block_media_0_ctrl);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function checks whether the card has been removed.
 * @param[in] None.
 * @retval    true                      The card has not been removed.
 * @retval    false                     The card has been removed.
 **********************************************************************************************************************/
bool card_removal_check(void)
{
    UINT status = TX_SUCCESS;
    ULONG actual_event = RESET_VALUE;

    status = tx_event_flags_get(&g_media_event_flag, RM_BLOCK_MEDIA_EVENT_MEDIA_REMOVED,
                                TX_AND_CLEAR, &actual_event, TX_NO_WAIT);
    if ((TX_SUCCESS == status) && (RM_BLOCK_MEDIA_EVENT_MEDIA_REMOVED == actual_event))
    {
        return true;
    }

    return false;
}

/*******************************************************************************************************************//**
 * @brief     This function suspends until the card inserted event is received.
 * @param[in] None.
 * @retval    true                      The card was inserted.
 * @retval    false                     Failed to get the card inserted event.
 **********************************************************************************************************************/
bool card_insertion_check(void)
{
    UINT status = TX_SUCCESS;
    ULONG actual_event = RESET_VALUE;

    status = tx_event_flags_get(&g_media_event_flag, RM_BLOCK_MEDIA_EVENT_MEDIA_INSERTED,
                              TX_AND_CLEAR, &actual_event, TX_WAIT_FOREVER);
    if ((TX_SUCCESS == status) && (RM_BLOCK_MEDIA_EVENT_MEDIA_INSERTED == actual_event))
    {
        return true;
    }

    return false;
}

/*******************************************************************************************************************//**
 * @brief     This function formats the media using the Azure FileX API.
 * @param[in] None.
 * @retval    FX_SUCCESS                Formatted successfully.
 * @retval    Any other error codes     Failed to format.
 **********************************************************************************************************************/
UINT media_format(void)
{

    return fx_media_format(&s_fx_media0,                               /* Pointer to FileX media control block */
                             RM_FILEX_BLOCK_MEDIA_BlockDriver,           /* Driver entry */
                             (void *) &g_rm_filex_block_media_0_instance,/* Pointer to Block Media Driver */
                             s_fx_media0_media_memory,                   /* Media buffer pointer */
                             G_FX_MEDIA0_MEDIA_MEMORY_SIZE,              /* Media buffer size */
                             (char *) G_FX_MEDIA0_VOLUME_NAME,           /* Volume name */
                             G_FX_MEDIA0_NUMBER_OF_FATS,                 /* Number of FATs */
                             G_FX_MEDIA0_DIRECTORY_ENTRIES,              /* Directory entries */
                             G_FX_MEDIA0_HIDDEN_SECTORS,                 /* Hidden sectors */
                             G_FX_MEDIA0_TOTAL_SECTORS,                  /* Total sectors */
                             G_FX_MEDIA0_BYTES_PER_SECTOR,               /* Sector size */
                             G_FX_MEDIA0_SECTORS_PER_CLUSTER,            /* Sectors per cluster */
                             G_FX_MEDIA0_HEADS,                          /* Heads (disk media) */
                             G_FX_MEDIA0_SECTORS_PER_TRACK);             /* Sectors per track (disk media) */

}

/*******************************************************************************************************************//**
 * @brief      This function gets the free space of the media.
 * @param[out] p_space                  Pointer to store the available space in bytes.
 * @retval     FX_SUCCESS               Got successfully.
 * @retval     Any other error codes    Failed to get.
 **********************************************************************************************************************/
UINT media_space_get(ULONG * p_space)
{
    return fx_media_space_available(&s_fx_media0, p_space);
}

/*******************************************************************************************************************//**
 * @brief     This function creates a directory.
 * @param[in] p_dir_name                Pointer to the directory name.
 * @retval    FX_SUCCESS                Created successfully.
 * @retval    FX_ALREADY_CREATED        The directory already exists.
 * @retval    Any other error codes     Failed to create.
 **********************************************************************************************************************/
UINT dir_create(CHAR * p_dir_name)
{
    return fx_directory_create(&s_fx_media0, p_dir_name);
}

/*******************************************************************************************************************//**
 * @brief     This function creates a file.
 * @param[in] p_file_name               Pointer to the file name.
 * @retval    FX_SUCCESS                Created successfully.
 * @retval    FX_ALREADY_CREATED        The file already exists.
 * @retval    Any other error codes     Failed to create.
 **********************************************************************************************************************/
UINT file_create(CHAR * p_file_name)
{
    return fx_file_create(&s_fx_media0, p_file_name);
}

/*******************************************************************************************************************//**
 * @brief     This function writes pre-defined data to a file.
 * @param[in] p_file_name               Pointer to the file name.
 * @retval    FX_SUCCESS                Wrote successfully.
 * @retval    Any other error codes     Failed to write.
 **********************************************************************************************************************/
UINT file_write(CHAR * p_file_name)
{
    UINT status = FX_SUCCESS;
    /* Open the file for writing by using the Azure FileX API */
    status = fx_file_open(&s_fx_media0, &s_file, p_file_name, FX_OPEN_FOR_WRITE);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Clear file contents */
    status = fx_file_truncate(&s_file, TRUNCATE_VALUE);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Fill write buffer with data */
    update_buffer();

    /* Write the fixed data to the opened file */
    status = fx_file_write(&s_file, s_write_data, WRITE_ITEM_SIZE);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Set date and time */
    status = fx_file_date_time_set(&s_fx_media0, p_file_name, s_time.year, s_time.month, s_time.date,
                                   s_time.hour, s_time.min, s_time.sec);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Close the file using the Azure FileX API */
    status = fx_file_close(&s_file);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Flush data to physical media */
    return fx_media_flush(&s_fx_media0);
}

/*******************************************************************************************************************//**
 * @brief     This function reads a file and compares the read data with the written data.
 * @param[in] p_file_name               Pointer to the file name.
 * @retval    FX_SUCCESS                Read and verified successfully.
 * @retval    FX_INVALID_CHECKSUM       The read data does not match the written data.
 * @retval    Any other error codes     Failed to read.
 **********************************************************************************************************************/
UINT file_read(CHAR * p_file_name)
{
    UINT status = FX_SUCCESS;
    ULONG len = RESET_VALUE;
    FX_FILE file = {.fx_file_name = RESET_VALUE};

    /* Open the file for reading by using the Azure FileX API */
    status = fx_file_open(&s_fx_media0, &file, p_file_name, FX_OPEN_FOR_READ);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Read data from the file */
    status = fx_file_read(&file, s_read_data, WRITE_ITEM_SIZE, &len);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Close the file using the Azure FileX API */
    status = fx_file_close(&file);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Compare write and read data */
    if (RESET_VALUE != memcmp(s_write_data, s_read_data, WRITE_ITEM_SIZE))
    {
        return FX_INVALID_CHECKSUM;
    }

    return FX_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief      This function gets the first entry of the current directory.
 * @param[out] p_entry                  Pointer to store the entry details.
 * @retval     FX_SUCCESS               Got successfully.
 * @retval     FX_NO_MORE_ENTRIES       The current directory is empty.
 * @retval     Any other error codes    Failed to get.
 **********************************************************************************************************************/
UINT entry_first_get(entry_info_t * p_entry)
{
    return fx_directory_first_full_entry_find(&s_fx_media0, p_entry->name, &p_entry->attr, &p_entry->size,
                                              &p_entry->time.year, &p_entry->time.month, &p_entry->time.date,
                                              &p_entry->time.hour, &p_entry->time.min, &p_entry->time.sec);
}

/*******************************************************************************************************************//**
 * @brief      This function gets the next entry of the current directory.
 * @param[out] p_entry                  Pointer to store the entry details.
 * @retval     FX_SUCCESS               Got successfully.
 * @retval     FX_NO_MORE_ENTRIES       There is no more entry.
 * @retval     Any other error codes    Failed to get.
 **********************************************************************************************************************/
UINT entry_next_get(entry_info_t * p_entry)
{
    return fx_directory_next_full_entry_find(&s_fx_media0, p_entry->name, &p_entry->attr, &p_entry->size,
                                             &p_entry->time.year, &p_entry->time.month, &p_entry->time.date,
                                             &p_entry->time.hour, &p_entry->time.min, &p_entry->time.sec);
}

/*******************************************************************************************************************//**
 * @brief     This function updates the write buffer with data and clears the read buffer.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void update_buffer(void)
{
    for (uint16_t count = RESET_VALUE; count < (WRITE_ITEM_SIZE / sizeof(uint16_t)); count++)
    {
        s_write_data[count] = count;
        s_read_data[count] = RESET_VALUE;
    }
}

/*******************************************************************************************************************//**
 * @brief     This function converts a string month to an integer month.
 * @param[in] p_month                   Pointer to a string month.
 * @retval    value                     Integer value representing the month.
 **********************************************************************************************************************/
static UINT get_month(const CHAR * p_month)
{
    static const CHAR * p_string[] = {"Nul", "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct",
                                      "Nov", "Dec"};

    /* Check and convert month string to integer */
    for (UINT value = (UINT)JANUARY; value <= (UINT)DECEMBER; value++)
    {
        if (RESET_VALUE == strncmp(p_string[value], p_month, MONTH_STR_LEN))
        {
            return (UINT)value;
        }
    }

    /* Set the default month to JANUARY if month is not detected */
    return (UINT)JANUARY;
}

/*******************************************************************************************************************//**
 * @brief     This function is a callback for FileX Block Media module.
 * @param[in] p_args                    Pointer to the callback argument.
 * @retval    None.
 **********************************************************************************************************************/
void g_rm_filex_block_media_0_callback(rm_filex_block_media_callback_args_t *p_args)
{
    switch (p_args->event)
    {
        case RM_BLOCK_MEDIA_EVENT_MEDIA_INSERTED:
        {
            tx_event_flags_set(&g_media_event_flag, RM_BLOCK_MEDIA_EVENT_MEDIA_INSERTED, TX_OR);
            break;
        }

        case RM_BLOCK_MEDIA_EVENT_MEDIA_REMOVED:
        {
            tx_event_flags_set(&g_media_event_flag, RM_BLOCK_MEDIA_EVENT_MEDIA_REMOVED, TX_OR);
            break;
        }

        case RM_BLOCK_MEDIA_EVENT_WAIT_END:
        {
            /* FileX driver returns RM_BLOCK_MEDIA_EVENT_WAIT_END event when an operation is completed.
             * It can be read, write or erase operation. If there is an occurrence of error event,
             * the FileX callback will still return the same event and the respective API
             * will return the specific error code. */
            tx_event_flags_set(&g_media_event_flag, RM_BLOCK_MEDIA_EVENT_WAIT_END, TX_OR);
            break;
        }

        case RM_BLOCK_MEDIA_EVENT_POLL_STATUS:
        case RM_BLOCK_MEDIA_EVENT_MEDIA_SUSPEND:
        case RM_BLOCK_MEDIA_EVENT_MEDIA_RESUME:
        case RM_BLOCK_MEDIA_EVENT_WAIT:
        default:
        {
            /* Do nothing */
            break;
        }
    }
}
