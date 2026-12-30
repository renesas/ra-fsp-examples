/***********************************************************************************************************************
 * File Name    : littlefs_qspi_ep.h
 * Description  : Contains macros, data structures, and functions used in littlefs_qspi_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2024 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef LITTLEFS_QSPI_EP_H_
#define LITTLEFS_QSPI_EP_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "hal_data.h"
#include "board_qspi.h"
#include "lfs.h"

/* Macro for the reset value */
#define RESET_VALUE                 (0x00)

/* Macro for the null char */
#define NULL_CHAR                   ('\0')

/* Macro for the size of the user input buffer */
#define USER_INPUT_BUFFER_SIZE      (16U)

/* Macro for the index of the error LED */
#define ERR_LED                     (0U)

/* Macros for the buffer sizes */
#define WRITE_BUFFER_SIZE           (10240U)
#define READ_BUFFER_SIZE            (10240U)
#define PRINT_BUFFER_SIZE           (1024U)

/* Macro for the size of one byte, used for the terminating null char of the print buffer */
#define ONE_BYTE                    (1U)

/* Macro for the file position used to move to the beginning of the file */
#define SEEK_VALUE                  (0U)

/* Macro for the size of each line written to the file */
#define WRITE_LINE_SIZE             (strlen(WRITE_LINE_TEXT))

/* Macros for the selections in the main menu */
#define SELECT_FLASH_OPERATION      (1U)
#define SELECT_DIR_OPERATION        (2U)
#define SELECT_FILE_OPERATION       (3U)

/* Macros for the selections in the flash menu */
#define SELECT_ERASE_ENTIRE_FLASH   (1U)
#define SELECT_ERASE_32KB_FLASH     (2U)
#define SELECT_FORMAT_FILE_SYSTEM   (3U)
#define SELECT_FLASH_GO_BACK        (4U)

/* Macros for the selections in the directory menu */
#define SELECT_CREATE_DIR           (1U)
#define SELECT_GET_DIR_PROPERTY     (2U)
#define SELECT_DELETE_DIR           (3U)
#define SELECT_DIR_GO_BACK          (4U)

/* Macros for the selections in the file menu */
#define SELECT_OPEN_FILE            (1U)
#define SELECT_WRITE_FILE           (2U)
#define SELECT_READ_FILE            (3U)
#define SELECT_DELETE_FILE          (4U)
#define SELECT_FILE_GO_BACK         (5U)

/* Enumeration for the user requests */
typedef enum e_request_event
{
    REQUEST_NONE = 0,
    REQUEST_ERASE_ENTIRE_QSPI,
    REQUEST_ERASE_32KB_QSPI,
    REQUEST_FILE_SYSTEM_FORMAT,
    REQUEST_DIR_CREATE,
    REQUEST_DIR_PROPERTY,
    REQUEST_DIR_DELETE,
    REQUEST_FILE_OPEN,
    REQUEST_FILE_WRITE,
    REQUEST_FILE_READ,
    REQUEST_FILE_DELETE
} request_event_t;

/* Enumeration for the menus */
typedef enum e_menu
{
    MENU_MAIN = 0,
    MENU_FLASH,
    MENU_DIR,
    MENU_FILE,
    MENU_MAX
} menu_t;

/* External variable */
extern const bsp_leds_t g_bsp_leds;

/* Function declarations */
int32_t littlefs_qspi_init(void);
void littlefs_qspi_deinit(void);

#endif /* LITTLEFS_QSPI_EP_H_ */
