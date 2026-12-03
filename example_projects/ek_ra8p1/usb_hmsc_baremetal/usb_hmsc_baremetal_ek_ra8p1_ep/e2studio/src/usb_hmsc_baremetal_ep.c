/***********************************************************************************************************************
 * File Name    : usb_hmsc_baremetal_ep.c
 * Description  : Contains data structures and functions used in usb_hmsc_baremetal_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "usb_hmsc_baremetal_ep.h"

/* Private variables */
static bool s_media_initialized = false;
static bool s_disk_initialized = false;

/*******************************************************************************************************************//**
 * @brief     This function initializes the FreeRTOS+FAT media driver.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
fsp_err_t media_init(void)
{
    fsp_err_t err = FSP_SUCCESS;

    err = RM_FREERTOS_PLUS_FAT_Open(&g_rm_freertos_plus_fat0_ctrl, &g_rm_freertos_plus_fat0_cfg);
    if (FSP_SUCCESS == err)
    {
        s_media_initialized = true;
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function de-initializes the FreeRTOS+FAT media driver.
 * @param[in] None.
 * @retval    FSP_SUCCESS               De-initialized successfully.
 * @retval    Any other error codes     Failed to de-initialize.
 **********************************************************************************************************************/
fsp_err_t media_deinit(void)
{
    fsp_err_t err = FSP_SUCCESS;

    if (s_media_initialized)
    {
        err = RM_FREERTOS_PLUS_FAT_Close(&g_rm_freertos_plus_fat0_ctrl);
        if (FSP_SUCCESS == err)
        {
            s_media_initialized = false;
        }
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function initializes the media device.
 * @param[in] p_device                  Pointer to the media device structure.
 * @retval    FSP_SUCCESS               Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
fsp_err_t media_device_init(rm_freertos_plus_fat_device_t * const p_device)
{
    fsp_err_t err = FSP_SUCCESS;

    err = RM_FREERTOS_PLUS_FAT_MediaInit(&g_rm_freertos_plus_fat0_ctrl, p_device);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function initializes the disk.
 * @param[in] p_disk                    Pointer to the disk structure.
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
 * @brief     This function de-initializes the initialized disk.
 * @param[in] p_disk                    Pointer to the disk structure.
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
 * @brief     This function obtains completed USB related events.
 * @param[in] p_event_info              Pointer to the USB event information structure.
 * @param[in] p_event                   Pointer to the USB event status.
 * @retval    FSP_SUCCESS               Obtained successfully.
 * @retval    Any other error codes     Failed to obtain.
 **********************************************************************************************************************/
fsp_err_t usb_get_event(usb_event_info_t * const p_event_info, usb_status_t * const p_event)
{
    fsp_err_t err = FSP_SUCCESS;

    err = R_USB_EventGet((usb_ctrl_t *)p_event_info, p_event);

    return err;
}
