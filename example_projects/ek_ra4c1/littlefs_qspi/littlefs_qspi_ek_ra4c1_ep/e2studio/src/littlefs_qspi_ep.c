/***********************************************************************************************************************
 * File Name    : littlefs_qspi_ep.c
 * Description  : Contains data structures and functions used in littlefs_qspi_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2024 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "littlefs_qspi_ep.h"

/***********************************************************************************************************************
 * Function Name: littlefs_qspi_init.
 * Description  : This function opens the LittleFS SPI flash driver and mounts the file system. The file system is
 *                formatted if it is not formatted or is corrupt.
 * Arguments    : None.
 * Return Value : LFS_ERR_OK                Initialized successfully.
 *                Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
int32_t littlefs_qspi_init(void)
{
    fsp_err_t err = FSP_SUCCESS;
    int32_t lfs_err = LFS_ERR_OK;

    /* Open the LittleFS SPI flash driver */
    err = RM_LITTLEFS_SPI_FLASH_Open(&g_rm_littlefs_ctrl, &g_rm_littlefs_cfg);
    if (FSP_SUCCESS != err)
    {
        return (int32_t) err;
    }

    /* Mount the file system */
    lfs_err = lfs_mount(&g_rm_littlefs_lfs, &g_rm_littlefs_lfs_cfg);
    if (LFS_ERR_OK != lfs_err)
    {
        /* The file system is not formatted or is corrupt, format it */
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
    }

    return lfs_err;
}
/***********************************************************************************************************************
 * End of function littlefs_qspi_init
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: littlefs_qspi_deinit.
 * Description  : This function unmounts the file system and closes the opened LittleFS SPI flash driver.
 * Arguments    : None.
 * Return Value : None.
 **********************************************************************************************************************/
void littlefs_qspi_deinit(void)
{
    /* De-initialize the opened LittleFS SPI flash module */
    if (g_rm_littlefs_ctrl.open)
    {
        lfs_unmount(&g_rm_littlefs_lfs);
        RM_LITTLEFS_SPI_FLASH_Close(&g_rm_littlefs_ctrl);
    }
}
/***********************************************************************************************************************
 * End of function littlefs_qspi_deinit
 **********************************************************************************************************************/
