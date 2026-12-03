/***********************************************************************************************************************
 * File Name    : usb_multi_host_ep.c
 * Description  : Contains data structures and functions used in usb_multi_host_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "usb_multi_host_ep.h"

/* Private variables */
static bool s_fat_initialized = false;
static bool s_disk_initialized = false;

/*******************************************************************************************************************//**
 * @brief     This function opens the FreeRTOS+FAT instance.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Opened successfully.
 * @retval    Any other error codes     Failed to open.
 **********************************************************************************************************************/
fsp_err_t fat_init(void)
{
    fsp_err_t err = FSP_SUCCESS;

    err = RM_FREERTOS_PLUS_FAT_Open(&g_rm_freertos_plus_fat0_ctrl, &g_rm_freertos_plus_fat0_cfg);
    if (FSP_SUCCESS == err)
    {
        s_fat_initialized = true;
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function de-initializes the FreeRTOS+FAT instance.
 * @param[in] None.
 * @retval    FSP_SUCCESS               De-initialized successfully.
 * @retval    Any other error codes     Failed to de-initialize.
 **********************************************************************************************************************/
fsp_err_t fat_deinit(void)
{
    fsp_err_t err = FSP_SUCCESS;

    if (s_fat_initialized)
    {
        err = RM_FREERTOS_PLUS_FAT_Close(&g_rm_freertos_plus_fat0_ctrl);
        if (FSP_SUCCESS == err)
        {
            s_fat_initialized = false;
        }
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function initializes the media device.
 * @param[in] p_device                  Pointer to the FreeRTOS+FAT device structure.
 * @retval    FSP_SUCCESS               Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
fsp_err_t media_init(rm_freertos_plus_fat_device_t * const p_device)
{
    fsp_err_t err = FSP_SUCCESS;

    err = RM_FREERTOS_PLUS_FAT_MediaInit(&g_rm_freertos_plus_fat0_ctrl, p_device);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function initializes the FreeRTOS+FAT disk.
 * @param[in] p_disk                    Pointer to the FreeRTOS+FAT disk structure.
 * @retval    FSP_SUCCESS               Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
fsp_err_t disk_init(FF_Disk_t * const p_disk)
{
    fsp_err_t err = FSP_SUCCESS;

    err = RM_FREERTOS_PLUS_FAT_DiskInit(&g_rm_freertos_plus_fat0_ctrl, &g_rm_freertos_plus_fat0_disk_cfg, p_disk);
    if (FSP_SUCCESS == err)
    {
        s_disk_initialized = true;
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function de-initializes the FreeRTOS+FAT disk.
 * @param[in] p_disk                    Pointer to the FreeRTOS+FAT disk structure.
 * @retval    FSP_SUCCESS               De-initialized successfully.
 * @retval    Any other error codes     Failed to de-initialize.
 **********************************************************************************************************************/
fsp_err_t disk_deinit(FF_Disk_t * const p_disk)
{
    fsp_err_t err = FSP_SUCCESS;

    if (s_disk_initialized)
    {
        err = RM_FREERTOS_PLUS_FAT_DiskDeinit(&g_rm_freertos_plus_fat0_ctrl, p_disk);
        if (FSP_SUCCESS == err)
        {
            s_disk_initialized = false;
        }
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function reads data from the USB device.
 * @param[in] p_api_ctrl                Pointer to the USB control structure.
 * @param[in] p_buf                     Pointer to the receive buffer.
 * @param[in] size                      Number of bytes to read.
 * @param[in] destination               USB device address.
 * @retval    FSP_SUCCESS               Read successfully.
 * @retval    Any other error codes     Failed to read.
 **********************************************************************************************************************/
fsp_err_t usb_read(usb_ctrl_t * const p_api_ctrl, uint8_t * p_buf, uint32_t size, uint8_t destination)
{
    fsp_err_t err = FSP_SUCCESS;

    err = R_USB_Read(p_api_ctrl, p_buf, size, destination);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function writes data to the USB device.
 * @param[in] p_api_ctrl                Pointer to the USB control structure.
 * @param[in] p_buf                     Pointer to the transmit buffer.
 * @param[in] size                      Number of bytes to write.
 * @param[in] destination               USB device address.
 * @retval    FSP_SUCCESS               Written successfully.
 * @retval    Any other error codes     Failed to write.
 **********************************************************************************************************************/
fsp_err_t usb_write(usb_ctrl_t * const p_api_ctrl, uint8_t const * const p_buf, uint32_t size, uint8_t destination)
{
    fsp_err_t err = FSP_SUCCESS;

    err = R_USB_Write(p_api_ctrl, p_buf, size, destination);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function performs a USB host control transfer.
 * @param[in] p_api_ctrl                Pointer to the USB control structure.
 * @param[in] p_setup                   Pointer to the USB setup structure.
 * @param[in] p_buf                     Pointer to the data buffer.
 * @param[in] device_address            USB device address.
 * @retval    FSP_SUCCESS               Completed successfully.
 * @retval    Any other error codes     Failed to complete.
 **********************************************************************************************************************/
fsp_err_t usb_host_control_transfer(usb_ctrl_t * const p_api_ctrl, usb_setup_t * p_setup,
                                    uint8_t * p_buf, uint8_t device_address)
{
    fsp_err_t err = FSP_SUCCESS;

    err = R_USB_HostControlTransfer(p_api_ctrl, p_setup, p_buf, device_address);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function is a callback for FreeRTOS+FAT and is triggered when a USB device is removed or inserted.
 * @param[in] p_args                    Pointer to the callback argument.
 * @retval    None.
 **********************************************************************************************************************/
void free_rtos_fat_callback(rm_freertos_plus_fat_callback_args_t * p_args)
{
    BaseType_t higher_priority_task_woken = pdFALSE;
    BaseType_t result;

    if (p_args->event & RM_FREERTOS_PLUS_FAT_EVENT_MEDIA_INSERTED)
    {
        result = xEventGroupSetBitsFromISR(g_usb_event_group, IS_MSC_DEVICE_CONNECTED, &higher_priority_task_woken);
        if (result != pdFAIL)
        {
            portYIELD_FROM_ISR(higher_priority_task_woken);
        }
    }

    if (p_args->event & RM_FREERTOS_PLUS_FAT_EVENT_MEDIA_REMOVED)
    {
        xEventGroupClearBits(g_usb_event_group, ALL_BIT & ~IS_CDC_DEVICE_CONNECTED);
    }
}
