/***********************************************************************************************************************
 * File Name    : usb_hmsc_baremetal_example_app.c
 * Description  : Example application layer for the USB HMSC Baremetal EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - hal_entry.c calls a single function: usb_hmsc_baremetal_example_app_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usb_hmsc_baremetal_ep.h"
#include "usb_hmsc_baremetal_example_app.h"
#include "console/uart_console.h"

/* Private variables */
static FF_Disk_t s_disk;
static rm_freertos_plus_fat_device_t s_device =
{
    .sector_count = RESET_VALUE,
    .sector_size_bytes = RESET_VALUE,
};
static usb_status_t s_usb_event = USB_STATUS_POWERED;
static usb_event_info_t s_event_info;
static uint8_t s_write_buffer[BUFFER_SIZE_BYTES] BSP_ALIGN_VARIABLE(4);
static uint8_t s_read_buffer[BUFFER_SIZE_BYTES];

/* Private functions */
static void usb_process_operation(state_t * p_usb_state, bool * p_is_usb_ejected);
static void usb_media_mount(void);
static void usb_write_operation(void);
static void usb_read_operation(void);
static void usb_format_device(void);
static void usb_safely_eject(void);
static void list_files(void);
static void user_input(char * buf, int len);
static void handle_error(fsp_err_t err, const char * err_str);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the USB HMSC Baremetal example application.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void usb_hmsc_baremetal_example_app_run(void)
{
    fsp_err_t err = FSP_SUCCESS;
    fsp_pack_version_t version = {RESET_VALUE};
    state_t usb_state = STATE_DETACH;
    bool is_usb_ejected = false;

    uint32_t status = uart_console_init();
    if (FSP_SUCCESS != status)
    {
        return;     /* UART failed to open — cannot print anything */
    }

    /* Get FSP version information */
    R_FSP_VersionGet(&version);

    /* Print the EP banner and information on the terminal */
    printf(BANNER_INFO, EP_VERSION, version.version_id_b.major, version.version_id_b.minor, version.version_id_b.patch);
    printf(EP_INFO);

    /* Fill the write buffer, to be written in a file, with known data */
    for (uint16_t i = 0; i < BUFFER_SIZE_BYTES; i++)
    {
        s_write_buffer[i] = (uint8_t)i;
    }

    /* Open media driver */
    err = media_init();
    handle_error(err, "media_init failed");
    printf("\r\nMedia initialized successfully");

    while (true)
    {
        /* Poll USB event */
        err = usb_get_event(&s_event_info, &s_usb_event);
        handle_error(err, "usb_get_event failed");

        /* Process USB events */
        switch (s_usb_event)
        {
            case USB_STATUS_CONFIGURED:
            {
                /* Mount and configure the USB */
                usb_media_mount();
                printf("\r\nUSB media mounted successfully");

                usb_state = STATE_USB_CONFIGURED;
                is_usb_ejected = false;
                break;
            }

            case USB_STATUS_DETACH:
            {
                err = disk_deinit(&s_disk);
                handle_error(err, "disk_deinit failed");

                usb_state = STATE_DETACH;
                is_usb_ejected = true;
                printf("\r\nUSB device removed");
                break;
            }

            default:
            {
                /* Do nothing */
                break;
            }
        }

        /* Process the USB operations based on user inputs */
        usb_process_operation(&usb_state, &is_usb_ejected);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function performs USB operations.
 * @param[in] p_usb_state               Pointer to the current application state.
 * @param[in] p_is_usb_ejected          Pointer to the USB ejected status flag.
 * @retval    None.
 **********************************************************************************************************************/
static void usb_process_operation(state_t * p_usb_state, bool * p_is_usb_ejected)
{
    /* Check the state and perform action accordingly */
    switch (*p_usb_state)
    {
        case STATE_USB_CONFIGURED:
        {
            /* Print EP menu */
            printf(EP_MENU);

            while (true)
            {
                /* Get the user input */
                if (uart_console_has_char())
                {
                    char input_buf[BUFFER_SIZE] = {RESET_VALUE};
                    user_input(input_buf, (int)sizeof(input_buf));
                    state_t current_state = (state_t)atoi(input_buf);

                    if ((STATE_DATA_WRITE > current_state) || (STATE_RECONFIGURE < current_state))
                    {
                        printf("\r\nInvalid input!");
                    }
                    else
                    {
                        *p_usb_state = current_state;
                    }
                    break;
                }
            }
            break;
        }

        case STATE_DATA_WRITE:
        {
            if (false == *p_is_usb_ejected)
            {
                usb_write_operation();
                list_files();
                *p_usb_state = STATE_USB_CONFIGURED;
            }
            else
            {
                printf("\r\nInsert the USB drive to perform operations");
                *p_usb_state = STATE_USB_CONFIGURED;
            }
            break;
        }

        case STATE_FILE_READ:
        {
            if (false == *p_is_usb_ejected)
            {
                usb_read_operation();
                *p_usb_state = STATE_USB_CONFIGURED;
            }
            else
            {
                printf("\r\nInsert the USB drive to perform operations");
                *p_usb_state = STATE_USB_CONFIGURED;
            }
            break;
        }

        case STATE_FORMAT:
        {
            if (false == *p_is_usb_ejected)
            {
                printf("\r\nFormatting USB drive...");
                usb_format_device();
                *p_usb_state = STATE_USB_CONFIGURED;
            }
            else
            {
                printf("\r\nInsert the USB drive to perform operations");
                *p_usb_state = STATE_USB_CONFIGURED;
            }
            break;
        }

        case STATE_REMOVE:
        {
            if (false == *p_is_usb_ejected)
            {
                printf("\r\nEjecting USB device...");
                usb_safely_eject();

                printf("\r\nUSB device can be safely removed now");
                *p_usb_state = STATE_USB_CONFIGURED;
                *p_is_usb_ejected = true;
            }
            else
            {
                printf("\r\nUSB device not found");
                *p_usb_state = STATE_USB_CONFIGURED;
            }
            break;
        }

        case STATE_RECONFIGURE:
        {
            if (true == *p_is_usb_ejected)
            {
                fsp_err_t err = FSP_SUCCESS;

                /* Open media driver */
                err = media_init();
                handle_error(err, "media_init failed");
                printf("\r\nMedia initialized successfully");

                /* Set state to default to receive the USB event */
                *p_is_usb_ejected = false;
                *p_usb_state = STATE_DETACH;
            }
            else
            {
                printf("\r\nUSB device is already inserted");
                *p_usb_state = STATE_USB_CONFIGURED;
            }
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
 * @brief     This function initializes and mounts the USB media and disk.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void usb_media_mount(void)
{
    fsp_err_t err = FSP_SUCCESS;
    FF_Error_t ff_err = FF_ERR_NONE;
    BaseType_t status;
    rm_block_media_usb_instance_ctrl_t * p_instance_ctrl;

    p_instance_ctrl = (rm_block_media_usb_instance_ctrl_t *)s_event_info.p_context;
    p_instance_ctrl->device_address = s_event_info.device_address;

    /* Initialize the media and the disk */
    err = media_device_init(&s_device);
    handle_error(err, "media_device_init failed");

    /* Initialize one disk for each partition used in the application */
    err = disk_init(&s_disk);
    handle_error(err, "disk_init failed");

    /* Mount each disk. This assumes the disk is already partitioned and formatted */
    ff_err = FF_Mount(&s_disk, PARTITION_NUMBER);
    if (FF_ERR_NONE != ff_err)
    {
        printf("\r\n[ERR] FF_Mount API failed. Error code: %ld", (long)ff_err);
        handle_error(FSP_ERR_ABORTED, "Failed to mount the disk");
    }

    /* Add the disk to the file system */
    status = FF_FS_Add(FILE_ENTRY, &s_disk);
    if (pdPASS != status)
    {
        handle_error(FSP_ERR_ABORTED, "Failed to add the disk to the file system");
    }
}

/*******************************************************************************************************************//**
 * @brief     This function opens and writes known data to the file.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void usb_write_operation(void)
{
    FF_Error_t ff_err = FF_ERR_NONE;
    size_t items_written = RESET_VALUE;
    FF_FILE * px_sourcefile = NULL;

    /* Open a source file for writing */
    printf("\r\nOpening %s to write", FILE_NAME);

    px_sourcefile = ff_fopen((const char *)FILE_NAME, WRITE_MODE);
    if (NULL == px_sourcefile)
    {
        handle_error(FSP_ERR_ABORTED, "Failed to open the file");
    }
    printf("\r\nFile opened successfully");

    /* Write file data */
    printf("\r\nWriting data to file...");
    items_written = ff_fwrite(s_write_buffer, sizeof(s_write_buffer), FILE_ITEM_COUNT, px_sourcefile);
    if (FILE_ITEM_COUNT != items_written)
    {
        (void)ff_fclose(px_sourcefile);
        handle_error(FSP_ERR_WRITE_FAILED, "Failed to write to the file");
    }

    /* Close the file */
    ff_err = ff_fclose(px_sourcefile);
    if (FF_ERR_NONE != ff_err)
    {
        printf("\r\n[ERR] ff_fclose API failed. Error code: %ld", (long)ff_err);
        handle_error(FSP_ERR_ABORTED, "Failed to close the file");
    }

    printf("\r\nWrite operation completed");
}

/*******************************************************************************************************************//**
 * @brief     This function opens and reads data from the file.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void usb_read_operation(void)
{
    FF_Error_t ff_err = FF_ERR_NONE;
    size_t items_read = RESET_VALUE;
    FF_FILE * px_sourcefile = NULL;

    /* Open a source file for reading */
    printf("\r\nOpening %s to read", FILE_NAME);
    px_sourcefile = ff_fopen((const char *)FILE_NAME, READ_MODE);
    if (NULL != px_sourcefile)
    {
        memset(s_read_buffer, RESET_VALUE, sizeof(s_read_buffer));

        /* Read file data */
        printf("\r\nReading data from file...");
        items_read = ff_fread(s_read_buffer, sizeof(s_read_buffer), FILE_ITEM_COUNT, px_sourcefile);
        if (FILE_ITEM_COUNT != items_read)
        {
            (void)ff_fclose(px_sourcefile);
            handle_error(FSP_ERR_INVALID_DATA, "Failed to read from the file");
        }

        /* Close the file */
        ff_err = ff_fclose(px_sourcefile);
        if (FF_ERR_NONE != ff_err)
        {
            printf("\r\n[ERR] ff_fclose API failed. Error code: %ld", (long)ff_err);
            handle_error(FSP_ERR_ABORTED, "Failed to close the file");
        }

        printf("\r\nRead operation completed");

        if (0 == memcmp(s_read_buffer, s_write_buffer, sizeof(s_read_buffer)))
        {
            printf("\r\nRead and write buffers match");
        }
        else
        {
            printf("\r\nRead and write buffers do not match");
        }
    }
    else
    {
        printf("\r\nFile %s not found", FILE_NAME);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function formats the USB device.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void usb_format_device(void)
{
    /* Format time varies depending on USB device capacity */
    FF_Error_t ff_err = FF_Format(&s_disk, s_disk.xStatus.bPartitionNumber, pdFALSE, pdFALSE);
    if (FF_ERR_NONE != ff_err)
    {
        printf("\r\n[ERR] FF_Format API failed. Error code: %ld", (long)ff_err);
        handle_error(FSP_ERR_ABORTED, "Failed to format the USB device");
    }
    printf("\r\nUSB device formatted successfully");
}

/*******************************************************************************************************************//**
 * @brief     This function de-initializes and safely ejects the USB device.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void usb_safely_eject(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* De-initialize disk structure */
    err = disk_deinit(&s_disk);
    handle_error(err, "disk_deinit failed");

    /* De-initialize the media */
    err = media_deinit();
    handle_error(err, "media_deinit failed");
}

/*******************************************************************************************************************//**
 * @brief     This function lists all current files.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void list_files(void)
{
    /* List all the existing files */
    FF_FindData_t find_struct;

    /* Clear FF_FindData_t to 0 */
    memset(&find_struct, 0x00, sizeof(FF_FindData_t));

    /* Find the first file in CWD */
    if (RESET_VALUE == ff_findfirst((const char *)FILE_ENTRY, &find_struct))
    {
        printf("\r\nList of existing files:");
        do
        {
            if (RESET_VALUE != (find_struct.ucAttributes & FF_FAT_ATTR_DIR))
            {
                /* Do nothing */
            }
            else
            {
                printf("\r\n  %s%s", FILE_ENTRY, find_struct.pcFileName);
            }
        }
        while (RESET_VALUE == ff_findnext(&find_struct));
    }
}

/*******************************************************************************************************************//**
 * @brief          This function reads a line of user input from stdin and removes trailing newline characters.
 * @param[in, out] buf                  Pointer to buffer where the input string is stored.
 * @param[in]      len                  Maximum number of characters to read (buffer size).
 * @retval         None.
 **********************************************************************************************************************/
static void user_input(char * buf, int len)
{
    fgets(buf, len, stdin);
    buf[strcspn(buf, "\r\n")] = '\0';
}

/*******************************************************************************************************************//**
 * @brief     This function handles an error by printing error message and code, de-initializing the related modules,
 *            and entering a trap state.
 * @param[in] err                       Error code.
 * @param[in] err_str                   Error message.
 * @retval    None.
 **********************************************************************************************************************/
static void handle_error(fsp_err_t err, const char * err_str)
{
    if (FSP_SUCCESS != err)
    {
        printf("\r\n[ERR] %s", err_str);
        printf("\r\nReturned Error Code: 0x%x", (unsigned int)err);
        uart_console_flush();
        (void)disk_deinit(&s_disk);
        (void)media_deinit();
        __BKPT(0);
    }
}
