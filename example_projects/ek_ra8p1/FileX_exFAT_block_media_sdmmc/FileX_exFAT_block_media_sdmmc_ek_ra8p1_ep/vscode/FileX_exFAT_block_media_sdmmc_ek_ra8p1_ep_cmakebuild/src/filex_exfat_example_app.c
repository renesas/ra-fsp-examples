/***********************************************************************************************************************
 * File Name    : filex_exfat_example_app.c
 * Description  : Example application layer for the FileX exFAT Block Media SDMMC EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - filex_thread_entry.c calls a single function: filex_exfat_example_app_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "filex_exfat_example_app.h"
#include "filex_exfat_ep.h"
#include "console.h"

/* Private variables */
static CHAR s_dir_name[] = DIR_NAME_ONE;
static CHAR s_file_name[] = FILE_NAME_ONE;

/* Private functions */
static void media_open_operation(void);
static UINT media_verify(void);
static void media_get_property_operation(void);
static void media_format_operation(void);
static void media_close_operation(void);
static void dir_create_operation(void);
static void dir_get_property_operation(void);
static void dir_delete_operation(void);
static void file_create_operation(void);
static void file_write_operation(void);
static void file_read_operation(void);
static void file_delete_operation(void);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the FileX exFAT Block Media SDMMC example application.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void filex_exfat_example_app_run(void)
{
    UINT status = RESET_VALUE;
    UINT err_tx = TX_SUCCESS;
    ULONG actual_event = RESET_VALUE;

    err_tx = tx_event_flags_get(&g_request_event, REQUEST_START_FILE_SYSTEM,\
                                TX_OR_CLEAR, &actual_event, TX_WAIT_FOREVER);
    TERM_ERR_TRAP(TX_SUCCESS != err_tx, err_tx, "tx_event_flags_get for REQUEST_START_FILE_SYSTEM failed");

    /* Initialize the FileX file system */
    status = file_system_init();
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "file_system_init failed");

    while (true)
    {
        /* Wait for a request event from the console thread */
        actual_event = RESET_VALUE;
        err_tx = tx_event_flags_get(&g_request_event, FILE_SYSTEM_REQUEST_MASK,
                                    TX_OR_CLEAR, &actual_event, TX_WAIT_FOREVER);
        TERM_ERR_TRAP(TX_SUCCESS != err_tx, err_tx, "tx_event_flags_get for FILE_SYSTEM_REQUEST_MASK failed");

        /* Perform file system operations as required by the user */
        switch (actual_event)
        {
            case REQUEST_MEDIA_OPEN:
            {
                media_open_operation();
                break;
            }

            case REQUEST_MEDIA_PROPERTY:
            {
                media_get_property_operation();
                break;
            }

            case REQUEST_MEDIA_FORMAT:
            {
                media_format_operation();
                break;
            }

            case REQUEST_MEDIA_CLOSE:
            {
                media_close_operation();
                break;
            }

            case REQUEST_DIR_CREATE:
            {
                dir_create_operation();
                break;
            }

            case REQUEST_DIR_PROPERTY:
            {
                dir_get_property_operation();
                break;
            }

            case REQUEST_DIR_DELETE:
            {
                dir_delete_operation();
                break;
            }

            case REQUEST_FILE_CREATE:
            {
                file_create_operation();
                break;
            }

            case REQUEST_FILE_WRITE:
            {
                file_write_operation();
                break;
            }

            case REQUEST_FILE_READ:
            {
                file_read_operation();
                break;
            }

            case REQUEST_FILE_DELETE:
            {
                file_delete_operation();
                break;
            }

            default:
            {
                PRINT_INFO_STR("This request is not supported");
                break;
            }
        }

        /* Send a request complete event flag to the console thread */
        err_tx = tx_event_flags_set(&g_request_event, REQUEST_COMPLETED, TX_OR);
        TERM_ERR_TRAP(TX_SUCCESS != err_tx, err_tx, "tx_event_flags_set for REQUEST_COMPLETED failed");
        tx_thread_sleep(1U);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function opens the FileX media.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void media_open_operation(void)
{
    UINT status = FX_SUCCESS;

    PRINT_INFO_STR("Opening media...");

    /* Check media inserted */
    if (RESET_VALUE == (g_fx_media_status & MEDIA_INSERTED))
    {
        PRINT_INFO_STR(CARD_TYPE " is not inserted. Please insert the " CARD_TYPE);
        return;
    }

    /* Check media opened */
    if (RESET_VALUE != (g_fx_media_status & MEDIA_OPENED))
    {
        PRINT_INFO_STR("Media has already been opened");
        return;
    }

    /* Open media using the Azure FileX API */
    status = media_open();
    if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("Failed to open the media. Please format the media");
        return;
    }

    PRINT_INFO_STR("Media was opened successfully");
}

/*******************************************************************************************************************//**
 * @brief     This function verifies the current state of the block media.
 * @param[in] None.
 * @retval    FX_SUCCESS                Media state is valid.
 * @retval    FX_MEDIA_INVALID          Media is not inserted.
 * @retval    FX_MEDIA_NOT_OPEN         Media has not been opened.
 * @retval    FX_INVALID_STATE          Media failed to open.
 **********************************************************************************************************************/
static UINT media_verify(void)
{
    /* Check media inserted */
    if (RESET_VALUE == (g_fx_media_status & MEDIA_INSERTED))
    {
        PRINT_INFO_STR(CARD_TYPE " is not inserted. Please insert the " CARD_TYPE);
        return FX_MEDIA_INVALID;
    }

    /* Check media open */
    if (RESET_VALUE == (g_fx_media_status & MEDIA_OPEN))
    {
        PRINT_INFO_STR("The media is not open. Please open the media");
        return FX_MEDIA_NOT_OPEN;
    }

    /* Check media opened */
    if (RESET_VALUE == (g_fx_media_status & MEDIA_OPENED))
    {
        PRINT_ERR_STR("Failed to open the media. Please format the media");
        return FX_INVALID_STATE;
    }

    return FX_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief     This function retrieves a displays the media properties..
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void media_get_property_operation(void)
{
    UINT status = FX_SUCCESS;
    media_property_t media =
    {
     .phy_size = RESET_VALUE,
     .total_size = RESET_VALUE,
     .free_size = RESET_VALUE
    };

    /* Verify the current state of the media */
    status = media_verify();
    if (FX_SUCCESS != status)
    {
        return;
    }

    PRINT_INFO_STR("Getting media properties...");

    /* Get the physical size of the SD card */
    status = media_get_property(&media);
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "media_get_property failed");
    term_print_data(TERM_OP_MSG_MEDIA_PROPERTY, sizeof(media_property_t), &media);
}

/*******************************************************************************************************************//**
 * @brief     This function formats the media in exFAT format.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void media_format_operation(void)
{
    UINT status = FX_SUCCESS;

    /* Check media inserted */
    if (RESET_VALUE == (g_fx_media_status & MEDIA_INSERTED))
    {
        PRINT_INFO_STR(CARD_TYPE " is not inserted. Please insert the " CARD_TYPE);
        return;
    }

    /* Check media open */
    if (RESET_VALUE == (g_fx_media_status & MEDIA_OPEN))
    {
        PRINT_INFO_STR("The media must be opened before formatting");
        return;
    }

    PRINT_INFO_STR("Formatting the media in exFAT format...");

    /* Format the media in exFAT format */
    status = media_format();
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "media_format failed");
    PRINT_INFO_STR("Media was formatted successfully");
}

/*******************************************************************************************************************//**
 * @brief     This function closes the FileX media.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void media_close_operation(void)
{
    UINT status = FX_SUCCESS;

    /* Verify the current state of the media */
    status = media_verify();
    if (FX_SUCCESS != status)
    {
        return;
    }

    PRINT_INFO_STR("Closing media...");

    /* Close media using the Azure FileX API */
    status = media_close();
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "media_close failed");
    PRINT_INFO_STR("Media was closed successfully");
}

/*******************************************************************************************************************//**
 * @brief     This function creates a directory.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void dir_create_operation(void)
{
    UINT status = FX_SUCCESS;
    entry_info_t entry =
    {
     .name = {NULL_CHAR},
     .attr = RESET_VALUE,
     .size = RESET_VALUE,
     .time = {
              .month = RESET_VALUE,
              .date  = RESET_VALUE,
              .year  = RESET_VALUE,
              .hour  = RESET_VALUE,
              .min   = RESET_VALUE,
              .sec   = RESET_VALUE
             }
    };

    /* Verify the current status of the media */
    status = media_verify();
    if (FX_SUCCESS != status)
    {
        return;
    }

    PRINT_INFO_STR("Creating a new directory...");

    /* Create a directory using Azure FileX API */
    status = dir_create(s_dir_name);

    if (FX_ALREADY_CREATED == status)
    {
        PRINT_INFO_STR("Directory already exists");
        return;
    }
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "dir_create failed");
    PRINT_INFO_STR("Directory was created successfully");

    status = get_info(s_dir_name, &entry);
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "get_info failed");
    term_print_data(TERM_OP_MSG_ENTRY_INFO, sizeof(entry_info_t), &entry);
}

/*******************************************************************************************************************//**
 * @brief     This function retrieves root directory properties.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void dir_get_property_operation(void)
{
    UINT status = FX_SUCCESS;
    dir_property_t dir =
    {
     .file      = RESET_VALUE,
     .subdir    = RESET_VALUE,
     .file_size = RESET_VALUE
    };
    volume_info_t volume =
    {
     .label   = {NULL_CHAR},
     .number  = RESET_VALUE
    };
    entry_info_t entry =
    {
     .name = {NULL_CHAR},
     .attr = RESET_VALUE,
     .size = RESET_VALUE,
     .time = {
              .month = RESET_VALUE,
              .date  = RESET_VALUE,
              .year  = RESET_VALUE,
              .hour  = RESET_VALUE,
              .min   = RESET_VALUE,
              .sec   = RESET_VALUE,
             }
    };

    /* Verify the current status of the media */
    status = media_verify();
    if (FX_SUCCESS != status)
    {
        return;
    }

    PRINT_INFO_STR("Getting directory properties...");

    /* Get media volume information */
    status = media_volume(&volume);
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "media_volume failed");
    term_print_data(TERM_OP_MSG_MEDIA_VOLUME_INFO, sizeof(volume_info_t), &volume);

    /* Retrieve the first entry in the current directory */
    status = dir_first_entry(&entry);
    if (FX_NO_MORE_ENTRIES == status)
    {
        PRINT_INFO_STR("The directory is empty");
        return;
    }
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "dir_first_entry failed");

    do
    {
        /* In case the entry is a directory */
        if (FX_DIRECTORY == (entry.attr & FX_DIRECTORY))
        {
            term_print_data(TERM_OP_MSG_ENTRY_INFO, sizeof(entry_info_t), &entry);
            dir.subdir++;                           /* Count the number of directories */
        }

        /* In case the entry is a file */
        else if (FX_ARCHIVE == (entry.attr & FX_ARCHIVE))
        {
            term_print_data(TERM_OP_MSG_ENTRY_INFO, sizeof(entry_info_t), &entry);
            dir.file_size += (ULONG64)entry.size;   /* Calculate total files size */
            dir.file ++;                            /* Count the number of files */
        }
        else
        {
           /* Do nothing */
        }

        /* Retrieve the next entry in the current directory */
        status = dir_next_entry(&entry);
        if ((FX_SUCCESS != status) && (FX_NO_MORE_ENTRIES != status))
        {
            TERM_ERR_TRAP(FX_SUCCESS != status, status, "dir_next_entry failed");
        }
    } while (FX_NO_MORE_ENTRIES != status);
    term_print_data(TERM_OP_MSG_DIR_PROPERTY, sizeof(dir_property_t), &dir);
}

/*******************************************************************************************************************//**
 * @brief     This function deletes a directory.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void dir_delete_operation(void)
{
    UINT status = FX_SUCCESS;

    /* Verify the current status of the media */
    status = media_verify();
    if (FX_SUCCESS != status)
    {
        return;
    }

    PRINT_INFO_STR("Deleting the directory...");

    /* Delete a directory using Azure FileX API */
    status = dir_delete(s_dir_name);

    if (FX_NOT_FOUND == status)
    {
        PRINT_INFO_STR("The directory does not exist");
        return;
    }

    if (FX_DIR_NOT_EMPTY == status)
    {
        PRINT_INFO_STR("The directory is not empty");
        return;
    }
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "dir_delete failed");

    /* Flush cached data to the physical media */
    status = media_flush();
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "media_flush failed");
    PRINT_INFO_STR("Directory was deleted successfully");
}

/*******************************************************************************************************************//**
 * @brief     This function creates a file.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void file_create_operation(void)
{
    UINT status = FX_SUCCESS;
    entry_info_t entry =
    {
     .name = {NULL_CHAR},
     .attr = RESET_VALUE,
     .size = RESET_VALUE,
     .time = {
              .month = RESET_VALUE,
              .date  = RESET_VALUE,
              .year  = RESET_VALUE,
              .hour  = RESET_VALUE,
              .min   = RESET_VALUE,
              .sec   = RESET_VALUE,
             }
    };

    /* Verify the current state of the media */
    status = media_verify();
    if (FX_SUCCESS != status)
    {
        return;
    }

    PRINT_INFO_STR("Creating a new file...");

    /* Create a new file using the Azure FileX API */
    status = file_create(s_file_name);

    if (FX_ALREADY_CREATED == status)
    {
        PRINT_INFO_STR("The file already exists");
        return;
    }
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "file_create failed");
    PRINT_INFO_STR("File was created successfully");

    status = get_info(s_file_name, &entry);
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "get_info failed");
    term_print_data(TERM_OP_MSG_ENTRY_INFO, sizeof(entry_info_t), &entry);
}

/*******************************************************************************************************************//**
 * @brief     This function writes fixed data to a file.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void file_write_operation(void)
{
    UINT status = RESET_VALUE;
    app_time_t time =
    {
     .month = RESET_VALUE,
     .date  = RESET_VALUE,
     .year  = RESET_VALUE,
     .hour  = RESET_VALUE,
     .min   = RESET_VALUE,
     .sec   = RESET_VALUE,
    };
    entry_info_t entry =
    {
     .name = {NULL_CHAR},
     .attr = RESET_VALUE,
     .size = RESET_VALUE,
     .time = {
              .month = RESET_VALUE,
              .date  = RESET_VALUE,
              .year  = RESET_VALUE,
              .hour  = RESET_VALUE,
              .min   = RESET_VALUE,
              .sec   = RESET_VALUE,
             }
    };

    /* Verify the current state of the media */
    status = media_verify();
    if (FX_SUCCESS != status)
    {
        return;
    }

    /* Open the file for writing by using the Azure FileX API */
    status = file_open(s_file_name, FX_OPEN_FOR_WRITE);
    if (FX_NOT_FOUND == status)
    {
        PRINT_INFO_STR("File does not exist");
        return;
    }
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "file_open failed");
    PRINT_INFO_STR("Writing data to the file. Please wait for the operation to complete...");

    status = file_write(&time, s_file_name, &entry);
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "file_write failed");
    term_print_data(TERM_OP_MSG_ENTRY_INFO, sizeof(entry_info_t), &entry);
    PRINT_INFO_STR("Data was written to the file successfully");
}

/*******************************************************************************************************************//**
 * @brief     This function reads and verifies data from a file.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void file_read_operation(void)
{
    UINT status = FX_SUCCESS;
    CHAR read_data[READ_BUFFER_SIZE + 1U] = {RESET_VALUE};
    ULONG len = RESET_VALUE;
    entry_info_t entry =
    {
     .name = {NULL_CHAR},
     .attr = RESET_VALUE,
     .size = RESET_VALUE,
     .time = {
              .month = RESET_VALUE,
              .date  = RESET_VALUE,
              .year  = RESET_VALUE,
              .hour  = RESET_VALUE,
              .min   = RESET_VALUE,
              .sec   = RESET_VALUE,
             }
    };

    /* Verify the current state of the media */
    status = media_verify();
    if (FX_SUCCESS != status)
    {
        return;
    }

    /* Open the file for reading by using the Azure FileX API */
    status = file_open(s_file_name, FX_OPEN_FOR_READ);
    if (FX_NOT_FOUND == status)
    {
        PRINT_INFO_STR("File does not exist");
        return;
    }
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "file_open failed");
    PRINT_INFO_STR("Reading data from the file...");

    status = file_read(&len, read_data, s_file_name, &entry);
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "file_read failed");
    term_print_data(TERM_OP_MSG_ENTRY_INFO, sizeof(entry_info_t), &entry);

    if (READ_BUFFER_SIZE > len)
    {
        /* Display content of the file */
        PRINT_INFO_STR("Content of the file");
        term_print_data(TERM_OP_MSG_INFO_STR, len + 1U, read_data);
    }
    else
    {
        /* Display content of the first 1 KB of the file */
        PRINT_INFO_STR("Content of the first 1 kB of the file");
        term_print_data(TERM_OP_MSG_INFO_STR, READ_BUFFER_SIZE + 1U, read_data);
    }
    PRINT_INFO_STR("File was read successfully");
}

/*******************************************************************************************************************//**
 * @brief     This function deletes a file.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void file_delete_operation(void)
{
    UINT status = FX_SUCCESS;

    /* Verify the current state of the media */
    status = media_verify();
    if (FX_SUCCESS != status)
    {
        return;
    }

    PRINT_INFO_STR("Deleting the file...");

    /* Delete the file using the Azure FileX API */
    status = file_delete(s_file_name);
    if (FX_NOT_FOUND == status)
    {
        PRINT_INFO_STR("The file does not exist");
        return;
    }
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "file_delete failed");

    /* Flush cached data to the physical media */
    status = media_flush();
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "media_flush failed");
    PRINT_INFO_STR("File was deleted successfully");
}
