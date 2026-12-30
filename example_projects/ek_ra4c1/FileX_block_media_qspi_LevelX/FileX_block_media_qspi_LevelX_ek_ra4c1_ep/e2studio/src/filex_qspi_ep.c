/***********************************************************************************************************************
 * File Name    : filex_qspi_ep.c
 * Description  : Contains data structures and functions used in filex_qspi_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdlib.h>
#include "filex_qspi_ep.h"

/* Private variables */
static FX_MEDIA s_fx_media0;
static uint8_t s_fx_media0_media_memory[G_FX_MEDIA0_MEDIA_MEMORY_SIZE];
static FX_FILE s_file;
static uint8_t s_write_data[WRITE_ITEM_SIZE] = {RESET_VALUE};
static uint8_t s_read_data[WRITE_ITEM_SIZE] = {RESET_VALUE};
static date_time_t s_time = {.month = RESET_VALUE, .date = RESET_VALUE, .year = RESET_VALUE,
                             .hour = RESET_VALUE, .min = RESET_VALUE, .sec = RESET_VALUE};

/* Private functions */
static void update_buffer(void);
static UINT get_month(const CHAR * p_month);

/*******************************************************************************************************************//**
 * @brief     This function initializes the FileX and LevelX systems.
 * @param[in] None.
 * @retval    LX_SUCCESS                Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
UINT levelx_init(void)
{
    /* Initialize the FileX system */
    fx_system_initialize();

    /* Initialize the LevelX system */
    return lx_nor_flash_initialize();
}

/*******************************************************************************************************************//**
 * @brief     This function sets the system date and time from the compiler macros.
 * @param[in] None.
 * @retval    FX_SUCCESS                Set successfully.
 * @retval    Any other error codes     Failed to set.
 **********************************************************************************************************************/
UINT system_date_time_set(void)
{
    UINT status = FX_SUCCESS;

    /* Extract current date and time from compiler macros */
    s_time.month = get_month(&__DATE__[MONTH_INDEX]);
    s_time.date  = (UINT)atoi(&__DATE__[DATE_INDEX]);
    s_time.year  = (UINT)atoi(&__DATE__[YEAR_INDEX]);
    s_time.hour  = (UINT)atoi(&__TIME__[HOUR_INDEX]);
    s_time.min   = (UINT)atoi(&__TIME__[MIN_INDEX]);
    s_time.sec   = (UINT)atoi(&__TIME__[SEC_INDEX]);

    /* Set system date */
    status = fx_system_date_set(s_time.year, s_time.month, s_time.date);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Set system time */
    return fx_system_time_set(s_time.hour, s_time.min, s_time.sec);
}

/*******************************************************************************************************************//**
 * @brief     This function erases the whole QSPI flash device using the lower level flash APIs, then formats the media.
 * @param[in] None.
 * @retval    FX_SUCCESS                Erased and formatted successfully.
 * @retval    Any other error codes     Failed to erase or format.
 **********************************************************************************************************************/
UINT erase_qspi_flash(void)
{
    fsp_err_t err = FSP_SUCCESS;
    spi_flash_status_t write_status;
    uint32_t status_poll_remaining = RESET_VALUE;

    /* SPI flash instance for accessing the lower level APIs */
    spi_flash_instance_t * p_spi_flash_instance = (spi_flash_instance_t *)g_rm_levelx_nor_spi0_cfg.p_lower_lvl;

    /* Open the QSPI flash for erasing */
    err = p_spi_flash_instance->p_api->open(p_spi_flash_instance->p_ctrl, p_spi_flash_instance->p_cfg);
    if (FSP_SUCCESS != err)
    {
        return (UINT)err;
    }

    /* Chip erase */
    err = p_spi_flash_instance->p_api->erase(p_spi_flash_instance->p_ctrl,
                                             (uint8_t *)g_rm_levelx_nor_spi0_cfg.base_address,
                                             SPI_FLASH_ERASE_SIZE_CHIP_ERASE);
    if (FSP_SUCCESS != err)
    {
        return (UINT)err;
    }

    /* Get the number of times to poll for the operation complete status before returning an error */
    status_poll_remaining = g_rm_levelx_nor_spi0_cfg.poll_status_count;

    /* Check the write status and the status poll remaining for the timeout error */
    do
    {
        err = p_spi_flash_instance->p_api->statusGet(p_spi_flash_instance->p_ctrl, &write_status);
        if (FSP_SUCCESS != err)
        {
            return (UINT)err;
        }
    } while ((true == write_status.write_in_progress) && (RESET_VALUE < status_poll_remaining--));

    /* Check if the timeout occurred */
    if (true == write_status.write_in_progress)
    {
        return (UINT)FSP_ERR_TIMEOUT;
    }

    /* Close the QSPI flash */
    err = p_spi_flash_instance->p_api->close(p_spi_flash_instance->p_ctrl);
    if (FSP_SUCCESS != err)
    {
        return (UINT)err;
    }

    /* Format the media */
    return media_format();
}

/*******************************************************************************************************************//**
 * @brief     This function opens the media using the Azure FileX API.
 * @param[in] None.
 * @retval    FX_SUCCESS                Opened successfully.
 * @retval    Any other error codes     Failed to open.
 **********************************************************************************************************************/
UINT media_open(void)
{
    return fx_media_open(&s_fx_media0, "s_fx_media0", RM_FILEX_LEVELX_NOR_DeviceDriver,
                         (void *)&g_rm_filex_levelx_nor_instance, s_fx_media0_media_memory,
                         G_FX_MEDIA0_MEDIA_MEMORY_SIZE);
}

/*******************************************************************************************************************//**
 * @brief     This function closes the media using the Azure FileX API.
 * @param[in] None.
 * @retval    FX_SUCCESS                Closed successfully.
 * @retval    Any other error codes     Failed to close.
 **********************************************************************************************************************/
UINT media_close(void)
{
    return fx_media_close(&s_fx_media0);
}

/*******************************************************************************************************************//**
 * @brief     This function formats the media using the Azure FileX API.
 * @param[in] None.
 * @retval    FX_SUCCESS                Formatted successfully.
 * @retval    Any other error codes     Failed to format.
 **********************************************************************************************************************/
UINT media_format(void)
{
    return fx_media_format(&s_fx_media0,                              /* Pointer to FileX media control block */
                           RM_FILEX_LEVELX_NOR_DeviceDriver,          /* Driver entry */
                           (void *)&g_rm_filex_levelx_nor_instance,   /* Pointer to LevelX NOR Driver */
                           s_fx_media0_media_memory,                  /* Media buffer pointer */
                           G_FX_MEDIA0_MEDIA_MEMORY_SIZE,             /* Media buffer size */
                           (char *)G_FX_MEDIA0_VOLUME_NAME,           /* Volume name */
                           G_FX_MEDIA0_NUMBER_OF_FATS,                /* Number of FATs */
                           G_FX_MEDIA0_DIRECTORY_ENTRIES,             /* Directory entries */
                           G_FX_MEDIA0_HIDDEN_SECTORS,                /* Hidden sectors */
                           G_FX_MEDIA0_TOTAL_SECTORS,                 /* Total sectors */
                           G_FX_MEDIA0_BYTES_PER_SECTOR,              /* Sector size */
                           G_FX_MEDIA0_SECTORS_PER_CLUSTER,           /* Sectors per cluster */
                           MEDIA_SECTOR_HEADS_VALUE,                  /* Heads (disk media) */
                           MEDIA_SECTORS_PER_HEAD);                   /* Sectors per track (disk media) */
}

/*******************************************************************************************************************//**
 * @brief     This function creates a file.
 * @param[in] p_file_name               Pointer to the file name.
 * @retval    FX_SUCCESS                Created successfully.
 * @retval    Any other error codes     Failed to create.
 **********************************************************************************************************************/
UINT file_create(CHAR * p_file_name)
{
    return fx_file_create(&s_fx_media0, p_file_name);
}

/*******************************************************************************************************************//**
 * @brief     This function writes pre-defined data to a file and sets the date and time of the file.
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

    /* Fill the write buffer with data */
    update_buffer();

    /* Write the fixed data to the opened file */
    status = fx_file_write(&s_file, s_write_data, WRITE_ITEM_SIZE);
    if (FX_SUCCESS != status)
    {
        fx_file_close(&s_file);
        return status;
    }

    /* Set date and time */
    status = fx_file_date_time_set(&s_fx_media0, p_file_name, s_time.year, s_time.month, s_time.date,
                                   s_time.hour, s_time.min, s_time.sec);
    if (FX_SUCCESS != status)
    {
        fx_file_close(&s_file);
        return status;
    }

    /* Close the file using the Azure FileX API */
    return fx_file_close(&s_file);
}

/*******************************************************************************************************************//**
 * @brief     This function reads a file and compares the read data with the written data.
 * @param[in] p_file_name               Pointer to the file name.
 * @retval    FX_SUCCESS                Read and verified successfully.
 * @retval    Any other error codes     Failed to read or verify.
 **********************************************************************************************************************/
UINT file_read(CHAR * p_file_name)
{
    UINT status = FX_SUCCESS;
    ULONG read_size = RESET_VALUE;

    /* Open the file for reading by using the Azure FileX API */
    status = fx_file_open(&s_fx_media0, &s_file, p_file_name, FX_OPEN_FOR_READ);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Fill the read buffer with zero */
    memset(s_read_data, RESET_VALUE, WRITE_ITEM_SIZE);

    /* Read data from the file */
    status = fx_file_read(&s_file, s_read_data, WRITE_ITEM_SIZE, &read_size);
    if (FX_SUCCESS != status)
    {
        fx_file_close(&s_file);
        return status;
    }

    /* Close the file using the Azure FileX API */
    status = fx_file_close(&s_file);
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
 * @brief     This function deletes a file.
 * @param[in] p_file_name               Pointer to the file name.
 * @retval    FX_SUCCESS                Deleted successfully.
 * @retval    Any other error codes     Failed to delete.
 **********************************************************************************************************************/
UINT file_delete(CHAR * p_file_name)
{
    return fx_file_delete(&s_fx_media0, p_file_name);
}

/*******************************************************************************************************************//**
 * @brief     This function de-initializes the opened media.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void filex_deinit(void)
{
    /* Close the opened media. An error is ignored because the application is entering the trap state */
    fx_media_close(&s_fx_media0);
}

/*******************************************************************************************************************//**
 * @brief     This function fills the write buffer with pre-defined data.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void update_buffer(void)
{
    for (uint16_t count = RESET_VALUE; count < WRITE_ITEM_SIZE; count++)
    {
        s_write_data[count] = (uint8_t)count;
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

    /* Convert the month abbreviation to its numeric value */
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
 * @brief     This function is a callback for the FileX LevelX NOR module.
 * @param[in] p_args                    Pointer to the callback argument.
 * @retval    None.
 **********************************************************************************************************************/
void g_rm_filex_levelx_nor_0_callback(rm_filex_levelx_nor_callback_args_t * p_args)
{
    if (RM_FILEX_LEVELX_NOR_EVENT_BUSY == p_args->event)
    {
        /* Put the thread to sleep while waiting for the operation to complete */
        tx_thread_sleep(1U);
    }
}
