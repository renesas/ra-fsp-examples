/***********************************************************************************************************************
 * File Name    : usbx_hmsc_example_app.c
 * Description  : Example application layer for the USBX HMSC EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - usbx_hmsc_thread_entry.c calls a single function: usbx_hmsc_example_app_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "usbx_hmsc_ep.h"
#include "usbx_hmsc_example_app.h"

/* Private variables */
static uint8_t s_read_buf[FILE_DATA_SIZE] = {RESET_VALUE};
static uint8_t s_write_buf[FILE_DATA_SIZE] = {RESET_VALUE};
static CHAR s_file_name[FILE_NAME_SIZE] = "usbx_hmsc.txt";
static uint8_t s_ux_pool_memory[MEMPOOL_SIZE] BSP_ALIGN_VARIABLE(8);
static FX_FILE s_file;
static FX_MEDIA * sp_media = UX_NULL;
static ULONG s_actual_flags = RESET_VALUE;
static time_format_t s_set_time =
{
    .month = RESET_VALUE,
    .date = RESET_VALUE,
    .year = RESET_VALUE,
    .hour = RESET_VALUE,
    .min = RESET_VALUE,
    .sec = RESET_VALUE
};
static bool s_usbx_system_initialized = false;
static bool s_usbx_host_stack_initialized = false;
static bool s_usb_opened = false;
static bool s_media_opened = false;
static bool s_file_written = false;

/* Private functions */
static UINT apl_change_function(ULONG event, UX_HOST_CLASS * host_class, VOID * instance);
static UINT usbx_hmsc_operation(UINT read_data);
static UINT file_directory_create(void);
static UINT file_write(void);
static UINT file_read(void);
static UINT directory_display(void);
static UINT safe_eject(void);
static void assign_month_value(time_format_t * time, char * read_buffer);
static void time_stamping(void);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the USBX HMSC example application.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void usbx_hmsc_example_app_run(void)
{
    fsp_err_t err = FSP_SUCCESS;
    UINT status = UX_SUCCESS;
    UINT read_data = RESET_VALUE;
    char input_buff[TERM_IP_MAX_SIZE] = {NULL_CHAR};

    /* Initialize the Terminal Thread */
    term_thread_init_check();

    /* Print EP and banner info */
    term_print_data(TERM_OP_MSG_BANNER, RESET_VALUE, NULL);

    /* Initialize the FileX system */
    fx_system_initialize();

    /* Initialize the USBX system */
    status = ux_system_initialize((CHAR *)s_ux_pool_memory, MEMPOOL_SIZE, UX_NULL, RESET_VALUE);
    if (UX_SUCCESS != status)
    {
        PRINT_ERR_STR("ux_system_initialize API failed");
        ERROR_TRAP(status);
        return;
    }
    s_usbx_system_initialized = true;
    PRINT_INFO_STR("USBX system initialized successfully");

    /* Initialize the USBX host stack */
    status = ux_host_stack_initialize(apl_change_function);
    if (UX_SUCCESS != status)
    {
        PRINT_ERR_STR("ux_host_stack_initialize API failed");
        ERROR_TRAP(status);
        return;
    }
    s_usbx_host_stack_initialized = true;
    PRINT_INFO_STR("USBX host stack initialized successfully");

    /* Open USB driver */
    err = usb_init();
    if (FSP_SUCCESS != err)
    {
        PRINT_ERR_STR("usb_init failed");
        ERROR_TRAP(err);
        return;
    }
    s_usb_opened = true;
    PRINT_INFO_STR("USB driver opened successfully");

    /* Extract the compiler date and time for FileX timestamps */
    time_stamping();

    PRINT_INFO_STR("Date and time is set for FileX as per compiler date and time values");
    PRINT_INFO_STR("Insert the USB flash drive...");

    /* Wait until device inserted */
    tx_event_flags_get(&g_usb_plug_events, EVENT_USB_PLUG_IN, TX_AND_CLEAR, &s_actual_flags, TX_WAIT_FOREVER);
    if (EVENT_USB_PLUG_IN == s_actual_flags)
    {
        PRINT_INFO_STR("USB flash drive is inserted");
    }

    /* Reset the event flag */
    s_actual_flags = RESET_VALUE;

    /* Print the main menu */
    term_print_data(TERM_OP_MSG_MENU, RESET_VALUE, NULL);

    while (true)
    {
        s_actual_flags = RESET_VALUE;

        /* Check if USB is plugged out */
        tx_event_flags_get(&g_usb_plug_events, EVENT_USB_PLUG_OUT, TX_AND_CLEAR, &s_actual_flags, TX_NO_WAIT);
        if (EVENT_USB_PLUG_OUT == s_actual_flags)
        {
            PRINT_INFO_STR("Connect USB flash drive...");
            s_actual_flags = RESET_VALUE;

            /* Wait until device inserted */
            status = tx_event_flags_get(&g_usb_plug_events, EVENT_USB_PLUG_IN, TX_AND_CLEAR, &s_actual_flags,
                                        TX_WAIT_FOREVER);
            if (TX_SUCCESS != status)
            {
                PRINT_ERR_STR("tx_event_flags_get API failed");
                ERROR_TRAP(status);
                return;
            }

            if (EVENT_USB_PLUG_IN == s_actual_flags)
            {
                PRINT_INFO_STR("USB flash drive is inserted");

                /* Print the main menu */
                term_print_data(TERM_OP_MSG_MENU, RESET_VALUE, NULL);
            }
        }

        /* Below section of code (handling and processing user input) will execute when USB flash drive is inserted */
        else
        {
            /* Wait for user input */
            status = term_ip_get(input_buff, sizeof(input_buff));
            if (TX_SUCCESS == status)
            {
                /* Conversion from input string to integer value */
                read_data = (UINT)atoi(input_buff);

                /* Perform file operation using USBX HMSC */
                status = usbx_hmsc_operation(read_data);
                if (FX_SUCCESS != status)
                {
                    if (FX_MEDIA_NOT_OPEN == status)
                    {
                        PRINT_ERR_STR("USB flash drive is plugged out please insert the USB flash drive");
                    }
                    else
                    {
                        PRINT_ERR_STR("usbx_hmsc_operation failed");
                        ERROR_TRAP(status);
                    }
                }
            }
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     This function un-initializes the USB module, USBX Host stack, and USBX system.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void usbx_hmsc_uninit(void)
{
    fsp_err_t err = FSP_SUCCESS;
    UINT status = UX_SUCCESS;

    /* Close FileX media */
    if (s_media_opened && (UX_NULL != sp_media))
    {
        status = fx_media_close(sp_media);
        if (FX_SUCCESS == status)
        {
            s_media_opened = false;
        }
    }

    if (s_usb_opened)
    {
        err = usb_uninit();
        if ((FSP_SUCCESS == err) || (FSP_ERR_USB_NOT_OPEN == err))
        {
            s_usb_opened = false;
        }
    }

    if (s_usbx_host_stack_initialized)
    {
        status = ux_host_stack_uninitialize();
        if (UX_SUCCESS == status)
        {
            s_usbx_host_stack_initialized = false;
        }
    }

    if (s_usbx_system_initialized)
    {
        status = ux_system_uninitialize();
        if (UX_SUCCESS == status)
        {
            s_usbx_system_initialized = false;
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     This function checks the USB device status and notifies to perform operation.
 * @param[in] event                     Updates USB events on attaching and detaching device.
 * @param[in] host_class                Pointer to the host class device structure.
 * @param[in] instance                  Pointer to the USBX host class instance.
 * @retval    UX_SUCCESS                Operated successfully.
 * @retval    Any other error codes     Failed to check.
 **********************************************************************************************************************/
static UINT apl_change_function(ULONG event, UX_HOST_CLASS * host_class, VOID * instance)
{
    UINT status = UX_SUCCESS;
    UX_HOST_CLASS * class;
    UX_HOST_CLASS_STORAGE * storage;
    UX_HOST_CLASS_STORAGE_MEDIA * storage_media;
    FSP_PARAMETER_NOT_USED((void)instance);

    /* Check the class container if it is for a USBX Host Mass Storage class */
    if (UX_SUCCESS ==
        _ux_utility_memory_compare(_ux_system_host_class_storage_name, host_class,
                                   _ux_utility_string_length_get(_ux_system_host_class_storage_name)))
    {
        /* Check if there is a device insertion */
        if (UX_FSP_DEVICE_INSERTION == event)
        {
            status = ux_host_stack_class_get(_ux_system_host_class_storage_name, &class);
            if (UX_SUCCESS != status)
            {
                return status;
            }

            status = ux_host_stack_class_instance_get(class, 0, (void **)&storage);
            if (UX_SUCCESS != status)
            {
                return status;
            }
            if (UX_HOST_CLASS_INSTANCE_LIVE != storage->ux_host_class_storage_state)
            {
                return UX_ERROR;
            }

            storage_media = class->ux_host_class_media;
            sp_media = &storage_media->ux_host_class_storage_media;
            s_media_opened = true;
            tx_event_flags_set(&g_usb_plug_events, EVENT_USB_PLUG_IN, TX_OR);
        }

        /* Check if there is a device removal */
        else if (UX_FSP_DEVICE_REMOVAL == event)
        {
            sp_media = UX_NULL;
            s_media_opened = false;
            s_file_written = false;
            tx_event_flags_set(&g_usb_plug_events, EVENT_USB_PLUG_OUT, TX_OR);
        }
        else
        {
            /* Do nothing */
        }
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function initiates the USB operation by calling respective functions.
 * @param[in] read_data                 Converted user input.
 * @retval    FX_SUCCESS                Operated successfully.
 * @retval    Any other error codes     Failed to operate.
 **********************************************************************************************************************/
static UINT usbx_hmsc_operation(UINT read_data)
{
    UINT status = RESET_VALUE;

    /* Perform USBX HMSC operation based on user input */
    switch (read_data)
    {
        case CREATE:
        {
            /* Create directory and file */
            status = file_directory_create();
            if (FX_SUCCESS != status)
            {
                PRINT_ERR_STR("file_directory_create failed");
                return status;
            }
            break;
        }

        case WRITE:
        {
            /* Write to the created file */
            status = file_write();
            if (FX_SUCCESS != status)
            {
                PRINT_ERR_STR("file_write failed");
                return status;
            }
            break;
        }

        case READ:
        {
            /* Read data from the created file */
            status = file_read();
            if (FX_SUCCESS != status)
            {
                PRINT_ERR_STR("file_read failed");
                return status;
            }
            break;
        }

        case DISPLAY:
        {
            /* Display the directory details */
            status = directory_display();
            if (FX_SUCCESS != status)
            {
                PRINT_ERR_STR("directory_display failed");
                return status;
            }
            break;
        }

        case EJECT:
        {
            /* To safely eject the USB device */
            status = safe_eject();
            if (FX_SUCCESS != status)
            {
                PRINT_ERR_STR("safe_eject failed");
                return status;
            }
            break;
        }

        default:
        {
            PRINT_INFO_STR("Invalid input");
            break;
        }
    }

    /* Print the main menu if the USB flash drive is inserted */
    if (EVENT_USB_PLUG_OUT != s_actual_flags)
    {
        /* Print the main menu */
         term_print_data(TERM_OP_MSG_MENU, RESET_VALUE, NULL);
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function performs FileX directory and file creation operation.
 * @param[in] None.
 * @retval    FX_SUCCESS                Operated successfully.
 * @retval    FX_NO_MORE_SPACE          Failed to operate.
 **********************************************************************************************************************/
static UINT file_directory_create(void)
{
    UINT status = FX_SUCCESS;
    CHAR volume[VOLUME_NAME_SIZE] = {RESET_VALUE};
    ULONG64 available_space = RESET_VALUE;

    tx_event_flags_get(&g_usb_plug_events, EVENT_USB_PLUG_OUT, TX_AND_CLEAR, &s_actual_flags, TX_NO_WAIT);
    if (EVENT_USB_PLUG_OUT == s_actual_flags)
    {
        PRINT_INFO_STR("USB flash drive is removed. Please insert USB flash drive to proceed");
    }
    else
    {
        /* Check for available media space */
        status = fx_media_extended_space_available(sp_media, &available_space);
        if (FX_SUCCESS != status)
        {
            PRINT_ERR_STR("Media space check failed");
            return status;
        }

        term_print_data(TERM_OP_MSG_MEDIA_SPACE, sizeof(available_space), &available_space);

        if (DIR_SPACE_REQUIRED <= available_space)
        {
            PRINT_INFO_STR("Required space for directory creation is available");
        }
        else
        {
            PRINT_ERR_STR("Required space for directory creation is not available");
            return FX_NO_MORE_SPACE;
        }
        available_space = RESET_VALUE;

        /* Check for media volume name */
        status = fx_media_volume_get(sp_media, volume, FX_DIRECTORY_SECTOR);
        if (FX_SUCCESS != status)
        {
            PRINT_ERR_STR("fx_media_volume_get API failed");
            return status;
        }

        PRINT_INFO_STR("Media volume retrieved successfully");

        /* Create file directory */
        status = fx_directory_create(sp_media, "filex_dir");
        if (FX_ALREADY_CREATED == status)
        {
            PRINT_INFO_STR("Directory already exists on disk");
        }
        else if (FX_SUCCESS != status)
        {
            PRINT_ERR_STR("fx_directory_create failed");
            return status;
        }
        else
        {
            PRINT_INFO_STR("Directory created successfully");
        }

        /* Set default directory */
        status = fx_directory_default_set(sp_media, "filex_dir");
        if (FX_SUCCESS != status)
        {
            PRINT_ERR_STR("fx_directory_default_set failed");
            return status;
        }

        /* Create a new file */
        status = fx_file_create(sp_media, (CHAR *)&s_file_name[0]);
        if (FX_ALREADY_CREATED == status)
        {
            PRINT_INFO_STR("File already exists on disk");
            status = FX_SUCCESS;
        }
        else if (FX_SUCCESS != status)
        {
            PRINT_ERR_STR("fx_file_create failed");
            return status;
        }
        else
        {
            PRINT_INFO_STR("File created successfully");
        }
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function performs file write operation.
 * @param[in] None.
 * @retval    FX_SUCCESS                Wrote successfully.
 * @retval    Any other error codes     Failed to write.
 **********************************************************************************************************************/
static UINT file_write(void)
{
    UINT status = FX_SUCCESS;

    tx_event_flags_get(&g_usb_plug_events, EVENT_USB_PLUG_OUT, TX_AND_CLEAR, &s_actual_flags, TX_NO_WAIT);
    if (EVENT_USB_PLUG_OUT == s_actual_flags)
    {
        PRINT_INFO_STR("USB flash drive is removed. Please insert USB flash drive to proceed");
    }
    else
    {
        /* Open the file in write mode */
        status = fx_file_open(sp_media, &s_file, &s_file_name[RESET_VALUE], FX_OPEN_FOR_WRITE);
        if (FX_NOT_FOUND == status)
        {
            PRINT_INFO_STR("File not found. Select option 1 to create the file");
            return FX_SUCCESS;
        }
        else if (FX_SUCCESS != status)
        {
            PRINT_ERR_STR("fx_file_open API in write mode failed");
            return status;
        }
        else
        {
            PRINT_INFO_STR("File opened in write mode");
        }

        /* Reset file write status */
        s_file_written = false;

        /* Clear file contents */
        status = fx_file_truncate(&s_file, TRUNCATION_VALUE);
        if (FX_SUCCESS != status)
        {
            PRINT_ERR_STR("fx_file_truncate API failed");
            (void)fx_file_close(&s_file);
            return status;
        }

        /* Fill write buffer with data */
        memset(s_write_buf, 0x65, sizeof(s_write_buf));

        /* Write the fixed data to the opened file */
        status = fx_file_write(&s_file, s_write_buf, DATA_LEN);
        if (FX_SUCCESS != status)
        {
            PRINT_ERR_STR("fx_file_write failed");
            (void)fx_file_close(&s_file);
            return status;
        }

        /* Close the opened file */
        status = fx_file_close(&s_file);
        if (FX_SUCCESS != status)
        {
            PRINT_ERR_STR("fx_file_close API failed");
            return status;
        }

        /* Flush the media */
        status = fx_media_flush(sp_media);
        if (FX_SUCCESS != status)
        {
            PRINT_ERR_STR("fx_media_flush API failed");
            return status;
        }

        /* Mark file write as completed */
        s_file_written = true;

        PRINT_INFO_STR("File write operation completed successfully");
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function performs file read operation.
 * @param[in] None.
 * @retval    FX_SUCCESS                Read successfully.
 * @retval    Any other error codes     Failed to read.
 **********************************************************************************************************************/
static UINT file_read(void)
{
    UINT status = FX_SUCCESS;
    ULONG actual_length = RESET_VALUE;

    tx_event_flags_get(&g_usb_plug_events, EVENT_USB_PLUG_OUT, TX_AND_CLEAR, &s_actual_flags, TX_NO_WAIT);
    if (EVENT_USB_PLUG_OUT == s_actual_flags)
    {
        PRINT_INFO_STR("USB flash drive is removed. Please insert USB flash drive to proceed");
    }
    else
    {
        /* Open the file in read mode */
        status = fx_file_open(sp_media, &s_file, &s_file_name[RESET_VALUE], FX_OPEN_FOR_READ);
        if (FX_NOT_FOUND == status)
        {
            PRINT_INFO_STR("File not found. Select option 1 to create the file");
            return FX_SUCCESS;
        }
        else if (FX_SUCCESS != status)
        {
            PRINT_ERR_STR("fx_file_open API in read mode failed");
            return status;
        }
        else
        {
            PRINT_INFO_STR("File opened in read mode");
        }

        /* Check if data was written in the current session */
        if (!s_file_written)
        {
            PRINT_INFO_STR("Select option 2 to write data before reading");
            status = fx_file_close(&s_file);
            return status;
        }

        /* Read the file content */
        status = fx_file_read(&s_file, s_read_buf, DATA_LEN, &actual_length);
        if ((FX_SUCCESS == status) || (FX_END_OF_FILE == status))
        {
            /* Do nothing */
        }
        else
        {
            PRINT_ERR_STR("fx_file_read API failed");
            (void)fx_file_close(&s_file);
            return status;
        }

        /* Check if no data was read from the file */
        if (RESET_VALUE == actual_length)
        {
            PRINT_INFO_STR("File is empty. Select option 2 to write data");
            status = fx_file_close(&s_file);
            return status;
        }
        else
        {
            /* Compare read data with write data */
            if ((DATA_LEN == actual_length) && (RESET_VALUE == memcmp(s_read_buf, s_write_buf, DATA_LEN)))
            {
                PRINT_INFO_STR("Read and write data match");
            }
            else
            {
                PRINT_ERR_STR("Read and write data do not match");
                (void)fx_file_close(&s_file);
                return FX_INVALID_CHECKSUM;
            }
        }

        /* Close the opened file */
        status = fx_file_close(&s_file);
        if (FX_SUCCESS != status)
        {
            PRINT_ERR_STR("fx_file_close API failed");
            return status;
        }
        PRINT_INFO_STR("File read operation completed successfully");
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function displays the directory content of current directory.
 * @param[in] None.
 * @retval    FX_SUCCESS                Displayed successfully.
 * @retval    Any other error codes     Failed to display.
 **********************************************************************************************************************/
static UINT directory_display(void)
{
    UINT status = FX_SUCCESS;

    /* Variable to store file details */
    file_info_t file_info =
    {
        .directory_name = {RESET_VALUE},
        .attributes = {RESET_VALUE},
        .size = RESET_VALUE,
        .time_stamp =
        {
            .month = RESET_VALUE,
            .date = RESET_VALUE,
            .year = RESET_VALUE,
            .hour = RESET_VALUE,
            .min = RESET_VALUE,
            .sec = RESET_VALUE
        }
    };

    tx_event_flags_get(&g_usb_plug_events, EVENT_USB_PLUG_OUT, TX_AND_CLEAR, &s_actual_flags, TX_NO_WAIT);
    if (EVENT_USB_PLUG_OUT == s_actual_flags)
    {
        PRINT_INFO_STR("USB flash drive is removed. Please insert USB flash drive to proceed");
    }
    else
    {
        status = fx_directory_first_full_entry_find(sp_media, file_info.directory_name,
                                                    (UINT *)file_info.attributes, &file_info.size,
                                                    &file_info.time_stamp.year, &file_info.time_stamp.month,
                                                    &file_info.time_stamp.date, &file_info.time_stamp.hour,
                                                    &file_info.time_stamp.min, &file_info.time_stamp.sec);
        if (FX_NOT_FOUND == status)
        {
            PRINT_INFO_STR("First create the file using menu option 1, then perform file display operation");
            return FX_SUCCESS;
        }
        else if (FX_SUCCESS != status)
        {
            PRINT_ERR_STR("fx_directory_first_full_entry_find API failed");
            return status;
        }
        else
        {
            /* Do nothing */
        }

        /* Check and print the file and directory details until the last entry */
        do
        {
            /* Assign string according to attribute, describing the file */
            if (RESET_VALUE != (*(file_info.attributes) & FX_DIRECTORY))
            {
                strncpy(file_info.attributes, "directory", FILE_INFO_STR_SIZE);
            }
            else if (*(file_info.attributes) & FX_READ_ONLY)
            {
                strncpy(file_info.attributes, "read only file", FILE_INFO_STR_SIZE);
            }
            else
            {
                strncpy(file_info.attributes, "writable file", FILE_INFO_STR_SIZE);
            }

            term_print_data(TERM_OP_MSG_FILE_ENTRIES, sizeof(file_info_t), &file_info);

            /* Extract details of next entry in the current directory */
            status = fx_directory_next_full_entry_find(sp_media, file_info.directory_name,
                                                       (UINT *)file_info.attributes, &file_info.size,
                                                       &file_info.time_stamp.year, &file_info.time_stamp.month,
                                                       &file_info.time_stamp.date, &file_info.time_stamp.hour,
                                                       &file_info.time_stamp.min, &file_info.time_stamp.sec);
            if (((uint8_t)FX_SUCCESS != status) && ((uint8_t)FX_NO_MORE_ENTRIES != status))
            {
                PRINT_ERR_STR("fx_directory_next_full_entry_find API failed");
                return status;
            }
        } while (FX_NO_MORE_ENTRIES != status);

        /* Directory traversal completed successfully */
        status = FX_SUCCESS;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function closes the opened FileX media and safely ejects.
 * @param[in] None.
 * @retval    FX_SUCCESS                Operated successfully.
 * @retval    Any other error codes     Failed to operate.
 **********************************************************************************************************************/
static UINT safe_eject(void)
{
    UINT fx_return = FX_SUCCESS;
    UINT tx_return = TX_SUCCESS;

    /* Flush the media */
    fx_return = fx_media_flush(sp_media);
    if (FX_SUCCESS != fx_return)
    {
        PRINT_ERR_STR("fx_media_flush API failed");
        return fx_return;
    }

    /* Close the media */
    fx_return = fx_media_close(sp_media);
    if (FX_SUCCESS != fx_return)
    {
        PRINT_ERR_STR("fx_media_close API failed");
        return fx_return;
    }
    s_media_opened = false;

    PRINT_INFO_STR("USB device can be safely removed now");

    /* Waiting for USB flash drive to be plugged out */
    tx_return = tx_event_flags_get(&g_usb_plug_events, EVENT_USB_PLUG_OUT,
                                   TX_AND_CLEAR, &s_actual_flags, TX_WAIT_FOREVER);
    if (TX_SUCCESS != tx_return)
    {
        PRINT_ERR_STR("tx_event_flags_get API failed");
        return tx_return;
    }

    return fx_return;
}

/*******************************************************************************************************************//**
 * @brief     This function assigns month as per the read value.
 * @param[in] time                      Pointer to time format structure.
 * @param[in] read_buffer               Pointer to the buffer that stores the captured time and data format.
 * @retval    None.
 **********************************************************************************************************************/
static void assign_month_value(time_format_t * time, char * read_buffer)
{
    switch (read_buffer[RESET_VALUE])
    {
        case JAN_JUN_JUL:
        {
            if (ASCII_LOWER_A == read_buffer[1U])
            {
                time->month = JANUARY;
            }
            else if (ASCII_LOWER_N == read_buffer[2U])
            {
                time->month = JUNE;
            }
            else
            {
                time->month = JULY;
            }
            break;
        }

        case FEB:
        {
            time->month = FEBRUARY;
            break;
        }

        case MAR_MAY:
        {
            if (ASCII_LOWER_R == read_buffer[2U])
            {
                time->month = MARCH;
            }
            else
            {
                time->month = MAY;
            }
            break;
        }

        case APR_AUG:
        {
            if (ASCII_LOWER_P == read_buffer[1U])
            {
                time->month = APRIL;
            }
            else
            {
                time->month = AUGUST;
            }
            break;
        }

        case SEP:
        {
            time->month = SEPTEMBER;
            break;
        }

        case OCT:
        {
            time->month = OCTOBER;
            break;
        }

        case NOV:
        {
            time->month = NOVEMBER;
            break;
        }

        case DEC:
        {
            time->month = DECEMBER;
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
 * @brief     This function adds time stamp to the files on USB flash drive.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void time_stamping(void)
{
    /* Extract current date and time from compiler macros */
    char read_time[MAX_BYTES] = {NULL_CHAR};
    strcat(read_time, __DATE__);
    strcat(read_time, " ");
    strcat(read_time, __TIME__);

    /* Convert the compiler date and time for FileX timestamps */
    s_set_time.date = (UINT)atoi(&read_time[4]);
    s_set_time.year = (UINT)atoi(&read_time[7]);
    s_set_time.hour = (UINT)atoi(&read_time[12]);
    s_set_time.min = (UINT)atoi(&read_time[15]);
    s_set_time.sec = (UINT)atoi(&read_time[18]);

    /* Convert returned month name to month value */
    assign_month_value(&s_set_time, &read_time[0]);

    /* Set system date and time */
    fx_system_date_set(s_set_time.year, s_set_time.month, s_set_time.date);
    fx_system_time_set(s_set_time.hour, s_set_time.min, s_set_time.sec);
}
