/***********************************************************************************************************************
 * File Name    : littlefs_qspi_example_app.c
 * Description  : Example application layer for the LittleFS QSPI EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - hal_entry.c calls a single function: littlefs_qspi_example_app_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "littlefs_qspi_example_app.h"
#include "console/uart_console.h"

/* Private variables */
static const char s_dir_name[] = DIR_NAME_ONE;
static const char s_file_name[] = FILE_NAME_ONE;
static char s_write_data[WRITE_BUFFER_SIZE] = {RESET_VALUE};
static char s_read_data[READ_BUFFER_SIZE] = {RESET_VALUE};
static const char * s_p_menu_type[MENU_MAX] =
{
    [MENU_MAIN]  = MAIN_MENU,
    [MENU_FLASH] = FLASH_MENU,
    [MENU_DIR]   = DIR_MENU,
    [MENU_FILE]  = FILE_MENU,
};
static menu_t s_menu = MENU_MAIN;

/* Private functions */
static void littlefs_qspi_operation(void);
static int32_t file_system_format(void);
static int32_t dir_create(void);
static int32_t dir_get_property(void);
static int32_t dir_delete(void);
static int32_t file_open(void);
static int32_t file_write(void);
static int32_t file_read(void);
static int32_t file_delete(void);
static void create_fixed_buffer(void);
static uint32_t get_user_input(void);
static request_event_t handle_user_request(void);
static void user_input(char * p_buf, int len);
static void handle_error(fsp_err_t err, const char * p_err_str);

/***********************************************************************************************************************
 * Function Name: littlefs_qspi_example_app_run.
 * Description  : Single entry-point for the LittleFS for QSPI flash example application.
 * Arguments    : None.
 * Return Value : None.
 **********************************************************************************************************************/
void littlefs_qspi_example_app_run(void)
{
    fsp_err_t err = FSP_SUCCESS;
    int32_t lfs_err = LFS_ERR_OK;
    fsp_pack_version_t version = {RESET_VALUE};

    /* Get FSP version information */
    R_FSP_VersionGet(&version);

    /* Turn off the error LED */
    R_IOPORT_PinWrite(&g_ioport_ctrl, g_bsp_leds.p_leds[ERR_LED], (bsp_io_level_t)BSP_IO_LEVEL_LOW);

    /* Initialize the UART console used for the terminal */
    if (FSP_SUCCESS != uart_console_init())
    {
        /* Turn on the error LED to indicate uart_console_init failed */
        R_IOPORT_PinWrite(&g_ioport_ctrl, g_bsp_leds.p_leds[ERR_LED], (bsp_io_level_t)BSP_IO_LEVEL_HIGH);

        return;     /* The UART failed to open, nothing can be printed */
    }

    /* Print the EP banner information */
    printf(BANNER_INFO, EP_VERSION, version.version_id_b.major, version.version_id_b.minor,
           version.version_id_b.patch);

    /* Print the EP information */
    printf(EP_INFO);

    /* Initialize the QSPI flash */
    err = qspi_init();
    handle_error(err, "qspi_init failed");
    printf("\r\n\r\nQSPI initialized successfully!");

    /* Initialize the LittleFS for the QSPI flash */
    lfs_err = littlefs_qspi_init();
    handle_error((fsp_err_t)lfs_err, "littlefs_qspi_init failed");
    printf("\r\n\r\nLittleFS QSPI initialized successfully!");

    while (true)
    {
        /* Print the current menu on the terminal */
        printf("%s", s_p_menu_type[s_menu]);

        /* Perform the file system operation requested by the user */
        littlefs_qspi_operation();
    }
}
/***********************************************************************************************************************
 * End of function littlefs_qspi_example_app_run
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: littlefs_qspi_operation.
 * Description  : This function performs the operation requested by the user.
 * Arguments    : None.
 * Return Value : None.
 **********************************************************************************************************************/
static void littlefs_qspi_operation(void)
{
    fsp_err_t err = FSP_SUCCESS;
    int32_t lfs_err = LFS_ERR_OK;
    request_event_t user_request = REQUEST_NONE;

    /* Get the user request */
    user_request = handle_user_request();

    if (REQUEST_NONE != user_request)
    {
        /* Perform the operation requested by the user */
        switch (user_request)
        {
            case REQUEST_ERASE_ENTIRE_QSPI:
            {
                printf("\r\n\r\nErase the entire QSPI flash");
                printf("\r\nThis operation will take several minutes. Please wait...");

                /* Erase the entire QSPI flash */
                err = erase_qspi_flash(SPI_FLASH_ERASE_SIZE_CHIP_ERASE);
                handle_error(err, "erase_qspi_flash for the entire QSPI flash failed");

                printf("\r\nErased entire QSPI flash successfully!");
                printf("\r\nPlease FORMAT THE FILE SYSTEM after erasing the entire QSPI flash!");
                break;
            }

            case REQUEST_ERASE_32KB_QSPI:
            {
                printf("\r\n\r\nErase the first 32 KB of the QSPI flash. Please wait...");

                /* Erase the first 32 KB of the QSPI flash */
                err = erase_qspi_flash(QSPI_32KB_BLOCK_SIZE);
                handle_error(err, "erase_qspi_flash for the first 32 KB of the QSPI flash failed");

                printf("\r\nErased the first 32 KB of the QSPI flash successfully!");
                printf("\r\nPlease FORMAT THE FILE SYSTEM after erasing the first 32 KB of the QSPI flash!");
                break;
            }

            case REQUEST_FILE_SYSTEM_FORMAT:
            {
                /* Format the file system */
                lfs_err = file_system_format();
                handle_error((fsp_err_t) lfs_err, "file_system_format failed");
                break;
            }

            case REQUEST_DIR_CREATE:
            {
                /* Create a new directory */
                lfs_err = dir_create();
                handle_error((fsp_err_t) lfs_err, "dir_create failed");
                break;
            }

            case REQUEST_DIR_PROPERTY:
            {
                /* Get the directory properties */
                lfs_err = dir_get_property();
                handle_error((fsp_err_t) lfs_err, "dir_get_property failed");
                break;
            }

            case REQUEST_DIR_DELETE:
            {
                /* Delete the directory */
                lfs_err = dir_delete();
                handle_error((fsp_err_t) lfs_err, "dir_delete failed");
                break;
            }

            case REQUEST_FILE_OPEN:
            {
                /* Create a new file or open an existing file */
                lfs_err = file_open();
                handle_error((fsp_err_t) lfs_err, "file_open failed");
                break;
            }

            case REQUEST_FILE_WRITE:
            {
                /* Write to the file */
                lfs_err = file_write();
                handle_error((fsp_err_t) lfs_err, "file_write failed");
                break;
            }

            case REQUEST_FILE_READ:
            {
                /* Read from the file */
                lfs_err = file_read();
                handle_error((fsp_err_t) lfs_err, "file_read failed");
                break;
            }

            case REQUEST_FILE_DELETE:
            {
                /* Delete the file */
                lfs_err = file_delete();
                handle_error((fsp_err_t) lfs_err, "file_delete failed");
                break;
            }

            default:
            {
                printf("\r\nInvalid input. Please provide input from below option");
                break;
            }
        }
    }
}
/***********************************************************************************************************************
 * End of function littlefs_qspi_operation
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: file_system_format.
 * Description  : This function formats the file system and mounts it again.
 * Arguments    : None.
 * Return Value : LFS_ERR_OK                Formatted successfully.
 *                Any other error codes     Failed to format.
 **********************************************************************************************************************/
static int32_t file_system_format(void)
{
    int32_t lfs_err = LFS_ERR_OK;

    printf("\r\n\r\nFormatting file system...");

    /* Format the file system */
    lfs_err = lfs_format(&g_rm_littlefs_lfs, &g_rm_littlefs_lfs_cfg);
    if (LFS_ERR_OK != lfs_err)
    {
        return lfs_err;
    }

    /* Mount the file system again */
    lfs_err = lfs_mount(&g_rm_littlefs_lfs, &g_rm_littlefs_lfs_cfg);
    if (LFS_ERR_OK != lfs_err)
    {
        return lfs_err;
    }

    printf("\r\nFile system has been formatted!");

    return lfs_err;
}
/***********************************************************************************************************************
 * End of function file_system_format
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: dir_create.
 * Description  : This function creates the directory and displays its name.
 * Arguments    : None.
 * Return Value : LFS_ERR_OK                Created successfully.
 *                Any other error codes     Failed to create.
 **********************************************************************************************************************/
static int32_t dir_create(void)
{
    int32_t lfs_err = LFS_ERR_OK;
    struct lfs_info dir_info;

    /* Clear the information structure */
    memset(&dir_info, RESET_VALUE, sizeof(dir_info));

    printf("\r\n\r\nCreate a new directory...");

    /* Create a new directory */
    lfs_err = lfs_mkdir(&g_rm_littlefs_lfs, s_dir_name);
    if (LFS_ERR_EXIST == lfs_err)
    {
        printf("\r\nDirectory had already existed!");
    }
    else if (LFS_ERR_OK != lfs_err)
    {
        return lfs_err;
    }
    else
    {
        printf("\r\nDirectory created successfully!");
    }

    /* Check the directory */
    lfs_err = lfs_stat(&g_rm_littlefs_lfs, s_dir_name, &dir_info);
    if (LFS_ERR_OK != lfs_err)
    {
        return lfs_err;
    }

    if (LFS_TYPE_DIR == dir_info.type)
    {
        printf("\r\nName of directory: %s", dir_info.name);
    }

    return lfs_err;
}
/***********************************************************************************************************************
 * End of function dir_create
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: dir_get_property.
 * Description  : This function gets and displays the properties of the directory.
 * Arguments    : None.
 * Return Value : LFS_ERR_OK                Got the properties successfully.
 *                Any other error codes     Failed to get the properties.
 **********************************************************************************************************************/
static int32_t dir_get_property(void)
{
    int32_t lfs_err = LFS_ERR_OK;
    struct lfs_info dir_info;

    /* Clear the information structure */
    memset(&dir_info, RESET_VALUE, sizeof(dir_info));

    printf("\r\n\r\nGet directory properties...");

    /* Get the directory properties */
    lfs_err = lfs_stat(&g_rm_littlefs_lfs, s_dir_name, &dir_info);
    if (LFS_ERR_NOENT == lfs_err)
    {
        printf("\r\nDirectory does not exist!");
        lfs_err = LFS_ERR_OK;
    }
    else if (LFS_ERR_OK != lfs_err)
    {
        return lfs_err;
    }
    else
    {
        if (LFS_TYPE_DIR == dir_info.type)
        {
            printf("\r\nName of directory: %s", dir_info.name);
            printf("\r\nType of directory: %s", TYPE_DIR);
            printf("\r\nGot directory properties successfully!");
        }
    }

    return lfs_err;
}
/***********************************************************************************************************************
 * End of function dir_get_property
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: dir_delete.
 * Description  : This function deletes the directory.
 * Arguments    : None.
 * Return Value : LFS_ERR_OK                Deleted successfully.
 *                Any other error codes     Failed to delete.
 **********************************************************************************************************************/
static int32_t dir_delete(void)
{
    int32_t lfs_err = LFS_ERR_OK;
    struct lfs_info dir_info;

    /* Clear the information structure */
    memset(&dir_info, RESET_VALUE, sizeof(dir_info));

    printf("\r\n\r\nDelete a directory...");

    /* Delete the directory */
    lfs_err = lfs_remove(&g_rm_littlefs_lfs, s_dir_name);
    if (LFS_ERR_NOENT == lfs_err)
    {
        printf("\r\nDirectory does not exist!");
        lfs_err = LFS_ERR_OK;
    }
    else if (LFS_ERR_NOTEMPTY == lfs_err)
    {
        printf("\r\nDirectory is not empty, delete the file in it first!");

        return lfs_err;
    }
    else if (LFS_ERR_OK != lfs_err)
    {
        return lfs_err;
    }
    else
    {
        /* Check the directory after deleting */
        lfs_err = lfs_stat(&g_rm_littlefs_lfs, s_dir_name, &dir_info);
        if (LFS_ERR_NOENT == lfs_err)
        {
            printf("\r\nDirectory deleted successfully!");
            lfs_err = LFS_ERR_OK;
        }
        else if (LFS_ERR_OK != lfs_err)
        {
            return lfs_err;
        }
        else
        {
            /* The directory still exists */
        }
    }

    return lfs_err;
}
/***********************************************************************************************************************
 * End of function dir_delete
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: file_open.
 * Description  : This function creates a new file or opens an existing file, then closes it.
 * Arguments    : None.
 * Return Value : LFS_ERR_OK                Created or opened successfully.
 *                Any other error codes     Failed to create or open.
 **********************************************************************************************************************/
static int32_t file_open(void)
{
    int32_t lfs_err = LFS_ERR_OK;
    struct lfs_info file_info;
    lfs_file_t file;
#if defined (LFS_NO_MALLOC)
    struct lfs_file_config file_cfg = {.buffer = g_rm_littlefs_lfs_cfg.prog_buffer};
#endif /* LFS_NO_MALLOC */

    /* Clear the information structure */
    memset(&file_info, RESET_VALUE, sizeof(file_info));

    printf("\r\n\r\nCreate a new file...");

    /* Check if the file exists and open it with the read and write flags */
#if defined (LFS_NO_MALLOC)
    lfs_err = lfs_file_opencfg(&g_rm_littlefs_lfs, &file, s_file_name, LFS_O_RDWR, &file_cfg);
#else
    lfs_err = lfs_file_open(&g_rm_littlefs_lfs, &file, s_file_name, LFS_O_RDWR);
#endif /* LFS_NO_MALLOC */
    if (LFS_ERR_NOENT == lfs_err)
    {
        /* The file does not exist, create a new file with the read and write flags */
#if defined (LFS_NO_MALLOC)
        lfs_err = lfs_file_opencfg(&g_rm_littlefs_lfs, &file, s_file_name, LFS_O_CREAT | LFS_O_RDWR, &file_cfg);
#else
        lfs_err = lfs_file_open(&g_rm_littlefs_lfs, &file, s_file_name, LFS_O_CREAT | LFS_O_RDWR);
#endif /* LFS_NO_MALLOC */
        if (LFS_ERR_OK != lfs_err)
        {
            return lfs_err;
        }

        printf("\r\nFile was created and opened successfully!");
    }
    else if (LFS_ERR_OK != lfs_err)
    {
        return lfs_err;
    }
    else
    {
        printf("\r\nFile already existed and opened successfully!");
    }

    /* Check the file */
    lfs_err = lfs_stat(&g_rm_littlefs_lfs, s_file_name, &file_info);
    if (LFS_ERR_OK != lfs_err)
    {
        (void)lfs_file_close(&g_rm_littlefs_lfs, &file);
        return lfs_err;
    }

    if (LFS_TYPE_REG == file_info.type)
    {
        printf("\r\nName of the file: %s", file_info.name);
    }

    /* Close the file */
    lfs_err = lfs_file_close(&g_rm_littlefs_lfs, &file);
    if (LFS_ERR_OK != lfs_err)
    {
        return lfs_err;
    }

    return lfs_err;
}
/***********************************************************************************************************************
 * End of function file_open
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: file_write.
 * Description  : This function writes the fixed data to the file.
 * Arguments    : None.
 * Return Value : LFS_ERR_OK                Written successfully.
 *                Any other error codes     Failed to write.
 **********************************************************************************************************************/
static int32_t file_write(void)
{
    int32_t lfs_err = LFS_ERR_OK;
    lfs_file_t file;
    lfs_ssize_t bytes_written = RESET_VALUE;
#if defined (LFS_NO_MALLOC)
    struct lfs_file_config file_cfg = {.buffer = g_rm_littlefs_lfs_cfg.prog_buffer};
#endif /* LFS_NO_MALLOC */

    printf("\r\n\r\nWrite to a file...");

    /* Open the existing file with the write only flag and clear its content */
#if defined (LFS_NO_MALLOC)
    lfs_err = lfs_file_opencfg(&g_rm_littlefs_lfs, &file, s_file_name, LFS_O_WRONLY | LFS_O_TRUNC, &file_cfg);
#else
    lfs_err = lfs_file_open(&g_rm_littlefs_lfs, &file, s_file_name, LFS_O_WRONLY | LFS_O_TRUNC);
#endif /* LFS_NO_MALLOC */
    if (LFS_ERR_NOENT == lfs_err)
    {
        printf("\r\nFile does not exist!");

        return LFS_ERR_OK;
    }
    else if (LFS_ERR_OK != lfs_err)
    {
        return lfs_err;
    }
    else
    {
        /* The file is opened */
    }

    /* Create the fixed buffer */
    create_fixed_buffer();

    /* Write the fixed buffer to the opened file */
    bytes_written = lfs_file_write(&g_rm_littlefs_lfs, &file, s_write_data, WRITE_BUFFER_SIZE);

    /* Close the file */
    lfs_err = lfs_file_close(&g_rm_littlefs_lfs, &file);
    if (LFS_ERR_OK != lfs_err)
    {
        return lfs_err;
    }

    if (RESET_VALUE > bytes_written)
    {
        return bytes_written;
    }

    printf("\r\nNumber of bytes were written: %d byte", (int) bytes_written);
    printf("\r\nWrote to the file successfully!");

    return lfs_err;
}
/***********************************************************************************************************************
 * End of function file_write
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: file_read.
 * Description  : This function reads the file from the beginning, compares the read data with the written data and
 *                displays the first 1 KB of the content.
 * Arguments    : None.
 * Return Value : LFS_ERR_OK                Read successfully.
 *                Any other error codes     Failed to read.
 **********************************************************************************************************************/
static int32_t file_read(void)
{
    int32_t lfs_err = LFS_ERR_OK;
    lfs_file_t file;
    lfs_soff_t pos = RESET_VALUE;
    lfs_ssize_t bytes_read = RESET_VALUE;
    char print_buffer[PRINT_BUFFER_SIZE + ONE_BYTE] = {NULL_CHAR};
#if defined (LFS_NO_MALLOC)
    struct lfs_file_config file_cfg = {.buffer = g_rm_littlefs_lfs_cfg.prog_buffer};
#endif /* LFS_NO_MALLOC */

    printf("\r\n\r\nRead from a file...");

    /* Reset the read data buffer */
    memset(s_read_data, RESET_VALUE, READ_BUFFER_SIZE);

    /* Open the existing file with the read only flag */
#if defined (LFS_NO_MALLOC)
    lfs_err = lfs_file_opencfg(&g_rm_littlefs_lfs, &file, s_file_name, LFS_O_RDONLY, &file_cfg);
#else
    lfs_err = lfs_file_open(&g_rm_littlefs_lfs, &file, s_file_name, LFS_O_RDONLY);
#endif /* LFS_NO_MALLOC */
    if (LFS_ERR_NOENT == lfs_err)
    {
        printf("\r\nFile does not exist!");

        return LFS_ERR_OK;
    }
    else if (LFS_ERR_OK != lfs_err)
    {
        return lfs_err;
    }
    else
    {
        /* The file is opened */
    }

    /* Move the file position pointer to the beginning of the file */
    pos = lfs_file_seek(&g_rm_littlefs_lfs, &file, SEEK_VALUE, LFS_SEEK_SET);
    if (RESET_VALUE > pos)
    {
        /* Close the file */
        lfs_err = lfs_file_close(&g_rm_littlefs_lfs, &file);
        if (LFS_ERR_OK != lfs_err)
        {
            return lfs_err;
        }

        return pos;
    }

    /* Read from the file */
    bytes_read = lfs_file_read(&g_rm_littlefs_lfs, &file, s_read_data, READ_BUFFER_SIZE);

    /* Close the file */
    lfs_err = lfs_file_close(&g_rm_littlefs_lfs, &file);
    if (LFS_ERR_OK != lfs_err)
    {
        return lfs_err;
    }

    if (RESET_VALUE > bytes_read)
    {
        return bytes_read;
    }
    else if (RESET_VALUE == bytes_read)
    {
        printf("\r\nFile was empty or reached the end of line!");
    }
    else
    {
        printf("\r\nNumber of bytes were read: %d byte", (int) bytes_read);

        /* Compare the read data with the written data */
        if (RESET_VALUE == memcmp(s_write_data, s_read_data, WRITE_BUFFER_SIZE))
        {
            printf("\r\nThe data matches: The write and read buffers are identical!");
        }
        else
        {
            printf("\r\nThe data mismatches: The write and read buffers are different!!!");
        }

        /* Get and print the first 1 KB of the file content */
        memcpy(print_buffer, s_read_data, PRINT_BUFFER_SIZE);
        printf("\r\nThe content of the first 1 KB of the file:\r\n%s", print_buffer);

        printf("\r\nRead from the file successfully!");
    }

    return lfs_err;
}
/***********************************************************************************************************************
 * End of function file_read
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: file_delete.
 * Description  : This function deletes the file.
 * Arguments    : None.
 * Return Value : LFS_ERR_OK                Deleted successfully.
 *                Any other error codes     Failed to delete.
 **********************************************************************************************************************/
static int32_t file_delete(void)
{
    int32_t lfs_err = LFS_ERR_OK;
    struct lfs_info file_info;

    /* Clear the information structure */
    memset(&file_info, RESET_VALUE, sizeof(file_info));

    printf("\r\n\r\nDelete a file...");

    /* Delete the file */
    lfs_err = lfs_remove(&g_rm_littlefs_lfs, s_file_name);
    if (LFS_ERR_NOENT == lfs_err)
    {
        printf("\r\nFile does not exist!");
        lfs_err = LFS_ERR_OK;
    }
    else if (LFS_ERR_OK != lfs_err)
    {
        return lfs_err;
    }
    else
    {
        /* Check the file after deleting */
        lfs_err = lfs_stat(&g_rm_littlefs_lfs, s_file_name, &file_info);
        if (LFS_ERR_NOENT == lfs_err)
        {
            printf("\r\nFile deleted successfully!");
            lfs_err = LFS_ERR_OK;
        }
        else if (LFS_ERR_OK != lfs_err)
        {
            return lfs_err;
        }
        else
        {
            /* The file still exists */
        }
    }

    return lfs_err;
}
/***********************************************************************************************************************
 * End of function file_delete
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: create_fixed_buffer.
 * Description  : This function creates the fixed data buffer.
 * Arguments    : None.
 * Return Value : None.
 **********************************************************************************************************************/
static void create_fixed_buffer(void)
{
    char * p_data = s_write_data;

    /* Clean the write buffer */
    memset(p_data, NULL_CHAR, WRITE_BUFFER_SIZE);

    /* Create the fixed buffer */
    for (uint16_t i = 0; i < WRITE_BUFFER_SIZE / WRITE_LINE_SIZE; i++)
    {
        strncpy(p_data, WRITE_LINE_TEXT, WRITE_LINE_SIZE);
        p_data += WRITE_LINE_SIZE;
    }
}
/***********************************************************************************************************************
 * End of function create_fixed_buffer
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: get_user_input.
 * Description  : This function gets the user input from the terminal and converts it to a number.
 * Arguments    : None.
 * Return Value : input_value               The number entered by the user, or an invalid number if the input is not
 *                                          a number.
 **********************************************************************************************************************/
static uint32_t get_user_input(void)
{
    uint32_t input_value = RESET_VALUE;
    char input_buf[USER_INPUT_BUFFER_SIZE] = {NULL_CHAR};

    /* Read a line of user input from the terminal */
    user_input(input_buf, (int) sizeof(input_buf));

    /* Convert the input to a number */
    input_value = (uint32_t) atoi(input_buf);

    return input_value;
}
/***********************************************************************************************************************
 * End of function get_user_input
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: handle_user_request.
 * Description  : This function gets the user input, handles the selection in the current menu, and moves to
 *                another menu if requested.
 * Arguments    : None.
 * Return Value : user_request              The operation requested by the user, or REQUEST_NONE if there is no operation
 *                                          to perform.
 **********************************************************************************************************************/
static request_event_t handle_user_request(void)
{
    uint32_t input_value = RESET_VALUE;
    request_event_t user_request = REQUEST_NONE;

    /* Get user input */
    input_value = get_user_input();

    /* Handle to get user request */
    switch (s_menu)
    {
        case MENU_MAIN:
        {
            switch (input_value)
            {
                case SELECT_FLASH_OPERATION:
                {
                    s_menu = MENU_FLASH;
                    break;
                }

                case SELECT_DIR_OPERATION:
                {
                    s_menu = MENU_DIR;
                    break;
                }

                case SELECT_FILE_OPERATION:
                {
                    s_menu = MENU_FILE;
                    break;
                }

                default:
                {
                    printf("\r\nInvalid input. Please provide input from below option");
                    break;
                }
            }
            break;
        }

        case MENU_FLASH:
        {
            switch (input_value)
            {
                case SELECT_ERASE_ENTIRE_FLASH:
                {
                    user_request = REQUEST_ERASE_ENTIRE_QSPI;
                    break;
                }

                case SELECT_ERASE_32KB_FLASH:
                {
                    user_request = REQUEST_ERASE_32KB_QSPI;
                    break;
                }

                case SELECT_FORMAT_FILE_SYSTEM:
                {
                    user_request = REQUEST_FILE_SYSTEM_FORMAT;
                    break;
                }

                case SELECT_FLASH_GO_BACK:
                {
                    /* Add one more blank line before returning to the main menu */
                    printf("\r\n");
                    s_menu = MENU_MAIN;
                    break;
                }

                default:
                {
                    printf("\r\nInvalid input. Please provide input from below option");
                    break;
                }
            }
            break;
        }

        case MENU_DIR:
        {
            switch (input_value)
            {
                case SELECT_CREATE_DIR:
                {
                    user_request = REQUEST_DIR_CREATE;
                    break;
                }

                case SELECT_GET_DIR_PROPERTY:
                {
                    user_request = REQUEST_DIR_PROPERTY;
                    break;
                }

                case SELECT_DELETE_DIR:
                {
                    user_request = REQUEST_DIR_DELETE;
                    break;
                }

                case SELECT_DIR_GO_BACK:
                {
                    /* Add one more blank line before returning to the main menu */
                    printf("\r\n");
                    s_menu = MENU_MAIN;
                    break;
                }

                default:
                {
                    printf("\r\nInvalid input. Please provide input from below option");
                    break;
                }
            }
            break;
        }

        case MENU_FILE:
        {
            switch (input_value)
            {
                case SELECT_OPEN_FILE:
                {
                    user_request = REQUEST_FILE_OPEN;
                    break;
                }

                case SELECT_WRITE_FILE:
                {
                    user_request = REQUEST_FILE_WRITE;
                    break;
                }

                case SELECT_READ_FILE:
                {
                    user_request = REQUEST_FILE_READ;
                    break;
                }

                case SELECT_DELETE_FILE:
                {
                    user_request = REQUEST_FILE_DELETE;
                    break;
                }

                case SELECT_FILE_GO_BACK:
                {
                    /* Add one more blank line before returning to the main menu */
                    printf("\r\n");
                    s_menu = MENU_MAIN;
                    break;
                }

                default:
                {
                    printf("\r\nInvalid input. Please provide input from below option");
                    break;
                }
            }
            break;
        }

        default:
        {
            printf("\r\nInvalid input. Please provide input from below option");
            break;
        }
    }

    return user_request;
}
/***********************************************************************************************************************
 * End of function handle_user_request
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: user_input.
 * Description  : This function reads a line of user input from stdin and removes trailing newline characters.
 * Arguments    : p_buf                     Pointer to the buffer where the input string is stored.
 *                len                       Maximum number of characters to read (buffer size).
 * Return Value : None.
 **********************************************************************************************************************/
static void user_input(char * p_buf, int len)
{
    fgets(p_buf, len, stdin);
    p_buf[strcspn(p_buf, "\r\n")] = NULL_CHAR;
}
/***********************************************************************************************************************
 * End of function user_input
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: handle_error.
 * Description  : This function handles an error by printing error message and code, de-initializing the related
 *                modules, and entering a trap state.
 * Arguments    : err                       The error code to be checked, no action is taken if it is zero.
 *                p_err_str                 Pointer to the error message to be printed.
 * Return Value : None.
 **********************************************************************************************************************/
static void handle_error(fsp_err_t err, const char * p_err_str)
{
    if (FSP_SUCCESS != err)
    {
        printf("\r\n[ERR] %s", p_err_str);
        printf("\r\nReturned Error Code: 0x%x", (unsigned int) err);
        uart_console_flush();
        littlefs_qspi_deinit();
        __BKPT(0);
    }
}
/***********************************************************************************************************************
 * End of function handle_error
 **********************************************************************************************************************/
