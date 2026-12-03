/***********************************************************************************************************************
 * File Name    : custom_block_media.c
 * Description  : Contains the custom block media (RAM disk) functions used by the USB PMSC module.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <string.h>
#include "usb_composite_ep.h"

/* Private variable */
static uint32_t s_ram_disk_base_address = RESET_VALUE;

/* Private functions */
/* These API signatures (input parameters for all these APIs) are standard signatures for block media driver
 * and used in this driver (block media custom driver) to maintain compatibility with the original block media APIs */
static fsp_err_t RM_BLOCK_MEDIA_RAM_Open(rm_block_media_ctrl_t * const p_ctrl,
                                         rm_block_media_cfg_t const * const p_cfg);
static fsp_err_t RM_BLOCK_MEDIA_RAM_MediaInit(rm_block_media_ctrl_t * const p_ctrl);
static fsp_err_t RM_BLOCK_MEDIA_RAM_Read(rm_block_media_ctrl_t * const p_ctrl, uint8_t * const p_dest_address,
                                         uint32_t const block_address, uint32_t const num_blocks);
static fsp_err_t RM_BLOCK_MEDIA_RAM_Write(rm_block_media_ctrl_t * const p_ctrl, uint8_t const * const p_src_address,
                                          uint32_t const block_address, uint32_t const num_blocks);
static fsp_err_t RM_BLOCK_MEDIA_RAM_Erase(rm_block_media_ctrl_t * const p_ctrl, uint32_t const block_address,
                                          uint32_t const num_blocks);
static fsp_err_t RM_BLOCK_MEDIA_RAM_StatusGet(rm_block_media_ctrl_t * const p_api_ctrl,
                                              rm_block_media_status_t * const p_status);
static fsp_err_t RM_BLOCK_MEDIA_RAM_InfoGet(rm_block_media_ctrl_t * const p_ctrl,
                                            rm_block_media_info_t * const p_info);
static fsp_err_t RM_BLOCK_MEDIA_RAM_Close(rm_block_media_ctrl_t * const p_ctrl);

/* Global variable */
const rm_block_media_api_t g_rm_block_media_on_user_media =
{
    .open       = RM_BLOCK_MEDIA_RAM_Open,
    .mediaInit  = RM_BLOCK_MEDIA_RAM_MediaInit,
    .read       = RM_BLOCK_MEDIA_RAM_Read,
    .write      = RM_BLOCK_MEDIA_RAM_Write,
    .erase      = RM_BLOCK_MEDIA_RAM_Erase,
    .infoGet    = RM_BLOCK_MEDIA_RAM_InfoGet,
    .statusGet  = RM_BLOCK_MEDIA_RAM_StatusGet,
    .close      = RM_BLOCK_MEDIA_RAM_Close,
};

/*******************************************************************************************************************//**
 * @brief     This function opens the RAM disk and copies the FAT file system format data to it.
 * @param[in] p_ctrl                    Pointer to the control structure.
 * @param[in] p_cfg                     Pointer to a configuration structure.
 * @retval    FSP_SUCCESS               Opened successfully.
 **********************************************************************************************************************/
static fsp_err_t RM_BLOCK_MEDIA_RAM_Open(rm_block_media_ctrl_t * const p_ctrl, rm_block_media_cfg_t const * const p_cfg)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);
    FSP_PARAMETER_NOT_USED(p_cfg);
    uint32_t adr = RESET_VALUE;

    /* Update the SRAM media address and copy the boot sector data to it */
    s_ram_disk_base_address = (uint32_t)&(__ddsc_RAM_END);
    s_ram_disk_base_address = (s_ram_disk_base_address + (ALIGN_4K - 1U)) & (uint32_t)~(ALIGN_4K - 1U);
    adr = s_ram_disk_base_address;
    memcpy((void *)adr, (void *)&g_ram_disk_boot_sector, STRG_SECTSIZE);

    /* Update the SRAM media address and copy the usb_pmsc table data to it */
    adr += (STRG_SECTSIZE);
    memcpy((void *)adr, (void *)&g_usb_pmsc_table1, STRG_SECTSIZE);

    /* Update the SRAM media address and copy the usb_pmsc FAT1 table data to it */
    adr += (STRG_SECTSIZE);
    memcpy((void *)adr, (void *)&g_usb_pmsc_tablefat1, (STRG_SECTSIZE * RAMDISK_FATSIZE));

    /* Update the SRAM media address and copy the usb_pmsc FAT2 table data to it */
    adr += (STRG_SECTSIZE * RAMDISK_FATSIZE);
    memcpy((void *)adr, (void *)&g_usb_pmsc_tablefat2, (STRG_SECTSIZE * RAMDISK_FATSIZE));

    /* Update the SRAM media address and copy the usb_pmsc root directory data to it */
    adr += (STRG_SECTSIZE * RAMDISK_FATSIZE);
    memcpy((void *)adr, (void *)&g_usb_pmsc_rootdir, (STRG_SECTSIZE * RAMDISK_DIRSIZE));

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief     This function initializes the RAM disk. It does not block because no initialization is required.
 * @param[in] p_ctrl                    Pointer to the control structure.
 * @retval    FSP_SUCCESS               Initialized successfully.
 **********************************************************************************************************************/
static fsp_err_t RM_BLOCK_MEDIA_RAM_MediaInit(rm_block_media_ctrl_t * const p_ctrl)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);

    /* Set the block media complete event flag */
    g_blockmedia_complete_event = true;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief      This function reads data from the RAM disk.
 * @param[in]  p_ctrl                   Pointer to the control structure.
 * @param[out] p_dest_address           Pointer to the buffer storing the data read.
 * @param[in]  block_address            Block address to start reading from.
 * @param[in]  num_blocks               Number of blocks to read.
 * @retval     FSP_SUCCESS              Read successfully.
 **********************************************************************************************************************/
static fsp_err_t RM_BLOCK_MEDIA_RAM_Read(rm_block_media_ctrl_t * const p_ctrl, uint8_t * const p_dest_address,
                                         uint32_t const block_address, uint32_t const num_blocks)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);

    /* Copy the block from the specified RAM disk block address to the read buffer */
    memcpy(p_dest_address, (void *)(s_ram_disk_base_address + (block_address * STRG_SECTSIZE)),
           (STRG_SECTSIZE * num_blocks));

    /* Set the block media complete event flag */
    g_blockmedia_complete_event = true;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief     This function writes data to the RAM disk.
 * @param[in] p_ctrl                    Pointer to the control structure.
 * @param[in] p_src_address             Pointer to the buffer storing the data to write.
 * @param[in] block_address             Block address to start writing to.
 * @param[in] num_blocks                Number of blocks to write.
 * @retval    FSP_SUCCESS               Written successfully.
 **********************************************************************************************************************/
static fsp_err_t RM_BLOCK_MEDIA_RAM_Write(rm_block_media_ctrl_t * const p_ctrl, uint8_t const * const p_src_address,
                                          uint32_t const block_address, uint32_t const num_blocks)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);

    /* Copy the block from the write buffer to the appropriate block address in the RAM disk */
    memcpy((void *)(s_ram_disk_base_address + (block_address * STRG_SECTSIZE)), p_src_address,
           (STRG_SECTSIZE * num_blocks));

    /* Set the block media complete event flag */
    g_blockmedia_complete_event = true;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief     This function erases sectors of the RAM disk. It does nothing because no erase is required.
 * @param[in] p_ctrl                    Pointer to the control structure.
 * @param[in] block_address             Block address to start erasing from.
 * @param[in] num_blocks                Number of blocks to erase.
 * @retval    FSP_SUCCESS               Erase requested successfully.
 **********************************************************************************************************************/
static fsp_err_t RM_BLOCK_MEDIA_RAM_Erase(rm_block_media_ctrl_t * const p_ctrl, uint32_t const block_address,
                                          uint32_t const num_blocks)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);
    FSP_PARAMETER_NOT_USED(block_address);
    FSP_PARAMETER_NOT_USED(num_blocks);

    /* Set the block media complete event flag */
    g_blockmedia_complete_event = true;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief      This function gets the status of the RAM disk.
 * @param[in]  p_api_ctrl               Pointer to the control structure.
 * @param[out] p_status                 Pointer to the structure storing the status.
 * @retval     FSP_SUCCESS              Got successfully.
 **********************************************************************************************************************/
static fsp_err_t RM_BLOCK_MEDIA_RAM_StatusGet(rm_block_media_ctrl_t * const p_api_ctrl,
                                              rm_block_media_status_t * const p_status)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);

    /* Update the block media driver current status */
    p_status->media_inserted = true;
    p_status->initialized    = true;
    p_status->busy           = false;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief      This function gets the information of the RAM disk.
 * @param[in]  p_ctrl                   Pointer to the control structure.
 * @param[out] p_info                   Pointer to the structure storing the information.
 * @retval     FSP_SUCCESS              Got successfully.
 **********************************************************************************************************************/
static fsp_err_t RM_BLOCK_MEDIA_RAM_InfoGet(rm_block_media_ctrl_t * const p_ctrl, rm_block_media_info_t * const p_info)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);

    /* Update the block media driver information */
    p_info->sector_size_bytes = STRG_SECTSIZE;
    p_info->num_sectors       = STRG_TOTALSECT;
    p_info->reentrant         = false;
    p_info->write_protected   = false;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief     This function closes the RAM disk.
 * @param[in] p_ctrl                    Pointer to the control structure.
 * @retval    FSP_SUCCESS               Closed successfully.
 **********************************************************************************************************************/
static fsp_err_t RM_BLOCK_MEDIA_RAM_Close(rm_block_media_ctrl_t * const p_ctrl)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);

    return FSP_SUCCESS;
}
