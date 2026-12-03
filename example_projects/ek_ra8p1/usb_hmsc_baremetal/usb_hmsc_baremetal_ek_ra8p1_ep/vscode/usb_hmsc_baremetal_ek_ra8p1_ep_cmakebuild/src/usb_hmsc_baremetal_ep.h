/***********************************************************************************************************************
 * File Name    : usb_hmsc_baremetal_ep.h
 * Description  : Contains declarations of data structures and functions used in usb_hmsc_baremetal_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef USB_HMSC_BAREMETAL_EP_H_
#define USB_HMSC_BAREMETAL_EP_H_

#include <stdbool.h>
#include "hal_data.h"

/* Macro for the reset value */
#define RESET_VALUE             (0x00)

/* Macro for the buffer size */
#define BUFFER_SIZE             (16U)

/* Macros for file operation */
#define WRITE_MODE              "w"
#define READ_MODE               "r"
#define FILE_ENTRY              "/"

/* Macros for operation value */
#define FILE_ITEM_COUNT         (1U)

/* Macros for file system configuration */
#define FILE_NAME               "test_file.txt"
#define BUFFER_SIZE_BYTES       (2048U)
#define PARTITION_NUMBER        (0U)

/* Enumeration for USB status */
typedef enum
{
    STATE_DATA_WRITE = 1,
    STATE_FILE_READ,
    STATE_FORMAT,
    STATE_REMOVE,
    STATE_RECONFIGURE,
    STATE_DETACH,
    STATE_USB_CONFIGURED
} state_t;

/* Function declarations */
fsp_err_t media_init(void);
fsp_err_t media_deinit(void);
fsp_err_t media_device_init(rm_freertos_plus_fat_device_t * const p_device);
fsp_err_t disk_init(FF_Disk_t * const p_disk);
fsp_err_t disk_deinit(FF_Disk_t * const p_disk);
fsp_err_t usb_get_event(usb_event_info_t * const p_event_info, usb_status_t * const p_event);

#endif /* USB_HMSC_BAREMETAL_EP_H_ */
