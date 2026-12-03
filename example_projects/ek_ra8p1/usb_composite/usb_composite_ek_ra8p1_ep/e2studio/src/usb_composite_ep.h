/***********************************************************************************************************************
 * File Name    : usb_composite_ep.h
 * Description  : Contains macros, variables, and functions used in usb_composite_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef USB_COMPOSITE_EP_H_
#define USB_COMPOSITE_EP_H_

#include <stdbool.h>
#include "usb_composite_thread.h"

/* Macro for the reset value */
#define RESET_VALUE             (0x00)

/* Macro for the line coding length */
#define LINE_CODING_LENGTH      (0x07U)

/* Macro for the data length */
#define DATA_LEN                (512U)

/* Macro for the LED toggle delay in milliseconds */
#define TOGGLE_DELAY            (5U)

/* Remove the usb_pmsc driver related macros */
#undef STRG_SECTSIZE
#undef STRG_MEDIASIZE
#undef STRG_TOTALSECT
#undef RAMDISK_MEDIATYPE
#undef RAMDISK_SIGNATURE
#undef RAMDISK_CLSTSIZE
#undef RAMDISK_FATNUM

/* Macro for the sector size of the RAM disk - 512 bytes per sector */
#define STRG_SECTSIZE           (0x0200UL)

/* Macro for the media size of the RAM disk */
#define STRG_MEDIASIZE          (32UL * 1024UL)

/* Macro for the total number of sectors of the RAM disk */
#define STRG_TOTALSECT          (STRG_MEDIASIZE / STRG_SECTSIZE)

/* Macro for the media type of the RAM disk - Fixed media */
#define RAMDISK_MEDIATYPE       (0xF8U)

/* Macro for the boot signature of the RAM disk */
#define RAMDISK_SIGNATURE       (0xAA55U)

/* Macro for the cluster size of the RAM disk */
#define RAMDISK_CLSTSIZE        (0x01U)

/* Macro for the number of FATs of the RAM disk */
#define RAMDISK_FATNUM          (0x02U)

/* If the number of data areas of clusters is smaller than that of value 4085 (4096-11), it is FAT12.
 * If the number of data areas of clusters is smaller than that of value 65525 (65536-11), it is FAT16.
 * Otherwise it is FAT32 */
#if STRG_TOTALSECT < 4096
    /* Macro for the FAT length - FAT12 */
    #define RAMDISK_FATLENGTH   (0x155UL)
#else /* STRG_TOTALSECT < 4096 */
    #if STRG_TOTALSECT < 65536
        /* Macro for the FAT length - FAT16 */
        #define RAMDISK_FATLENGTH   (0x100UL)
    #else /* STRG_TOTALSECT < 65536 */
        /* Macro for the FAT length - FAT32 */
        #define RAMDISK_FATLENGTH   (0x80UL)
    #endif /* STRG_TOTALSECT < 65536 */
#endif /* STRG_TOTALSECT < 4096 */

/* Macro for the size of the FAT of the RAM disk in sectors */
#define RAMDISK_FATSIZE         (((STRG_TOTALSECT - 8) / RAMDISK_FATLENGTH) + 1)

/* Macro for the size of the root directory of the RAM disk in sectors */
#define RAMDISK_DIRSIZE         (16UL)

/* Macro for the alignment of the RAM disk base address - 4 KB */
#define ALIGN_4K                (4096U)

/* External variable - Defined in usb_composite_ep.c */
extern volatile bool g_err_flag;

/* External variable - Defined in custom_block_media.c */
extern const rm_block_media_api_t g_rm_block_media_on_user_media;

/* External variables - Defined in block_media_ram_disk_format_data.c */
extern const uint8_t g_ram_disk_boot_sector[];
extern const uint8_t g_usb_pmsc_table1[];
extern const uint8_t g_usb_pmsc_tablefat1[];
extern const uint8_t g_usb_pmsc_tablefat2[];
extern const uint8_t g_usb_pmsc_rootdir[];

/* External variables */
extern volatile bool g_blockmedia_complete_event;
extern const bsp_leds_t g_bsp_leds;
extern uint32_t __ddsc_RAM_END;

/* Function declarations */
fsp_err_t usb_init(void);
fsp_err_t usb_read(usb_ctrl_t * const p_api_ctrl, uint8_t * p_buf, uint32_t size, uint8_t destination);
fsp_err_t usb_write(usb_ctrl_t * const p_api_ctrl, uint8_t const * const p_buf, uint32_t size, uint8_t destination);
fsp_err_t usb_control_data_get(usb_ctrl_t * const p_api_ctrl, uint8_t * p_buf, uint32_t size);
fsp_err_t usb_control_data_set(usb_ctrl_t * const p_api_ctrl, uint8_t * p_buf, uint32_t size);
fsp_err_t usb_control_status_set(usb_ctrl_t * const p_api_ctrl, usb_setup_status_t status);
fsp_err_t led_toggle(void);
fsp_err_t queue_receive(usb_event_info_t ** pp_event);
void usb_deinit(void);
void r_usb_pmsc_block_media_event_callback(rm_block_media_callback_args_t * p_args);

#endif /* USB_COMPOSITE_EP_H_ */
