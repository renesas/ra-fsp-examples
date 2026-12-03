/***********************************************************************************************************************
 * File Name    : filex_sdmmc_example_app.c
 * Description  : Example application layer for the FileX Block Media SDMMC EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - filex_thread_entry.c calls a single function: filex_sdmmc_example_app_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdint.h>
#include <stdlib.h>
#include "filex_sdmmc_ep.h"
#include "filex_sdmmc_example_app.h"

/* Private variables */
static CHAR s_dir_name[] = DIR_NAME_ONE;
static CHAR s_file_name_one[] = FILE_NAME_ONE;
static CHAR s_file_name_two[] = FILE_NAME_TWO;
static CHAR s_file_name_three[] = FILE_NAME_THREE;

/* Private functions */
static void file_system_operation(UINT option);
static UINT create_dir_and_file(void);
static UINT write_and_read_file(void);
static void check_space_available(ULONG required_space);
static UINT display_content(void);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the FileX Block Media SDMMC example application.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void filex_sdmmc_example_app_run(void)
{
    UINT status = FX_SUCCESS;
    char input[TERM_IP_MAX_SIZE] = {NULL_CHAR};

    /* Initialize the Terminal Thread */
    term_thread_init_check();

    /* Print EP and banner info */
    term_print_data(TERM_OP_MSG_BANNER, RESET_VALUE, NULL);

    /* Initialize the FileX file system */
    status = file_system_init();
    if (FX_SUCCESS != status)
    {
        if ((UINT)FSP_ERR_TIMEOUT == status)
        {
            PRINT_ERR_STR("Insert "CARD_TYPE" and restart the application.");
        }
        PRINT_ERR_STR("file_system_init failed.");
        ERROR_TRAP(status);
        return;
    }
    PRINT_INFO_STR(CARD_TYPE" is inserted.");

    /* Open media using the Azure FileX API */
    status =  media_open();
    if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("Failed to open the media. Please format "CARD_TYPE);
    }

    while (true)
    {
        /* Wait until the card is inserted again if it has been removed */
        if (card_removal_check())
        {
            PRINT_INFO_STR(CARD_TYPE" is removed. Please insert "CARD_TYPE" to proceed.");

            /* Suspend until the card inserted event is received */
            if (card_insertion_check())
            {
                PRINT_INFO_STR(CARD_TYPE" is inserted.");
            }
        }

        /* Print the menu options */
        term_print_data(TERM_OP_MSG_MENU, RESET_VALUE, NULL);

        /* Wait for user input */
        do
        {
            status = term_ip_get(input, sizeof(input));
        } while (TX_SUCCESS != status);

        /* Perform file system operations as required by the user */
        file_system_operation((UINT)atoi(input));
        tx_thread_sleep(1U);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function performs file system operations based on the user option.
 * @param[in] option                    The user option for file system operations.
 * @retval    None.
 **********************************************************************************************************************/
static void file_system_operation(UINT option)
{
    UINT status = FX_SUCCESS;

    if ((FORMAT_CARD == option) || (FILE_CREATION == option) || (DISPLAY_CONTENT == option))
    {
        /* Check if the card has been removed */
        if (card_removal_check())
        {
            PRINT_ERR_STR(CARD_TYPE" is removed. Please insert "CARD_TYPE" to proceed.");
            return;
        }
    }

    switch (option)
    {
        case FORMAT_CARD:
        {
            PRINT_INFO_STR("FAT32 formatting of "CARD_TYPE", as per user input.");
            tx_thread_sleep(1U);
            status = media_format();
            TERM_ERR_TRAP(FX_SUCCESS != status, status, "media_format failed.");
            PRINT_INFO_STR("Media formatted successfully!");
            break;
        }

        case FILE_CREATION:
        {
            /* Check media opened */
            if (!g_media_open_flag)
            {
                status = media_open();
                if (FX_SUCCESS != status)
                {
                    PRINT_ERR_STR("Failed to open the media. Please format "CARD_TYPE);
                    break;
                }
            }

            status = create_dir_and_file();
            TERM_ERR_TRAP(FX_SUCCESS != status, status, "create_dir_and_file failed.");
            status = write_and_read_file();
            TERM_ERR_TRAP(FX_SUCCESS != status, status, "write_and_read_file failed.");
            break;
        }

        case DISPLAY_CONTENT:
        {
            /* Check media opened */
            if (!g_media_open_flag)
            {
                status = media_open();
                if (FX_SUCCESS != status)
                {
                    PRINT_ERR_STR("Failed to open the media. Please format "CARD_TYPE);
                    break;
                }
            }

            status = display_content();
            TERM_ERR_TRAP(FX_SUCCESS != status, status, "display_content failed.");
            break;
        }

        default:
        {
            PRINT_INFO_STR("Please enter a valid input.");
            break;
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     This function creates a directory and files.
 * @param[in] None.
 * @retval    FX_SUCCESS                Operated successfully.
 * @retval    Any other error codes     Failed to operate.
 **********************************************************************************************************************/
static UINT create_dir_and_file(void)
{
    UINT status = FX_SUCCESS;

    PRINT_INFO_STR("Checking available space for directory/file creation.");
    check_space_available(DIR_SPACE_REQUIRED);

    /* Create directory on media inserted */
    status = dir_create(s_dir_name);
    if (FX_ALREADY_CREATED == status)
    {
        PRINT_INFO_STR("Directory already exists.");
    }
    else if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("Directory creation failed.");
        return status;
    }
    else
    {
        PRINT_INFO_STR("Directory created successfully.");
    }

    /* Create the first file */
    status = file_create(s_file_name_one);
    if (FX_ALREADY_CREATED == status)
    {
        PRINT_INFO_STR("File1 already exists.");
    }
    else if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("File1 creation failed.");
        return status;
    }
    else
    {
        PRINT_INFO_STR("File1 created successfully.");
    }

    /* Create the second file */
    status = file_create(s_file_name_two);
    if (FX_ALREADY_CREATED == status)
    {
        PRINT_INFO_STR("File2 already exists.");
    }
    else if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("File2 creation failed.");
        return status;
    }
    else
    {
        PRINT_INFO_STR("File2 created successfully.");
    }

    /* Create the third file */
    status = file_create(s_file_name_three);
    if (FX_ALREADY_CREATED == status)
    {
        PRINT_INFO_STR("File3 already exists.");
    }
    else if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("File3 creation failed.");
        return status;
    }
    else
    {
        PRINT_INFO_STR("File3 created successfully.\r\n");
    }

    return FX_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief     This function writes and reads data of a file.
 * @param[in] None.
 * @retval    FX_SUCCESS                Operated successfully.
 * @retval    Any other error codes     Failed to operate.
 **********************************************************************************************************************/
static UINT write_and_read_file(void)
{
    UINT status = FX_SUCCESS;

    PRINT_INFO_STR("Checking available space writing pre-defined data.");
    check_space_available(WRITE_ITEM_SIZE);

    /* Perform write operations on the file created */
    status = file_write(s_file_name_one);
    if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("file_write failed.");
        return status;
    }
    PRINT_INFO_STR("Write operation completed.");

    /* Read the file contents and compare them with the written data */
    status = file_read(s_file_name_one);
    if (FX_INVALID_CHECKSUM == status)
    {
        PRINT_ERR_STR("Write and read data did not match.");
        return status;
    }
    else if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("file_read failed.");
    }
    else
    {
        PRINT_INFO_STR("Read operation completed successfully.");
        PRINT_INFO_STR("Write and read data matched.");
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function checks whether the required space is available on the media.
 * @param[in] required_space            Required media space in bytes.
 * @retval    None.
 **********************************************************************************************************************/
static void check_space_available(ULONG required_space)
{
    UINT status = FX_SUCCESS;
    ULONG space_available = RESET_VALUE;

    /* Check if space is available on media to proceed */
    status = media_space_get(&space_available);
    TERM_ERR_TRAP(FX_SUCCESS != status, status, "media_space_get failed.");
    term_print_data(TERM_OP_MSG_MEDIA_SPACE, sizeof(ULONG), &space_available);

    TERM_ERR_TRAP(required_space > space_available, FX_NO_MORE_SPACE, "Required space is not available.");
    PRINT_INFO_STR("Required space is available.");
}

/*******************************************************************************************************************//**
 * @brief     This function displays the content of the current directory.
 * @param[in] None.
 * @retval    FX_SUCCESS                Displayed successfully.
 * @retval    Any other error codes     Failed to display.
 **********************************************************************************************************************/
static UINT display_content(void)
{
    UINT status = FX_SUCCESS;
    entry_info_t entry = {.name = {RESET_VALUE}, .attr = RESET_VALUE, .size = RESET_VALUE,
                          .time = {.month = RESET_VALUE, .date = RESET_VALUE, .year = RESET_VALUE,
                                   .hour = RESET_VALUE, .min = RESET_VALUE, .sec = RESET_VALUE}
                         };

    /* Extract first entry details in the current directory */
    status = entry_first_get(&entry);
    if (FX_NO_MORE_ENTRIES == status)
    {
        PRINT_INFO_STR("Directory empty.");
        return FX_SUCCESS;
    }
    else if (FX_SUCCESS != status)
    {
        return status;
    }
    else
    {
        term_print_data(TERM_OP_MSG_ENTRY_HEADER, RESET_VALUE, NULL);
    }

    /* Check all entries in the current directory */
    do
    {
        /* Display entry information */
        term_print_data(TERM_OP_MSG_ENTRY_INFO, sizeof(entry_info_t), &entry);

        /* Extract details of next entry in the current directory */
        status = entry_next_get(&entry);
        if ((FX_SUCCESS != status) && (FX_NO_MORE_ENTRIES != status))
        {
            return status;
        }
    }
    while (FX_NO_MORE_ENTRIES != status);

    return FX_SUCCESS;
}
