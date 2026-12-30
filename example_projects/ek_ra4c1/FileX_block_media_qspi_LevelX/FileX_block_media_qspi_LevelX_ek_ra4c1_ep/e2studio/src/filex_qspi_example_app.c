/***********************************************************************************************************************
 * File Name    : filex_qspi_example_app.c
 * Description  : Example application layer for the FileX Block Media QSPI LevelX EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - filex_thread_entry.c calls a single function: filex_qspi_example_app_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdlib.h>
#include "filex_qspi_ep.h"
#include "filex_qspi_example_app.h"

/* Private variables */
static CHAR s_file_name_one[] = FILE_NAME_ONE;
static CHAR s_file_name_two[] = FILE_NAME_TWO;

/* Private functions */
static void file_system_operation(UINT option);
static UINT erase_flash_operation(void);
static UINT format_media_operation(void);
static UINT file_1_write_operation(void);
static UINT file_2_write_read_compare_operation(void);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the FileX Block Media QSPI LevelX example application.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void filex_qspi_example_app_run(void)
{
    UINT status = FX_SUCCESS;
    fsp_err_t err = FSP_SUCCESS;
    char input[TERM_IP_MAX_SIZE] = {NULL_CHAR};

    /* Initialize the Terminal Thread */
    term_thread_init_check();

    /* Print EP and banner info */
    term_print_data(TERM_OP_MSG_BANNER, RESET_VALUE, NULL);

    /* Initialize the QSPI flash device */
    err = qspi_setup(&g_qspi0_ctrl, &g_qspi0_cfg);
    if (FSP_SUCCESS != err)
    {
        PRINT_ERR_STR("qspi_setup failed");
        ERROR_TRAP(err);
        return;
    }
    PRINT_INFO_STR("Initialized QSPI flash device");

    /* Initialize the FileX and LevelX systems */
    status = levelx_init();
    if (LX_SUCCESS != status)
    {
        PRINT_ERR_STR("levelx_init failed");
        ERROR_TRAP(status);
        return;
    }

    /* Set the system date and time */
    status = system_date_time_set();
    if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("system_date_time_set failed");
        ERROR_TRAP(status);
        return;
    }

    while (true)
    {
        /* Print the menu options */
        term_print_data(TERM_OP_MSG_MENU, RESET_VALUE, NULL);

        /* Wait for user input */
        do
        {
            status = term_ip_get(input, sizeof(input));
        } while (TX_SUCCESS != status);

        /* Perform file system operations as required by the user */
        file_system_operation((UINT)atoi(input));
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

    switch (option)
    {
        case ERASE_QSPI_FLASH:
        {
            status = erase_flash_operation();
            TERM_ERR_TRAP(FX_SUCCESS != status, status, "erase_flash_operation failed");
            break;
        }

        case FORMAT_MEDIA:
        {
            status = format_media_operation();
            TERM_ERR_TRAP(FX_SUCCESS != status, status, "format_media_operation failed");
            break;
        }

        case FILE_1_WRITE:
        {
            status = file_1_write_operation();
            TERM_ERR_TRAP(FX_SUCCESS != status, status, "file_1_write_operation failed");
            break;
        }

        case FILE_2_WRITE_READ_COMPARE:
        {
            status = file_2_write_read_compare_operation();
            TERM_ERR_TRAP(FX_SUCCESS != status, status, "file_2_write_read_compare_operation failed");
            break;
        }

        default:
        {
            PRINT_INFO_STR("Please enter a valid input");
            break;
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     This function erases the QSPI flash device before using LevelX for the first time.
 * @param[in] None.
 * @retval    FX_SUCCESS                Erased successfully.
 * @retval    Any other error codes     Failed to erase.
 **********************************************************************************************************************/
static UINT erase_flash_operation(void)
{
    UINT status = FX_SUCCESS;

    PRINT_INFO_STR("Erasing QSPI flash device...");

    status = erase_qspi_flash();
    if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("erase_qspi_flash failed");
        return status;
    }

    PRINT_INFO_STR("Erasing QSPI flash device successful");

    return FX_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief     This function formats the media.
 * @param[in] None.
 * @retval    FX_SUCCESS                Formatted successfully.
 * @retval    Any other error codes     Failed to format.
 **********************************************************************************************************************/
static UINT format_media_operation(void)
{
    UINT status = FX_SUCCESS;

    /* Close the media before format */
    status = media_close();
    if ((FX_SUCCESS != status) && (FX_MEDIA_NOT_OPEN != status))
    {
        PRINT_ERR_STR("media_close failed");
        return status;
    }

    PRINT_INFO_STR("Formatting QSPI flash");

    status = media_format();
    if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("media_format failed");
        return status;
    }

    PRINT_INFO_STR("Format operation is successful!");

    return FX_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief     This function creates a text file and writes pre-defined data to it.
 * @param[in] None.
 * @retval    FX_SUCCESS                Operated successfully.
 * @retval    Any other error codes     Failed to operate.
 **********************************************************************************************************************/
static UINT file_1_write_operation(void)
{
    UINT status = FX_SUCCESS;

    /* Open the media for file operations */
    status = media_open();
    if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("media_open failed");
        return status;
    }

    /* Create file1 */
    status = file_create(s_file_name_one);
    if (FX_ALREADY_CREATED == status)
    {
        PRINT_INFO_STR("File1 is already created");
    }
    else if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("file_create failed");
        return status;
    }
    else
    {
        PRINT_INFO_STR("File1 created successfully");
    }

    /* Write pre-defined data to file1 */
    status = file_write(s_file_name_one);
    if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("file_write failed");
        return status;
    }
    PRINT_INFO_STR("Written data to File1 successfully");

    /* Close the media */
    status = media_close();
    if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("media_close failed");
        return status;
    }

    PRINT_INFO_STR("File operation 1 is successful");

    return FX_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief     This function creates a text file, writes pre-defined data to it, reads the data back and compares them.
 * @param[in] None.
 * @retval    FX_SUCCESS                Operated successfully.
 * @retval    Any other error codes     Failed to operate.
 **********************************************************************************************************************/
static UINT file_2_write_read_compare_operation(void)
{
    UINT status = FX_SUCCESS;

    /* Open the media for file operations */
    status = media_open();
    if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("media_open failed");
        return status;
    }

    /* Delete file2 if already present */
    status = file_delete(s_file_name_two);
    if (FX_NOT_FOUND == status)
    {
        PRINT_INFO_STR("File2 not found");
    }
    else if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("file_delete failed");
        return status;
    }
    else
    {
        PRINT_INFO_STR("File2 deleted successfully");
    }

    /* Create file2 */
    status = file_create(s_file_name_two);
    if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("file_create failed");
        return status;
    }
    PRINT_INFO_STR("File2 created successfully");

    /* Write pre-defined data to file2 */
    status = file_write(s_file_name_two);
    if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("file_write failed");
        return status;
    }
    PRINT_INFO_STR("Written data to File2 successfully");

    /* Read data from file2 and compare it with the written data */
    status = file_read(s_file_name_two);
    if (FX_INVALID_CHECKSUM == status)
    {
        PRINT_ERR_STR("Write and read data did not match");
        return status;
    }
    else if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("file_read failed");
        return status;
    }
    else
    {
        /* Do nothing */
    }
    PRINT_INFO_STR("Read data from File2 successfully");
    PRINT_INFO_STR("Write and read data matched");

    /* Close the media */
    status = media_close();
    if (FX_SUCCESS != status)
    {
        PRINT_ERR_STR("media_close failed");
        return status;
    }

    PRINT_INFO_STR("File operation 2 is successful");

    return FX_SUCCESS;
}
