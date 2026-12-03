/***********************************************************************************************************************
 * File Name    : usb_composite_example_app.c
 * Description  : Example application layer for the USB Composite EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - usb_composite_thread_entry.c calls a single function: usb_composite_thread_entry_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdio.h>
#include <string.h>
#include "usb_composite_example_app.h"
#include "console/uart_console.h"

/* Private variables */
static uint8_t s_buf[DATA_LEN] = {RESET_VALUE};
static usb_event_info_t * sp_usb_event = NULL;
static bool s_usb_attached = false;
static usb_pcdc_linecoding_t s_line_coding;

/* Private functions */
static void process_usb_events(void);
static void usb_status_request(void);
static void handle_error(fsp_err_t err, const char * err_str);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the USB Composite thread.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void usb_composite_thread_entry_run(void)
{
    fsp_pack_version_t version = {RESET_VALUE};
    fsp_err_t err = FSP_SUCCESS;

    uint32_t status = uart_console_init();
    if (FSP_SUCCESS != status)
    {
        return;     /* UART failed to open - cannot print anything */
    }

    /* Get FSP version information */
    R_FSP_VersionGet(&version);

    /* Print the EP banner and information on the terminal */
    printf(BANNER_INFO, EP_VERSION, version.version_id_b.major, version.version_id_b.minor, version.version_id_b.patch);
    printf(EP_INFO);

    /* Open the USB module */
    err = usb_init();
    handle_error(err, "usb_init failed");
    printf("\r\n\r\nUSB opened successfully");

    while (true)
    {
        /* Handle error if sending the USB event to the queue failed */
        if (g_err_flag)
        {
            handle_error(FSP_ERR_ABORTED, "Failed to send USB event to the queue");
        }

        /* Check if the USB event is received */
        err = queue_receive(&sp_usb_event);
        handle_error(err, "queue_receive failed");

        /* Process the USB event */
        process_usb_events();

        vTaskDelay(1);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function processes USB events.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void process_usb_events(void)
{
    fsp_err_t err = FSP_SUCCESS;
    uint16_t request_type = (uint16_t)(sp_usb_event->setup.request_type & USB_BREQUEST);

    /* USB event received */
    switch (sp_usb_event->event)
    {
        /* Configured event */
        case USB_STATUS_CONFIGURED:
        {
            printf("\r\n\r\nUSB configured successfully");

            /* Read data from Tera Term */
            err = usb_read(&g_basic_ctrl, s_buf, DATA_LEN, USB_CLASS_PCDC);
            handle_error(err, "usb_read failed");
            break;
        }

        /* Write complete event */
        case USB_STATUS_WRITE_COMPLETE:
        {
            printf("\r\n\r\nUSB status: USB_STATUS_WRITE_COMPLETE");

            /* Do nothing if the USB is removed and not connected yet */
            if (s_usb_attached)
            {
                /* Read data from Tera Term */
                err = usb_read(&g_basic_ctrl, s_buf, DATA_LEN, USB_CLASS_PCDC);
                handle_error(err, "usb_read failed");
            }
            break;
        }

        /* Read complete event */
        case USB_STATUS_READ_COMPLETE:
        {
            printf("\r\n\r\nUSB status: USB_STATUS_READ_COMPLETE");

            /* Do nothing if the USB is removed and not connected yet */
            if (s_usb_attached)
            {
                /* Write the data read back from the MCU to Tera Term */
                err = usb_write(&g_basic_ctrl, s_buf, sp_usb_event->data_size, USB_CLASS_PCDC);
                handle_error(err, "usb_write failed");
            }
            break;
        }

        /* Receive class request */
        case USB_STATUS_REQUEST:
        {
            usb_status_request();
            break;
        }

        /* Request complete event */
        case USB_STATUS_REQUEST_COMPLETE:
        {
            if (USB_PCDC_SET_LINE_CODING == request_type)
            {
                printf("\r\n\r\nUSB status: USB_STATUS_REQUEST_COMPLETE\r\nRequest_Type: USB_PCDC_SET_LINE_CODING");
            }
            else if (USB_PCDC_GET_LINE_CODING == request_type)
            {
                printf("\r\n\r\nUSB status: USB_STATUS_REQUEST_COMPLETE\r\nRequest_Type: USB_PCDC_GET_LINE_CODING");
            }
            else
            {
                /* Do nothing */
            }
            break;
        }

        /* Detach and suspend events */
        case USB_STATUS_DETACH:
        case USB_STATUS_SUSPEND:
        {
            printf("\r\n\r\nUSB status: USB_STATUS_DETACH & USB_STATUS_SUSPEND");

            /* Reset the USB attached flag to indicate that the USB is removed */
            s_usb_attached = false;
            memset(s_buf, RESET_VALUE, sizeof(s_buf));
            break;
        }

        /* Resume event */
        case USB_STATUS_RESUME:
        {
            printf("\r\n\r\nUSB status: USB_STATUS_RESUME");

            /* Set the USB attached flag */
            s_usb_attached = true;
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
 * @brief     This function processes the USB status request.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void usb_status_request(void)
{
    fsp_err_t err = FSP_SUCCESS;
    uint16_t request_type = (uint16_t)(sp_usb_event->setup.request_type & USB_BREQUEST);

    /* Check for the specific CDC class request IDs */
    if (USB_PCDC_SET_LINE_CODING == request_type)
    {
        printf("\r\n\r\nUSB status: USB_STATUS_REQUEST\r\nRequest_Type: USB_PCDC_SET_LINE_CODING");

        /* Get the line coding of the class request */
        err = usb_control_data_get(&g_basic_ctrl, (uint8_t *)&s_line_coding, LINE_CODING_LENGTH);
        handle_error(err, "usb_control_data_get failed");
        printf("\r\nBitrate = %lu\r\nChar_Format = %u\r\nParity_Type = %u\r\nData_Bit = %u",
               (unsigned long)s_line_coding.dw_dte_rate, (unsigned int)s_line_coding.b_char_format,
               (unsigned int)s_line_coding.b_parity_type, (unsigned int)s_line_coding.b_data_bits);
    }
    else if (USB_PCDC_GET_LINE_CODING == request_type)
    {
        printf("\r\n\r\nUSB status: USB_STATUS_REQUEST\r\nRequest_Type: USB_PCDC_GET_LINE_CODING");

        /* Set the line coding of the class request */
        err = usb_control_data_set(&g_basic_ctrl, (uint8_t *)&s_line_coding, LINE_CODING_LENGTH);
        handle_error(err, "usb_control_data_set failed");
        printf("\r\nBitrate = %lu\r\nChar_Format = %u\r\nParity_Type = %u\r\nData_Bit = %u",
               (unsigned long)s_line_coding.dw_dte_rate, (unsigned int)s_line_coding.b_char_format,
               (unsigned int)s_line_coding.b_parity_type, (unsigned int)s_line_coding.b_data_bits);
    }
    else if (USB_PCDC_SET_CONTROL_LINE_STATE == request_type)
    {
        printf("\r\n\r\nUSB status: USB_STATUS_REQUEST\r\nRequest_Type: USB_PCDC_SET_CONTROL_LINE_STATE");

        /* Toggle the LED */
        err = led_toggle();
        handle_error(err, "led_toggle failed");

        /* Set the USB status as ACK response */
        err = usb_control_status_set(&g_basic_ctrl, USB_SETUP_STATUS_ACK);
        handle_error(err, "usb_control_status_set failed");
    }
    else
    {
        /* Do nothing */
    }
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
        usb_deinit();
        __BKPT(0);
    }
}
