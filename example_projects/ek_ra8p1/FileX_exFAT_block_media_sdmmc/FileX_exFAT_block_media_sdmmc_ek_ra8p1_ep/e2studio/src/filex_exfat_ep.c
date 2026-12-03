/***********************************************************************************************************************
 * File Name    : filex_exfat_ep.c
 * Description  : Contains data structures and functions used in filex_exfat_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "filex_exfat_ep.h"

volatile media_status_t g_fx_media_status = (media_status_t)RESET_VALUE;

/* Private variables */
static FX_MEDIA s_fx_media;
static uint8_t s_fx_media_media_memory[G_FX_MEDIA_MEDIA_MEMORY_SIZE];
static app_time_t s_date_time = {.month = RESET_VALUE, .date = RESET_VALUE, .year = RESET_VALUE,
                                 .hour = RESET_VALUE, .min = RESET_VALUE, .sec = RESET_VALUE};
static rm_block_media_info_t s_block_media_info = {.sector_size_bytes = RESET_VALUE, .num_sectors = RESET_VALUE,
                                                   .reentrant = false, .write_protected = false };
static FX_FILE s_file;
static CHAR s_write_data[WRITE_BUFFER_SIZE] = {RESET_VALUE};

/* Private functions */
static UINT get_month(const CHAR * p_month);
static void create_fixed_buffer(void);

/*******************************************************************************************************************//**
 * @brief     This function initializes the FileX file system.
 * @param[in] None.
 * @retval    FX_SUCCESS                Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
UINT file_system_init(void)
{
    UINT status = FX_SUCCESS;

    /* Extract current date from compiler macros */
    s_date_time.month = get_month(&__DATE__[MONTH_INDEX]);
    s_date_time.date  = (UINT)atoi(&__DATE__[DATE_INDEX]);
    s_date_time.year  = (UINT)atoi(&__DATE__[YEAR_INDEX]);
    s_date_time.hour  = (UINT)atoi(&__TIME__[HOUR_INDEX]);
    s_date_time.min   = (UINT)atoi(&__TIME__[MIN_INDEX]);
    s_date_time.sec   = (UINT)atoi(&__TIME__[SEC_INDEX]);

    /* Open and configure FileX Block Media interface */
    status = (UINT)RM_FILEX_BLOCK_MEDIA_Open(&g_rm_filex_block_media_ctrl, &g_rm_filex_block_media_cfg);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Initialize the FileX system */
    fx_system_initialize();

    /* Set system date and time */
    status = fx_system_date_set(s_date_time.year, s_date_time.month, s_date_time.date);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    return fx_system_time_set(s_date_time.hour, s_date_time.min, s_date_time.sec);

}

/*******************************************************************************************************************//**
 * @brief     This function de-initializes the opened FileX file system.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void file_deinit(void)
{
    if (g_rm_filex_block_media_ctrl.open)
    {
        RM_FILEX_BLOCK_MEDIA_Close(&g_rm_filex_block_media_ctrl);
    }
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

    /* Set the media open status */
    g_fx_media_status |= MEDIA_OPEN;

    status = fx_media_open(&s_fx_media, "s_fx_media", RM_FILEX_BLOCK_MEDIA_BlockDriver,
                        (void *)&g_rm_filex_block_media_instance, s_fx_media_media_memory,
                        G_FX_MEDIA_MEDIA_MEMORY_SIZE);

    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Set the media opened status */
    g_fx_media_status |= MEDIA_OPENED;

    return status;
}

/*******************************************************************************************************************//**
 * @brief      This function retrieves media properties.
 * @param[out] media                    Pointer to the media property information.
 * @retval     FX_SUCCESS               Retrieved successfully.
 * @retval     Any other error codes    Failed to retrieve.
 **********************************************************************************************************************/
UINT media_get_property(media_property_t * media)
{
    UINT status = FX_SUCCESS;

    /* Get the physical size of the SD card */
    status = (UINT)RM_BLOCK_MEDIA_SDMMC_InfoGet(&g_rm_block_media_ctrl, &s_block_media_info);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Get the free space size of the media */
    status = fx_media_extended_space_available(&s_fx_media, &media->free_size);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Calculate the total physical size of the SD card */
    media->phy_size = (ULONG64)s_block_media_info.num_sectors * (ULONG64)s_block_media_info.sector_size_bytes;

    /* Calculate the total size of the media */
    media->total_size = (ULONG64)s_fx_media.fx_media_total_clusters *
                       (ULONG64)s_fx_media.fx_media_sectors_per_cluster *
                       (ULONG64)s_fx_media.fx_media_bytes_per_sector;

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function formats media.
 * @param[in] None.
 * @retval    FX_SUCCESS                Formatted successfully.
 * @retval    Any other error codes     Failed to format.
 **********************************************************************************************************************/
UINT media_format(void)
{
    UINT status = FX_SUCCESS;

    /* Get the physical size of the SD card  */
    status = (UINT)RM_BLOCK_MEDIA_SDMMC_InfoGet(&g_rm_block_media_ctrl, &s_block_media_info);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Format the media in exFAT format */
    return fx_media_exFAT_format(&s_fx_media,                                 /* Pointer to FileX media control block */
                                   RM_FILEX_BLOCK_MEDIA_BlockDriver,          /* Driver entry */
                                   (void *) &g_rm_filex_block_media_instance, /* Pointer to Block Media Driver */
                                   s_fx_media_media_memory,                   /* Media buffer pointer */
                                   G_FX_MEDIA_MEDIA_MEMORY_SIZE,              /* Media buffer size */
                                   (char *) G_FX_MEDIA_VOLUME_NAME,           /* Volume Name */
                                   G_FX_MEDIA_NUMBER_OF_FATS,                 /* Number of FATs */
                                   G_FX_MEDIA_HIDDEN_SECTORS,                 /* Hidden sectors */
                                   s_block_media_info.num_sectors,            /* Total sectors */
                                   s_block_media_info.sector_size_bytes,      /* Sector size */
                                   G_FX_MEDIA_SECTORS_PER_CLUSTER,            /* Sectors per cluster */
                                   G_FX_MEDIA_VOLUME_SERIAL_NUMBER,           /* Volume serial number */
                                   G_FX_MEDIA_BOUNDARY_UNIT);                 /* Boundary unit */
}

/*******************************************************************************************************************//**
 * @brief     This function closes the FileX media.
 * @param[in] None.
 * @retval    FX_SUCCESS                Closed successfully.
 * @retval    Any other error codes     Failed to close.
 **********************************************************************************************************************/
UINT media_close(void)
{
    UINT status = FX_SUCCESS;

    /* Close media using the Azure FileX API */
    status = fx_media_close(&s_fx_media);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Clear the media open and the media opened flags */
    g_fx_media_status &= ~(MEDIA_OPEN |MEDIA_OPENED);

    return status;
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
 * @brief     This function creates a directory.
 * @param[in] dir_name                  Pointer to the directory name.
 * @retval    FX_SUCCESS                Created successfully.
 * @retval    Any other error codes     Failed to create.
 **********************************************************************************************************************/
UINT dir_create(CHAR * dir_name)
{
    return fx_directory_create(&s_fx_media, dir_name);
}

/*******************************************************************************************************************//**
 * @brief      This function retrieves information for a directory entry.
 * @param[in]  dir_name                 Pointer to the directory name.
 * @param[out] entry                    Pointer to the directory entry information.
 * @retval     FX_SUCCESS               Retrieved successfully.
 * @retval     Any other error codes    Failed to retrieve.
 **********************************************************************************************************************/
UINT get_info(CHAR * dir_name, entry_info_t * entry)
{
    UINT status = FX_SUCCESS;

    /* Flush data into the physical media */
    status = media_flush();
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Get directory name */
    memcpy(entry->name, dir_name, strlen(dir_name) + 1U);

    /* Get directory full information */
    return fx_directory_information_get(&s_fx_media, entry->name, &entry->attr, &entry->size, &entry->time.year,
                                          &entry->time.month, &entry->time.date, &entry->time.hour, &entry->time.min,
                                          &entry->time.sec);
}

/*******************************************************************************************************************//**
 * @brief      This function retrieves media volume information.
 * @param[out] volume_name              Pointer to volume information.
 * @retval     FX_SUCCESS               Retrieved successfully.
 * @retval     Any other error codes    Failed to retrieve.
 **********************************************************************************************************************/
UINT media_volume(volume_info_t * volume_name)
{
    volume_name->number = s_fx_media.fx_media_exfat_volume_serial_number;
    return fx_media_volume_get(&s_fx_media, volume_name->label, FX_DIRECTORY_SECTOR);
}

/*******************************************************************************************************************//**
 * @brief      This function retrieves the first directory entry.
 * @param[out] entry                    Pointer to the directory entry information.
 * @retval     FX_SUCCESS               Retrieved successfully.
 * @retval     Any other error codes    Failed to retrieve.
 **********************************************************************************************************************/
UINT dir_first_entry(entry_info_t * entry)
{
     return fx_directory_first_full_entry_find(&s_fx_media, entry->name, &entry->attr, &entry->size, &entry->time.year,
                                               &entry->time.month, &entry->time.date, &entry->time.hour, &entry->time.min,
                                               &entry->time.sec);
}

/*******************************************************************************************************************//**
 * @brief      This function retrieves the next directory entry.
 * @param[out] entry                    Pointer to the directory entry information.
 * @retval     FX_SUCCESS               Retrieved successfully.
 * @retval     Any other error codes    Failed to retrieve.
 **********************************************************************************************************************/
UINT dir_next_entry(entry_info_t * entry)
{
     return fx_directory_next_full_entry_find(&s_fx_media, entry->name, &entry->attr, &entry->size, &entry->time.year,
                                               &entry->time.month, &entry->time.date, &entry->time.hour, &entry->time.min,
                                               &entry->time.sec);
}

/*******************************************************************************************************************//**
 * @brief     This function deletes a directory.
 * @param[in] dir_name                 Pointer to the directory name.
 * @retval    FX_SUCCESS               Deleted successfully.
 * @retval    Any other error codes    Failed to delete.
 **********************************************************************************************************************/
UINT dir_delete(CHAR * dir_name)
{
    return fx_directory_delete(&s_fx_media, dir_name);
}

/*******************************************************************************************************************//**
 * @brief     This function flushes cached data to the physical media.
 * @param[in] None.
 * @retval    FX_SUCCESS               Flushed successfully.
 * @retval    Any other error codes    Failed to flush.
 **********************************************************************************************************************/
UINT media_flush(void)
{
    return fx_media_flush(&s_fx_media);
}

/*******************************************************************************************************************//**
 * @brief     This function creates a file.
 * @param[in] file_name                 Pointer to the file name.
 * @retval    FX_SUCCESS                Created successfully.
 * @retval    Any other error codes     Failed to create.
 **********************************************************************************************************************/
UINT file_create(CHAR * file_name)
{
    return fx_file_create(&s_fx_media, file_name);
}

/*******************************************************************************************************************//**
 * @brief     This function opens a file.
 * @param[in] file_name                 Pointer to the file name.
 * @param[in] open_type                 File open type.
 * @retval    FX_SUCCESS                Opened successfully.
 * @retval    Any other error codes     Failed to open.
 **********************************************************************************************************************/
UINT file_open(CHAR * file_name, UINT open_type)
{
    memset(&s_file, RESET_VALUE, sizeof(s_file));
    return fx_file_open(&s_fx_media, &s_file, file_name, open_type);
}

/*******************************************************************************************************************//**
 * @brief      This function writes fixed data to a file.
 * @param[out] time                     Pointer to the file date and time information.
 * @param[in]  file_name                Pointer to the file name.
 * @param[out] entry                    Pointer to the file entry information.
 * @retval     FX_SUCCESS               Written successfully.
 * @retval     Any other error codes    Failed to write.
 **********************************************************************************************************************/
UINT file_write(app_time_t * time, CHAR * file_name, entry_info_t * entry)
{
    UINT status = FX_SUCCESS;
    UINT err_tx = TX_SUCCESS;
    ULONG actual_event = RESET_VALUE;

    /* Clean the file contents */
    status = fx_file_extended_truncate(&s_file, TRUNCATE_VALUE);
    if (FX_SUCCESS != status)
    {
        fx_file_close(&s_file);
        return status;
    }

    /* Create fixed buffer */
    create_fixed_buffer();

    /* Write 4GB content to the opened file */
    for (ULONG i = 0; i < WRITE_TIMES; i++ )
    {
        /* Write fixed buffer to a file */
        status = fx_file_write(&s_file, (VOID *)s_write_data, WRITE_BUFFER_SIZE);
        if (FX_SUCCESS != status)
        {
            fx_file_close(&s_file);
            return status;
        }

        /* Wait until the complete event flag is received */
        err_tx = tx_event_flags_get(&g_media_event, RM_BLOCK_MEDIA_EVENT_WAIT_END, TX_OR_CLEAR,
                                    &actual_event, OPERATION_TIME_OUT);
        if (TX_SUCCESS != err_tx)
        {
            fx_file_close(&s_file);
            return err_tx;
        }
    }

    /* Get system time */
    status = fx_system_time_get(&time->hour, &time->min, &time->sec);
    if (FX_SUCCESS != status)
    {
        fx_file_close(&s_file);
        return status;
    }

    /* Get system date */
    status = fx_system_date_get(&time->year, &time->month, &time->date);
    if (FX_SUCCESS != status)
    {
        fx_file_close(&s_file);
        return status;
    }

    /* Set the date and time information for the opened file */
    status = fx_file_date_time_set(&s_fx_media, file_name, time->year, time->month, time->date,
                                   time->hour, time->min, time->sec);
    if (FX_SUCCESS != status)
    {
        fx_file_close(&s_file);
        return status;
    }

    fx_file_close(&s_file);

    return get_info(file_name, entry);

}

/*******************************************************************************************************************//**
 * @brief      This function reads and verifies data from a file.
 * @param[out] actual_size              Pointer to the actual number of bytes read.
 * @param[out] buffer_ptr               Pointer to the read buffer.
 * @param[in]  file_name                Pointer to the file name.
 * @param[out] entry                    Pointer to the file entry information.
 * @retval     FX_SUCCESS               Read successfully.
 * @retval     Any other error codes    Failed to read.
 **********************************************************************************************************************/
UINT file_read(ULONG * actual_size, VOID *buffer_ptr, CHAR * file_name, entry_info_t * entry)
{
    UINT status = FX_SUCCESS;
    UINT err_tx = TX_SUCCESS;
    ULONG actual_event = RESET_VALUE;

    status = fx_file_extended_seek(&s_file, SEEK_VALUE);
    if (FX_SUCCESS != status)
    {
        fx_file_close(&s_file);
        return status;
    }

    /* Read data from the file */
    status = fx_file_read(&s_file, buffer_ptr, READ_BUFFER_SIZE, actual_size);

    /* In case reading the file failed */
    if ((FX_END_OF_FILE != status) && (FX_SUCCESS != status))
    {
        fx_file_close(&s_file);
        return status;
    }

    /* Wait until the complete event flag is received */
    err_tx = tx_event_flags_get(&g_media_event, RM_BLOCK_MEDIA_EVENT_WAIT_END,
                                TX_OR_CLEAR, &actual_event, OPERATION_TIME_OUT);
    if (TX_SUCCESS != err_tx)
    {
        fx_file_close(&s_file);
        return err_tx;
    }

    fx_file_close(&s_file);

    /* Get file name */
    memcpy(entry->name, file_name, strlen(file_name) + 1U);

    /* Get file full information */
    return fx_directory_information_get(&s_fx_media, entry->name, &entry->attr, &entry->size, &entry->time.year,
                                          &entry->time.month, &entry->time.date, &entry->time.hour, &entry->time.min,
                                          &entry->time.sec);
}

/*******************************************************************************************************************//**
 * @brief     This function creates a fixed data buffer.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void create_fixed_buffer(void)
{
    CHAR * p_data = s_write_data;

    /* Clean write buffer */
    memset(p_data, NULL_CHAR, WRITE_BUFFER_SIZE);

    /* Create fixed buffer */
    for (uint16_t i = 0; i < (WRITE_BUFFER_SIZE / WRITE_LINE_SIZE); i++)
    {
        strncpy(p_data, WRITE_LINE_TEXT, WRITE_LINE_SIZE);
        p_data += WRITE_LINE_SIZE;
    }
}

/*******************************************************************************************************************//**
 * @brief     This function deletes a file.
 * @param[in] file_name                Pointer to the file name.
 * @retval    FX_SUCCESS               Deleted successfully.
 * @retval    Any other error codes    Failed to delete.
 **********************************************************************************************************************/
UINT file_delete(CHAR * file_name)
{
    return fx_file_delete(&s_fx_media, file_name);
}

/*******************************************************************************************************************//**
 * @brief     This function is a callback for FileX Block Media module.
 * @param[in] p_args                    Pointer to the callback argument.
 * @retval    None.
 **********************************************************************************************************************/
void g_rm_filex_block_media_callback(rm_filex_block_media_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case RM_BLOCK_MEDIA_EVENT_MEDIA_INSERTED:
        {
            g_fx_media_status |= MEDIA_INSERTED;
            break;
        }

        case RM_BLOCK_MEDIA_EVENT_MEDIA_REMOVED:
        {
            g_fx_media_status &= ~(MEDIA_INSERTED);
            break;
        }

        case RM_BLOCK_MEDIA_EVENT_WAIT_END:
        {
            /* FileX driver returns RM_BLOCK_MEDIA_EVENT_WAIT_END event when an operation is completed.
             * It can be read, write or erase operation. If there is an occurrence of error event,
             * the FileX callback will still return the same event and the respective API
             * will return the specific error code. */
            tx_event_flags_set(&g_media_event, RM_BLOCK_MEDIA_EVENT_WAIT_END, TX_OR);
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
