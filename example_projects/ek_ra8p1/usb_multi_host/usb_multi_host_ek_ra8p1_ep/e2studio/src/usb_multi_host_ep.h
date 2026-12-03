/***********************************************************************************************************************
 * File Name    : usb_multi_host_ep.h
 * Description  : Contains macros, variables, and functions used in usb_multi_host_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef USB_MULTI_HOST_EP_H_
#define USB_MULTI_HOST_EP_H_

#include <stdbool.h>
#include "r_usb_typedef.h"
#include "usb_common_thread.h"
#include "usb_hcdc_thread.h"
#include "usb_hmsc_thread.h"
#include "usb_multi_host_example_app.h"

/* Macros for common values */
#define RESET_VALUE                     (0x00)
#define NULL_CHAR                       ('\0')
#define KEY_SIZE_IN_BYTES               (64U)
#define BUFFER_SIZE                     (KEY_SIZE_IN_BYTES + 1U)

/* Macros for USB HCDC operations */
#define SET_LINE_CODING                 (USB_CDC_SET_LINE_CODING | USB_HOST_TO_DEV | USB_CLASS | USB_INTERFACE)
#define GET_LINE_CODING                 (USB_CDC_GET_LINE_CODING | USB_DEV_TO_HOST | USB_CLASS | USB_INTERFACE)
#define SET_CONTROL_LINE_STATE          (USB_CDC_SET_CONTROL_LINE_STATE | USB_HOST_TO_DEV | USB_CLASS | USB_INTERFACE)
#define LINE_CODING_LENGTH              (0x07U)
#define CDC_READ_DATA_LEN               (512U)
#define CDC_WRITE_DATA_LEN              (512U)
#define USB_CDC_WRITE                   (1U)

/* Macros for USB HMSC operations */
#define FILE_NAME                       "ra_usb.txt"
#define WRITE_MODE                      "w"
#define READ_MODE                       "r"
#define DATA_BUFFER_SIZE                (10U * 1024U)
#define ASCII_CHAR_A                    (65U)
#define USB_MSC_IGNORE                  (1U)
#define USB_MSC_FORMAT                  (2U)
#define USB_MSC_WRITE                   (3U)
#define USB_MSC_DELETE                  (4U)
#define USB_MSC_SAFELY_EJECT            (5U)
#define MIN_CLUSTERS_FAT16              (4085U)

/* Macros for USB event bits */
#define IS_CDC_DEVICE_CONNECTED         (1U << 1)
#define IS_MSC_DEVICE_CONNECTED         (1U << 2)
#define USB_MSC_CMD_COMPLETE            (1U << 3)
#define USB_COMPOSITE_DEVICE_ENABLE     (1U << 4)
#define ALL_BIT                         (0xFFFF)

/* Macros for menu selection */
#define MENU_INDEX_MAX                  (USB_MSC_SAFELY_EJECT)
#define MENU_INDEX_MIN                  (USB_CDC_WRITE)

/* Macros for user input */
#define BYTES_RECEIVED_ZERO             (0U)
#define INPUT_STATUS_NO_INPUT           (0U)
#define INPUT_STATUS_HAVE_INPUT         (1U)

/* Macros for FreeRTOS */
#define NO_WAIT_TIME                    (0U)
#define DELAY_200_TICK                  (200U)
#define NUM_OF_APP_CALLBACK             (2U)

/* Macros for terminal output */
#define GREEN                           "\033[1;32m"
#define RESET                           "\033[0m"

/* Macro for synchronized user input */
#define APP_GET_USER_INPUT()            ({\
                                        bool input_status = false;\
                                        if (xSemaphoreTake(g_user_input_semaphore, portMAX_DELAY))\
                                        {\
                                        input_status = handle_user_input();\
                                        xSemaphoreGive(g_user_input_semaphore);\
                                        vTaskDelay(10);\
                                        }\
                                        input_status;\
                                        })

/* Macro for synchronized terminal output */
#define APP_PRINT(fn_, ...)             ({\
                                        if (xSemaphoreTake(g_app_print_mutex, portMAX_DELAY))\
                                        {\
                                        printf((fn_), ##__VA_ARGS__);\
                                        xSemaphoreGive(g_app_print_mutex);\
                                        }\
                                        })

/* External variables */
extern TaskHandle_t usb_hcdc_thread;
extern TaskHandle_t usb_hmsc_thread;
extern usb_callback_t * g_usb_apl_callback[USB_NUM_USBIP];

/* Function declarations */
fsp_err_t fat_init(void);
fsp_err_t fat_deinit(void);
fsp_err_t media_init(rm_freertos_plus_fat_device_t * const p_device);
fsp_err_t disk_init(FF_Disk_t * const p_disk);
fsp_err_t disk_deinit(FF_Disk_t * const p_disk);
fsp_err_t usb_read(usb_ctrl_t * const p_api_ctrl, uint8_t * p_buf, uint32_t size, uint8_t destination);
fsp_err_t usb_write(usb_ctrl_t * const p_api_ctrl, uint8_t const * const p_buf, uint32_t size, uint8_t destination);
fsp_err_t usb_host_control_transfer(usb_ctrl_t * const p_api_ctrl, usb_setup_t * p_setup,
                                    uint8_t * p_buf, uint8_t device_address);

#endif /* USB_MULTI_HOST_EP_H_ */
