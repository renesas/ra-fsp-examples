/***********************************************************************************************************************
 * File Name    : usb_multi_host_example_app.c
 * Description  : Example application layer for the USB Multi Host EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - usb_common_thread_entry.c calls a single function: usb_common_thread_entry_run().
 *                - usb_hcdc_thread_entry.c calls a single function: usb_hcdc_thread_entry_run().
 *                - usb_hmsc_thread_entry.c calls a single function: usb_hmsc_thread_entry_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usb_multi_host_example_app.h"
#include "console/uart_console.h"

/* Private variables */
/* USB Common */
static usb_callback_t * s_usb_host_apl_callback[NUM_OF_APP_CALLBACK];
static EventBits_t s_usb_status;
static char s_new_api_key_str[KEY_SIZE_IN_BYTES + 8U];
static volatile bool s_connection_log_display_enable = false;

/* USB HCDC */
static usb_hcdc_linecoding_t s_com_parm;
static uint8_t s_rcv_buf[CDC_READ_DATA_LEN] BSP_ALIGN_VARIABLE(4) = {RESET_VALUE};
static uint8_t s_snd_buf[CDC_WRITE_DATA_LEN] BSP_ALIGN_VARIABLE(4) = {RESET_VALUE};
static usb_event_info_t * sp_usb_cdc_event_info;
static volatile bool s_cdc_read_complete = true;
static volatile bool s_cdc_request_complete = false;
static volatile bool s_err_flag = false;
static volatile bool s_cdc_data_input_pending = false;

/* USB HMSC */
static FF_Disk_t s_disk;
static uint8_t s_write_data[DATA_BUFFER_SIZE] = {RESET_VALUE};
static uint8_t s_read_data[DATA_BUFFER_SIZE] = {RESET_VALUE};
static bool s_usb_hmsc_close = true;
static volatile bool s_msc_menu_display_enable = false;
static volatile bool s_msc_reinit_in_progress = false;

/* Private functions */
/* USB Common */
static void usb_manage_task_state(eTaskState hcdc_state_change, eTaskState hmsc_state_change);
static bool check_usb_connection(bool check_for_cdc_connect, bool check_for_msc_connect);
static void display_operation_menu(void);
static void usb_app_common_callback(usb_event_info_t * p_event_info, usb_hdl_t cur_task, usb_onoff_t usb_state);

/* USB HCDC */
static void usb_cdc_operation(void);
static void usb_cdc_write_operation(char * cdc_data, uint32_t size);
static void set_control_line_state(usb_instance_ctrl_t * p_ctrl, uint8_t device_address);
static void set_line_coding(usb_instance_ctrl_t * p_ctrl, uint8_t device_address);
static void get_line_coding(usb_instance_ctrl_t * p_ctrl, uint8_t device_address);
static void trim_line_endings(char * str);
static void usb_app_hcdc_callback(usb_event_info_t * p_event_info, usb_hdl_t cur_task, usb_onoff_t usb_state);

/* USB HMSC */
static void process_usb_msc_operation(uint8_t input_buffer);
static fsp_err_t freertos_fat_init(void);
static void format_usb_device(void);
static void usb_write_operation(void);
static void usb_read_operation(void);
static void usb_safely_eject(void);
static void update_buffer(void);

/* Utility functions */
static void user_input(char * buf, int len);
static void handle_error(fsp_err_t err, const char * err_str);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the USB Common Thread.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void usb_common_thread_entry_run(void)
{
    fsp_err_t err = FSP_SUCCESS;
    fsp_pack_version_t version = {RESET_VALUE};

    uint32_t status = uart_console_init();
    if (FSP_SUCCESS != status)
    {
        return;     /* UART failed to open — cannot print anything */
    }

    /* Get FSP version information */
    R_FSP_VersionGet(&version);
    xSemaphoreGive(g_app_print_mutex);
    xSemaphoreGive(g_user_input_semaphore);

    /* Print the EP banner and information on the terminal */
    APP_PRINT(BANNER_INFO, EP_VERSION, version.version_id_b.major, version.version_id_b.minor,
              version.version_id_b.patch);
    APP_PRINT(EP_INFO);

    /* Initialize the lower layer media device */
    err = fat_init();
    handle_error(err, "fat_init failed");
    APP_PRINT("\r\nFreeRTOS+FAT opened successfully");

    /* HCDC application callback */
    s_usb_host_apl_callback[0] = usb_app_hcdc_callback;

    /* HMSC application callback */
    s_usb_host_apl_callback[1] = g_basic0_cfg.p_usb_apl_callback;
    g_usb_apl_callback[g_basic0_cfg.module_number] = usb_app_common_callback;

    while (true)
    {
        APP_PRINT("\r\n\r\nWaiting for a device to connect...");

        /* Wait indefinitely for MSC or CDC connection event */
        s_usb_status = xEventGroupWaitBits(g_usb_event_group,
                                           IS_MSC_DEVICE_CONNECTED | IS_CDC_DEVICE_CONNECTED,
                                           pdFALSE,
                                           pdFALSE,
                                           portMAX_DELAY);

        /* Wait another 200 ms for a second MSC or CDC connection event (in case both are connected) */
        s_usb_status = xEventGroupWaitBits(g_usb_event_group,
                                           IS_MSC_DEVICE_CONNECTED | IS_CDC_DEVICE_CONNECTED,
                                           pdFALSE,
                                           pdTRUE,
                                           DELAY_200_TICK);

        /* Check if an MSC device is connected */
        if (s_usb_status & IS_MSC_DEVICE_CONNECTED)
        {
            /* Check if a CDC device is connected */
            if (s_usb_status & IS_CDC_DEVICE_CONNECTED)
            {
                /* Both MSC and CDC devices connected */
                /* Display the connection status and both operation menus */
                s_connection_log_display_enable = true;
                s_msc_menu_display_enable = true;

                /* Resume the CDC and MSC tasks if they are not already running */
                xEventGroupSetBits(g_usb_event_group, USB_COMPOSITE_DEVICE_ENABLE);
                usb_manage_task_state(eReady, eReady);
            }
            else
            {
                /* Only MSC device connected */
                if (s_msc_reinit_in_progress)
                {
                    /* Signal that the MSC re-initialization connection event was handled */
                    s_msc_reinit_in_progress = false;
                }
                else
                {
                    /* Display the connection status and HMSC operation menu */
                    s_connection_log_display_enable = true;
                    s_msc_menu_display_enable = true;
                }

                /* Suspend CDC task and resume the MSC task if they are not already running */
                usb_manage_task_state(eSuspended, eReady);
            }
        }
        else
        {
            /* Only CDC device connected */
            APP_PRINT("\r\nThe CDC device is connected\r\n");

            /* Suspend MSC task and resume the CDC task if they are not already running */
            usb_manage_task_state(eReady, eSuspended);
        }

        while (check_usb_connection(true, true))
        {
            vTaskDelay(1);
        }

        vTaskDelay(1);
    }
}

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the USB HCDC Thread.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void usb_hcdc_thread_entry_run(void)
{
    /* Suspend the USB HCDC thread and wait for resume from the USB common thread entry */
    vTaskSuspend(usb_hcdc_thread);

    fsp_err_t err = FSP_SUCCESS;
    BaseType_t queue_item_status = pdFALSE;
    memset(&s_com_parm, RESET_VALUE, sizeof(s_com_parm));

    while (true)
    {
        /* Handle error if queue send fails */
        if (true == s_err_flag)
        {
            handle_error(FSP_ERR_ABORTED, "Failed to send the USB event to the queue");
        }

        queue_item_status = xQueueReceive(g_usb_queue, &sp_usb_cdc_event_info, NO_WAIT_TIME);

        /* Receive message from queue and analyze the received message */
        if (pdTRUE == queue_item_status)
        {
            switch (sp_usb_cdc_event_info->event)
            {
                case USB_STATUS_CONFIGURED:
                {
                    s_cdc_request_complete = false;
                    s_cdc_data_input_pending = false;

                    /* Wait for the Mass Storage Class (MSC) command completion event
                     * if a USB MSC device is connected */
                    xEventGroupWaitBits(g_usb_event_group, USB_MSC_CMD_COMPLETE, pdFALSE, pdFALSE, DELAY_200_TICK);

                    /* CDC Class request "SetLineCoding" */
                    set_line_coding(&g_basic0_ctrl, sp_usb_cdc_event_info->device_address);
                    break;
                }

                case USB_STATUS_READ_COMPLETE:
                {
                    APP_PRINT("\r\nReceived data from the CDC device: "GREEN"%.*s"RESET"",
                              sp_usb_cdc_event_info->data_size, s_rcv_buf);
                    s_cdc_read_complete = true;
                    s_cdc_data_input_pending = false;

                    if (check_usb_connection(false, true))
                    {
                        /* The HMSC thread displays both menus for a composite device */
                        s_msc_menu_display_enable = true;
                    }
                    break;
                }

                case USB_STATUS_WRITE_COMPLETE:
                {
                    /* Clear the receive buffer */
                    memset(s_rcv_buf, RESET_VALUE, CDC_READ_DATA_LEN);

                    /* Set internal class identifier to USB_CLASS_INTERNAL_HCDC */
                    g_basic0_ctrl.type = (usb_class_t)USB_CLASS_INTERNAL_HCDC;

                    /* Start receive operation */
                    err = usb_read(&g_basic0_ctrl, s_rcv_buf, CDC_READ_DATA_LEN, sp_usb_cdc_event_info->device_address);
                    handle_error(err, "usb_read failed");

                    break;
                }
                case USB_STATUS_REQUEST_COMPLETE:
                {
                    /* Check completed "SetLineCoding" request */
                    if (USB_CDC_SET_LINE_CODING == (sp_usb_cdc_event_info->setup.request_type & USB_BREQUEST))
                    {
                        /* Class notification "SerialState" receive start */
                        set_control_line_state(&g_basic0_ctrl, sp_usb_cdc_event_info->device_address);
                    }

                    /* Check completed "SetControlLineState" request */
                    else if (USB_CDC_SET_CONTROL_LINE_STATE == (sp_usb_cdc_event_info->
                                                                setup.request_type & USB_BREQUEST))
                    {
                        /* CDC Class request "GetLineCoding" */
                        get_line_coding(&g_basic0_ctrl, sp_usb_cdc_event_info->device_address);
                        s_cdc_request_complete = true;
                    }
                    else
                    {
                        /* Unsupported request */
                    }

                    break;
                }
                case USB_STATUS_DETACH:
                {
                    s_cdc_data_input_pending = false;
                    break;
                }

                default:
                {
                    /* Do nothing */
                    break;
                }
            }
        }

        if (s_cdc_request_complete && s_cdc_read_complete)
        {
            usb_cdc_operation();
        }

        vTaskDelay(1);
    }
}

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the USB HMSC Thread.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void usb_hmsc_thread_entry_run(void)
{
    /* Suspend the USB HMSC thread and wait for resume from the USB common thread entry */
    vTaskSuspend(usb_hmsc_thread);

    fsp_err_t err = FSP_SUCCESS;
    char * end_ptr = NULL;
    long input_value;

    err = freertos_fat_init();
    handle_error(err, "freertos_fat_init failed");

    while (true)
    {
        /* Display the operation menus if not already displayed */
        if (s_msc_menu_display_enable)
        {
            display_operation_menu();
        }

        /* Get user input when CDC data input is not pending */
        if ((false == s_cdc_data_input_pending) && APP_GET_USER_INPUT())
        {
            end_ptr = NULL;
            input_value = strtol(s_new_api_key_str, &end_ptr, 10);

            if ((s_new_api_key_str == end_ptr) ||
                ('\0' != *end_ptr) ||
                ('0' > s_new_api_key_str[0U]) ||
                ('9' < s_new_api_key_str[0U]) ||
                (input_value < (long)MENU_INDEX_MIN) ||
                (input_value > (long)MENU_INDEX_MAX))
            {
                APP_PRINT("\r\nInvalid input!");
                s_msc_menu_display_enable = true;
            }
            else
            {
                process_usb_msc_operation((uint8_t)input_value);
            }

            memset(s_new_api_key_str, NULL_CHAR, sizeof(s_new_api_key_str));
        }

        /* Check if the USB MSC device is disconnected without using the eject option */
        if ((false == s_usb_hmsc_close) && (false == check_usb_connection(false, true)))
        {
            APP_PRINT("\r\nUSB device is disconnected without using the eject option first");
            APP_PRINT("\r\nPlease reconnect the USB device and select the safely eject option"
                      "\r\nto ensure that file operations work correctly\r\n");

            /* Wait indefinitely for an MSC connection event */
            xEventGroupWaitBits(g_usb_event_group, IS_MSC_DEVICE_CONNECTED,
                                pdFALSE, pdFALSE, portMAX_DELAY);

            /* Re-initialize the mass storage device */
            err = freertos_fat_init();
            handle_error(err, "freertos_fat_init failed");
        }

        vTaskDelay(1);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function handles the management of USB tasks (CDC and MSC threads).
 * @param[in] hcdc_state_change         State change for the CDC task (eReady or eSuspended).
 * @param[in] hmsc_state_change         State change for the MSC task (eReady or eSuspended).
 * @retval    None.
 **********************************************************************************************************************/
static void usb_manage_task_state(eTaskState hcdc_state_change, eTaskState hmsc_state_change)
{
    eTaskState current_hcdc_state;
    eTaskState current_hmsc_state;

    if (NULL != usb_hcdc_thread)
    {
        current_hcdc_state = eTaskGetState(usb_hcdc_thread);

        if ((eReady == hcdc_state_change) && (eReady != current_hcdc_state))
        {
            vTaskResume(usb_hcdc_thread);
        }
        else if ((eSuspended == hcdc_state_change) && (eSuspended != current_hcdc_state))
        {
            vTaskSuspend(usb_hcdc_thread);
        }
        else
        {
            /* Do nothing */
        }
    }

    if (NULL != usb_hmsc_thread)
    {
        current_hmsc_state = eTaskGetState(usb_hmsc_thread);

        if ((eReady == hmsc_state_change) && (eReady != current_hmsc_state))
        {
            vTaskResume(usb_hmsc_thread);
        }
        else if ((eSuspended == hmsc_state_change) && (eSuspended != current_hmsc_state))
        {
            vTaskSuspend(usb_hmsc_thread);
        }
        else
        {
            /* Do nothing */
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     This function checks if the specified USB devices (CDC and/or MSC) are connected.
 * @param[in] check_for_cdc_connect     Boolean flag to check for a CDC device connection.
 * @param[in] check_for_msc_connect     Boolean flag to check for an MSC device connection.
 * @retval    true                      If at least one of the specified devices is connected.
 * @retval    false                     Otherwise.
 **********************************************************************************************************************/
static bool check_usb_connection(bool check_for_cdc_connect, bool check_for_msc_connect)
{
    EventBits_t usb_status = xEventGroupGetBits(g_usb_event_group);
    EventBits_t check_mask = RESET_VALUE;

    if (check_for_cdc_connect)
    {
        check_mask |= IS_CDC_DEVICE_CONNECTED;
    }

    if (check_for_msc_connect)
    {
        check_mask |= IS_MSC_DEVICE_CONNECTED;
    }

    if (RESET_VALUE != (usb_status & check_mask))
    {
        return true;
    }
    else
    {
        return false;
    }
}

/*******************************************************************************************************************//**
 * @brief     This function displays the operation menus for the currently connected USB devices.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void display_operation_menu(void)
{
    bool cdc_connected = check_usb_connection(true, false);
    bool msc_connected = check_usb_connection(false, true);

    /* Display the connection status once when the USB device is detected */
    if (s_connection_log_display_enable)
    {
        if (cdc_connected)
        {
            APP_PRINT("\r\nThe CDC device is connected");
        }

        if (msc_connected)
        {
            APP_PRINT("\r\nThe MSC device is connected");
        }

        s_connection_log_display_enable = false;
    }

    if (cdc_connected && msc_connected)
    {
        APP_PRINT(HCDC_MENU);
        APP_PRINT(HMSC_MENU);
    }
    else if (cdc_connected)
    {
        APP_PRINT(HCDC_MENU);
    }
    else if (msc_connected)
    {
        APP_PRINT(HMSC_MENU);
    }
    else
    {
        return;
    }

    APP_PRINT("\r\nUser input: ");

    s_msc_menu_display_enable = false;
}

/*******************************************************************************************************************//**
 * @brief     This function is a common callback for FreeRTOS+HCDC and FreeRTOS+FAT when a USB event occurs
 *            from the device.
 * @param[in] p_event_info              Triggered event.
 * @param[in] cur_task                  Current task handle.
 * @param[in] usb_state                 State of USB.
 * @retval    None.
 **********************************************************************************************************************/
static void usb_app_common_callback(usb_event_info_t * p_event_info, usb_hdl_t cur_task, usb_onoff_t usb_state)
{
    FSP_PARAMETER_NOT_USED(cur_task);
    FSP_PARAMETER_NOT_USED(usb_state);

    BaseType_t higher_priority_task_woken = pdFALSE;
    BaseType_t result;

    if (USB_CLASS_REQUEST == p_event_info->type)
    {
        if ((USB_CDC_SET_LINE_CODING == (p_event_info->setup.request_type & USB_BREQUEST))
             || (USB_CDC_GET_LINE_CODING == (p_event_info->setup.request_type & USB_BREQUEST))
             || (USB_CDC_SET_CONTROL_LINE_STATE == (p_event_info->setup.request_type & USB_BREQUEST)))
        {
            /* HCDC callback */
            s_usb_host_apl_callback[0](p_event_info, cur_task, usb_state);
        }
        else
        {
            /* HMSC callback */
            s_usb_host_apl_callback[1](p_event_info, cur_task, usb_state);
        }
    }
    else
    {
        if (USB_CLASS_HCDC == p_event_info->type)
        {
            if (USB_STATUS_CONFIGURED == p_event_info->event)
            {
                /* Set the IS_CDC_DEVICE_CONNECTED bit in the g_usb_event_group event group
                 * to signal that a USB CDC (Communications Device Class) device has been inserted. */
                result = xEventGroupSetBitsFromISR(g_usb_event_group, IS_CDC_DEVICE_CONNECTED,
                                                   &higher_priority_task_woken);
                if (result != pdFAIL)
                {
                    portYIELD_FROM_ISR(higher_priority_task_woken);
                }
            }

            /* HCDC callback */
            s_usb_host_apl_callback[0](p_event_info, cur_task, usb_state);
        }
        else
        {
            if (USB_STATUS_CONFIGURED == p_event_info->event)
            {
                result = xEventGroupSetBitsFromISR(g_usb_event_group, USB_MSC_CMD_COMPLETE,
                                                   &higher_priority_task_woken);
                if (result != pdFAIL)
                {
                    portYIELD_FROM_ISR(higher_priority_task_woken);
                }
            }

            /* HMSC callback */
            s_usb_host_apl_callback[1](p_event_info, cur_task, usb_state);
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     This function waits for user input, checks the USB connection, and continues polling until valid data
 *            is received.
 * @param[in] None.
 * @retval    INPUT_STATUS_NO_INPUT     No input received because the USB connection is lost.
 * @retval    INPUT_STATUS_HAVE_INPUT   Valid input data has been received and stored in s_new_api_key_str.
 **********************************************************************************************************************/
bool handle_user_input(void)
{
    char input_buf[BUFFER_SIZE] = {RESET_VALUE};
    uint32_t num_bytes = BYTES_RECEIVED_ZERO;

    while (BYTES_RECEIVED_ZERO == num_bytes)
    {
        if (false == check_usb_connection(true, true))
        {
            return INPUT_STATUS_NO_INPUT;
        }
        if (uart_console_has_char())
        {
            user_input(input_buf, (int)sizeof(input_buf));
            num_bytes = strlen((char *)input_buf);
            if (BYTES_RECEIVED_ZERO == num_bytes)
            {
                APP_PRINT("\r\nNo input!\r\n");
            }
        }
        vTaskDelay(1);
    }

    size_t copy_length = (size_t)num_bytes;

    if (copy_length >= sizeof(s_new_api_key_str))
    {
        copy_length = sizeof(s_new_api_key_str) - 1U;
    }

    memset(s_new_api_key_str, RESET_VALUE, sizeof(s_new_api_key_str));
    memcpy(s_new_api_key_str, input_buf, copy_length);

    return INPUT_STATUS_HAVE_INPUT;
}

/*******************************************************************************************************************//**
 * @brief     This function performs USB CDC operation.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void usb_cdc_operation(void)
{
    EventBits_t uxBits;
    uxBits = xEventGroupGetBits(g_usb_event_group);

    /* This is an example implementation of communication with the CDC interface of a composite USB device.
     * The handling in this section matches the expectation and communication
     * protocol of the usb_composite EP. The real-world application can have different use cases.
     * This section needs to adapt based on the CDC device connected. */
    if (uxBits & USB_COMPOSITE_DEVICE_ENABLE)
    {
        /* Check for user input for CDC operations */
        if (true == s_cdc_data_input_pending)
        {
            APP_PRINT("\r\n\r\nPlease enter text data to write to the CDC device");
            APP_PRINT("\r\nUser input: ");

            /* Check if user has provided input */
            if (INPUT_STATUS_HAVE_INPUT == APP_GET_USER_INPUT())
            {
                /* Trim line-ending characters and perform CDC write operation */
                s_cdc_read_complete = false;
                trim_line_endings(s_new_api_key_str);
                usb_cdc_write_operation(s_new_api_key_str, (uint32_t)strlen(s_new_api_key_str));
                memset(s_new_api_key_str, NULL_CHAR, sizeof(s_new_api_key_str));
            }
        }
    }

    /* This is an example implementation of communication with the PCDC device.
     * The handling in this section matches the expectation and communication
     * protocol of the usb_pcdc EP. The real-world application can have different use cases.
     * This section needs to adapt based on the CDC device connected. */
    else if (uxBits & IS_CDC_DEVICE_CONNECTED)
    {
        APP_PRINT("\r\nPlease enter '1' or '2' to communicate with the CDC device");
        APP_PRINT("\r\nUser input: ");

        if (INPUT_STATUS_HAVE_INPUT == APP_GET_USER_INPUT())
        {
            /* Check if the input is valid ('1' or '2') when testing with USB PCDC EP */
            if (((s_new_api_key_str[0U] == '1') || (s_new_api_key_str[0U] == '2')) &&
                ('\0' == s_new_api_key_str[1U]))
            {
                s_cdc_read_complete = false;
                usb_cdc_write_operation(s_new_api_key_str, 1U);
            }
            else
            {
                APP_PRINT("\r\nInvalid input!\r\n");
                s_cdc_read_complete = true;
            }
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     This function performs USB CDC write operation.
 * @param[in] cdc_data                  Pointer to the CDC data buffer.
 * @param[in] size                      Number of bytes to write.
 * @retval    None.
 **********************************************************************************************************************/
static void usb_cdc_write_operation(char * cdc_data, uint32_t size)
{
    fsp_err_t err = FSP_SUCCESS;
    size_t data_length = strlen(cdc_data);

    if ((size > data_length) || (size > sizeof(s_snd_buf)))
    {
        handle_error(FSP_ERR_INVALID_SIZE, "Invalid CDC write size");
    }

    if (data_length > sizeof(s_snd_buf))
    {
        data_length = sizeof(s_snd_buf);
    }

    /* Clear the send buffer */
    memset(s_snd_buf, RESET_VALUE, sizeof(s_snd_buf));

    /* Copy data to the send buffer */
    memcpy(s_snd_buf, cdc_data, data_length);

    /* Write CDC data to the CDC device */
    err = usb_write(&g_basic0_ctrl, s_snd_buf, size, sp_usb_cdc_event_info->device_address);
    handle_error(err, "usb_write failed");
}

/*******************************************************************************************************************//**
 * @brief     This function sets the control line state for a host control transfer.
 * @param[in] p_ctrl                    Pointer to control structure.
 * @param[in] device_address            USB device address.
 * @retval    None.
 **********************************************************************************************************************/
static void set_control_line_state(usb_instance_ctrl_t * p_ctrl, uint8_t device_address)
{
    fsp_err_t err = FSP_SUCCESS;
    usb_setup_t setup;

    /* Dummy variable to send */
    uint8_t usb_dummy = RESET_VALUE;

    /* bRequestCode:SET_CONTROL_LINE_STATE, bmRequestType */
    setup.request_type = SET_CONTROL_LINE_STATE;

    /* wValue:Zero */
    setup.request_value = RESET_VALUE;

    /* wIndex:Interface */
    setup.request_index = RESET_VALUE;

    /* wLength:Zero */
    setup.request_length = RESET_VALUE;

    err = usb_host_control_transfer(p_ctrl, &setup, &usb_dummy, device_address);
    handle_error(err, "usb_host_control_transfer failed");
}

/*******************************************************************************************************************//**
 * @brief     This function sets the line coding information for a host control transfer.
 * @param[in] p_ctrl                    Pointer to control structure.
 * @param[in] device_address            USB device address.
 * @retval    None.
 **********************************************************************************************************************/
static void set_line_coding(usb_instance_ctrl_t * p_ctrl, uint8_t device_address)
{
    fsp_err_t err = FSP_SUCCESS;
    usb_setup_t setup;
    s_com_parm.dwdte_rate = (uint32_t)USB_HCDC_SPEED_115200;
    s_com_parm.bdata_bits = USB_HCDC_DATA_BIT_8;
    s_com_parm.bchar_format = USB_HCDC_STOP_BIT_1;
    s_com_parm.bparity_type = USB_HCDC_PARITY_BIT_NONE;

    /* bRequestCode:SET_LINE_CODING, bmRequestType */
    setup.request_type = SET_LINE_CODING;

    /* wValue:Zero */
    setup.request_value = RESET_VALUE;

    /* wIndex:Interface */
    setup.request_index = RESET_VALUE;

    /* Data:Line Coding Structure */
    setup.request_length = LINE_CODING_LENGTH;

    /* Request control transfer */
    err = usb_host_control_transfer(p_ctrl, &setup, (uint8_t *)&s_com_parm, device_address);
    handle_error(err, "usb_host_control_transfer failed");
}

/*******************************************************************************************************************//**
 * @brief     This function retrieves the line coding information using a host control transfer.
 * @param[in] p_ctrl                    Pointer to control structure.
 * @param[in] device_address            USB device address.
 * @retval    None.
 **********************************************************************************************************************/
static void get_line_coding(usb_instance_ctrl_t * p_ctrl, uint8_t device_address)
{
    fsp_err_t err = FSP_SUCCESS;
    usb_setup_t setup;

    /* bRequestCode:GET_LINE_CODING, bmRequestType */
    setup.request_type = GET_LINE_CODING;

    /* wValue:Zero */
    setup.request_value = RESET_VALUE;

    /* wIndex:Interface */
    setup.request_index = RESET_VALUE;

    /* Data:Line Coding Structure */
    setup.request_length = LINE_CODING_LENGTH;

    /* Request control transfer */
    err = usb_host_control_transfer(p_ctrl, &setup, (uint8_t *)&s_com_parm, device_address);
    handle_error(err, "usb_host_control_transfer failed");
}

/*******************************************************************************************************************//**
 * @brief          This function removes trailing newline ('\n') and carriage return ('\r') characters from
 *                 the end of a string.
 * @param[in, out] str                  String to be modified.
 * @retval         None.
 **********************************************************************************************************************/
static void trim_line_endings(char * str)
{
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\r' || str[len - 1] == '\n'))
    {
        str[len - 1] = '\0';
        len--;
    }
}

/*******************************************************************************************************************//**
 * @brief     This function is a callback for FreeRTOS+HCDC and is triggered when a USB event occurs from the device.
 * @param[in] p_event_info              Triggered event.
 * @param[in] cur_task                  Current task handle.
 * @param[in] usb_state                 State of USB.
 * @retval    None.
 **********************************************************************************************************************/
static void usb_app_hcdc_callback(usb_event_info_t * p_event_info, usb_hdl_t cur_task, usb_onoff_t usb_state)
{
    FSP_PARAMETER_NOT_USED(cur_task);
    FSP_PARAMETER_NOT_USED(usb_state);

    if (USB_STATUS_DETACH == p_event_info->event)
    {
        APP_PRINT("\r\nUSB device is detached");
        s_cdc_request_complete = false;
        s_cdc_data_input_pending = false;
        xEventGroupClearBits(g_usb_event_group, ALL_BIT);
    }

    /* Send event received to queue */
    if (pdTRUE != xQueueSend(g_usb_queue, &p_event_info, (TickType_t)NO_WAIT_TIME))
    {
        s_err_flag = true;
    }
}

/*******************************************************************************************************************//**
 * @brief     This function initiates the selected USB operation.
 * @param[in] input_buffer              Converted terminal input.
 * @retval    None.
 **********************************************************************************************************************/
static void process_usb_msc_operation(uint8_t input_buffer)
{
    fsp_err_t err = FSP_SUCCESS;
    FF_Error_t ff_err = FF_ERR_NONE;
    bool msc_only_reinit = false;

    switch (input_buffer)
    {
        case USB_MSC_IGNORE:
        {
            if (check_usb_connection(true, false))
            {
                /* Allow the CDC thread to receive the CDC data input */
                s_cdc_data_input_pending = true;
            }
            else
            {
                APP_PRINT("\r\nInvalid input!");
                s_msc_menu_display_enable = true;
            }
            break;
        }

        case USB_MSC_FORMAT:
        {
            /* Format the USB device */
            format_usb_device();
            s_msc_menu_display_enable = true;
            break;
        }

        case USB_MSC_WRITE:
        {
            /* USB write and read operations */
            usb_write_operation();
            usb_read_operation();
            s_msc_menu_display_enable = true;
            break;
        }

        case USB_MSC_DELETE:
        {
            APP_PRINT("\r\n\r\nDelete operation started");

            /* Remove the specified file */
            ff_err = ff_remove(FILE_NAME);
            if (FF_ERR_NONE != ff_err)
            {
                if (2 == stdioGET_ERRNO())
                {
                    APP_PRINT(GREEN"\r\nFile does not exist!"RESET);
                }
                else
                {
                    APP_PRINT("\r\n[ERR] ff_remove API failed. Error code: %d", stdioGET_ERRNO());
                }
            }
            else
            {
                APP_PRINT(GREEN"\r\nFile %s deleted successfully"RESET, FILE_NAME);
            }
            s_msc_menu_display_enable = true;
            break;
        }

        case USB_MSC_SAFELY_EJECT:
        {
            /* Safely eject the USB device */
            usb_safely_eject();

            /* Wait for user input before re-initializing */
            if (INPUT_STATUS_HAVE_INPUT == APP_GET_USER_INPUT())
            {
                /* Check whether only the MSC device is connected before clearing the event bits */
                msc_only_reinit = !check_usb_connection(true, false);
                s_msc_reinit_in_progress = msc_only_reinit;

                /* Clear USB event bits before re-initialization */
                xEventGroupClearBits(g_usb_event_group, ALL_BIT);

                err = fat_init();
                handle_error(err, "fat_init failed");
                APP_PRINT("\r\n\r\nFreeRTOS+FAT opened successfully");

                err = freertos_fat_init();
                handle_error(err, "freertos_fat_init failed");

                if (msc_only_reinit)
                {
                    /* Wait until the USB Common thread handles the MSC connection event */
                    while (s_msc_reinit_in_progress)
                    {
                        vTaskDelay(1);
                    }

                    if (check_usb_connection(false, true))
                    {
                        APP_PRINT("\r\nThe MSC device is connected");
                        s_msc_menu_display_enable = true;
                    }
                }
            }
            break;
        }

        default:
        {
            APP_PRINT("\r\nInvalid input!");
            s_msc_menu_display_enable = true;
            break;
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     This function initializes the FreeRTOS+FAT instance.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
static fsp_err_t freertos_fat_init(void)
{
    fsp_err_t err = FSP_SUCCESS;
    FF_Error_t ff_err = FF_ERR_NONE;
    BaseType_t status;
    rm_freertos_plus_fat_device_t device;

    memset(&device, RESET_VALUE, sizeof(device));
    memset(&s_disk, RESET_VALUE, sizeof(s_disk));

    /* Wait until USB device is connected */
    while (true != check_usb_connection(false, true))
    {
        vTaskDelay(1);
    }

    /* Initialize the mass storage device after the device is plugged in and initialized */
    err = media_init(&device);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Initialize one disk for each partition used in the application */
    err = disk_init(&s_disk);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Mount each disk. This assumes the disk is already partitioned and formatted. */
    ff_err = FF_Mount(&s_disk, s_disk.xStatus.bPartitionNumber);
    if (FF_ERR_NONE != ff_err)
    {
        return FSP_ERR_ABORTED;
    }

    /* Add the disk to the file system */
    status = FF_FS_Add("/", &s_disk);
    if (pdPASS != status)
    {
        return FSP_ERR_ABORTED;
    }

    /* Set this flag to indicate that USB is initialized */
    s_usb_hmsc_close = false;

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function performs USB HMSC format operation.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void format_usb_device(void)
{
    /* Check the USB device connection before formatting */
    if ((true == check_usb_connection(false, true)) && (true != s_usb_hmsc_close))
    {
        APP_PRINT("\r\n\r\nFormatting the USB device may take some time. Please wait...");

        /* Format may take longer for a higher-capacity USB device */
        FF_Error_t ff_err = FF_Format(&s_disk, s_disk.xStatus.bPartitionNumber, pdFALSE, pdFALSE);
        if (FF_ERR_NONE != ff_err)
        {
            if (s_disk.pxIOManager->xPartition.ulNumClusters < MIN_CLUSTERS_FAT16)
            {
                APP_PRINT("\r\nDisk size insufficient for FAT16/FAT32 format"
                          "\r\nCurrent number of clusters: %lu"
                          "\r\nMinimum number of clusters required: %lu",
                          (unsigned long)s_disk.pxIOManager->xPartition.ulNumClusters,
                          (unsigned long)MIN_CLUSTERS_FAT16);
                APP_PRINT(GREEN"\r\nUSB device formatting unsuccessful"RESET);
            }
            else
            {
                APP_PRINT("\r\n[ERR] FF_Format API failed. Error code: %ld", (long)ff_err);
                handle_error(FSP_ERR_ABORTED, "Failed to format the USB device");
            }
        }
        else
        {
            APP_PRINT(GREEN"\r\nUSB device formatted successfully"RESET);
        }
    }
    else
    {
        APP_PRINT(GREEN"\r\nUSB device disconnected or not initialized after eject command"RESET);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function performs USB HMSC write operation.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void usb_write_operation(void)
{
    FF_Error_t ff_err = FF_ERR_NONE;
    FF_FILE * file_pointer = NULL;
    FF_Stat_t file_details;
    size_t items_written = RESET_VALUE;
    uint32_t bytes_written = RESET_VALUE;

    memset(&file_details, RESET_VALUE, sizeof(file_details));

    /* Verify that the USB device is still connected and mounted */
    if ((true == check_usb_connection(false, true)) && (true != s_usb_hmsc_close))
    {
        /* Open the file in write mode */
        file_pointer = ff_fopen((const char *)FILE_NAME, WRITE_MODE);
        if (NULL == file_pointer)
        {
            APP_PRINT("\r\n[ERR] ff_fopen API failed. Error code: %d", stdioGET_ERRNO());
            return;
        }

        /* Fill the write buffer with data */
        update_buffer();

        APP_PRINT("\r\nUSB write operation started");

        /* Write data to the file */
        items_written = ff_fwrite(s_write_data, sizeof(s_write_data[RESET_VALUE]),
                                  DATA_BUFFER_SIZE, file_pointer);
        if (DATA_BUFFER_SIZE != items_written)
        {
            APP_PRINT("\r\n[ERR] ff_fwrite API failed. Error code: %d", stdioGET_ERRNO());
            (void)ff_fclose(file_pointer);
            handle_error(FSP_ERR_WRITE_FAILED, "Failed to write to the file");
        }

        bytes_written = (uint32_t)(items_written * sizeof(s_write_data[RESET_VALUE]));

        /* Close the file after the write operation */
        ff_err = ff_fclose(file_pointer);
        if (FF_ERR_NONE != ff_err)
        {
            APP_PRINT("\r\n[ERR] ff_fclose API failed. Error code: %d", stdioGET_ERRNO());
            return;
        }

        /* Get the file information */
        ff_err = ff_stat((const char *)FILE_NAME, &file_details);
        if (FF_ERR_NONE != ff_err)
        {
            APP_PRINT("\r\n[ERR] ff_stat API failed. Error code: %d", stdioGET_ERRNO());
            return;
        }

        /* Compare the number of bytes written with the file size */
        if (bytes_written != file_details.st_size)
        {
            APP_PRINT("\r\n[ERR] Written data size does not match the file size");
            return;
        }

        APP_PRINT(GREEN"\r\n%lu bytes of data written successfully to file %s"RESET,
                  (unsigned long)bytes_written, FILE_NAME);
    }
    else
    {
        APP_PRINT(GREEN"\r\nUSB device disconnected or not initialized after eject command"RESET);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function performs USB HMSC read operation.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void usb_read_operation(void)
{
    FF_Error_t ff_err = FF_ERR_NONE;
    FF_FILE * file_pointer = NULL;
    FF_Stat_t file_details;
    size_t items_read = RESET_VALUE;
    uint32_t bytes_read = RESET_VALUE;

    memset(&file_details, RESET_VALUE, sizeof(file_details));

    /* Verify that the USB device is still connected and mounted */
    if ((true == check_usb_connection(false, true)) && (true != s_usb_hmsc_close))
    {
        /* Open the file in read mode */
        file_pointer = ff_fopen((const char *)FILE_NAME, READ_MODE);
        if (NULL == file_pointer)
        {
            APP_PRINT("\r\n[ERR] ff_fopen API failed. Error code: %d", stdioGET_ERRNO());
            return;
        }

        APP_PRINT("\r\n\r\nUSB read operation started");

        /* Read data from the file */
        items_read = ff_fread(s_read_data, sizeof(s_read_data[RESET_VALUE]), DATA_BUFFER_SIZE, file_pointer);
        if (DATA_BUFFER_SIZE != items_read)
        {
            APP_PRINT("\r\n[ERR] ff_fread API failed. Error code: %d", stdioGET_ERRNO());
            (void)ff_fclose(file_pointer);
            handle_error(FSP_ERR_INVALID_DATA, "Failed to read from the file");
        }

        bytes_read = (uint32_t)(items_read * sizeof(s_read_data[RESET_VALUE]));

        /* Close the file after the read operation */
        ff_err = ff_fclose(file_pointer);
        if (FF_ERR_NONE != ff_err)
        {
            APP_PRINT("\r\n[ERR] ff_fclose API failed. Error code: %d", stdioGET_ERRNO());
            return;
        }

        /* Get the file information */
        ff_err = ff_stat((const char *)FILE_NAME, &file_details);
        if (FF_ERR_NONE != ff_err)
        {
            APP_PRINT("\r\n[ERR] ff_stat API failed. Error code: %d", stdioGET_ERRNO());
            return;
        }

        /* Compare the number of bytes read with the file size */
        if (bytes_read != file_details.st_size)
        {
            APP_PRINT("\r\n[ERR] Read data size does not match the file size");
            return;
        }

        APP_PRINT(GREEN"\r\n%lu bytes of data read successfully from file %s\r\n"RESET,
                  (unsigned long)bytes_read, FILE_NAME);

        /* Compare the written and read data */
        if (0 == memcmp(s_write_data, s_read_data, bytes_read))
        {
            APP_PRINT(GREEN"\r\nWrite and read data match"RESET);
        }
        else
        {
            APP_PRINT("\r\n[ERR] Write and read data do not match");
        }
    }
    else
    {
        APP_PRINT(GREEN"\r\nUSB device disconnected or not initialized after eject command"RESET);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function de-initializes USB HMSC on FreeRTOS+FAT for safe removal.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void usb_safely_eject(void)
{
    /* Check the USB device connection before de-initializing */
    if ((true == check_usb_connection(false, true)) && (true != s_usb_hmsc_close))
    {
        fsp_err_t err = disk_deinit(&s_disk);
        handle_error(err, "disk_deinit failed");

        err = fat_deinit();
        handle_error(err, "fat_deinit failed");

        APP_PRINT(GREEN"\r\n\r\nUSB device can be safely removed now"RESET);
        APP_PRINT("\r\nOr enter any character and press Enter to re-initialize it");
        APP_PRINT("\r\nUser input: ");

        /* Update the flags */
        s_usb_hmsc_close = true;
    }
    else
    {
        APP_PRINT(GREEN"\r\nUSB device disconnected or not initialized after eject command"RESET);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function updates the write buffer with data and clears the read buffer.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void update_buffer(void)
{
    for (size_t i = RESET_VALUE; i < DATA_BUFFER_SIZE; i++)
    {
        s_write_data[i] = ASCII_CHAR_A;
        s_read_data[i] = RESET_VALUE;
    }
}

/*******************************************************************************************************************//**
 * @brief          This function reads a line of user input from stdin and removes trailing line-ending characters.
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
        APP_PRINT("\r\n[ERR] %s", err_str);
        APP_PRINT("\r\nReturned Error Code: 0x%x", (unsigned int)err);
        uart_console_flush();
        (void)disk_deinit(&s_disk);
        (void)fat_deinit();
        __BKPT(0);
    }
}
