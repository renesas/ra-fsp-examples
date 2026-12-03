/***********************************************************************************************************************
 * File Name    : console.h
 * Description  : Contains macros, data structures, and functions used in console.h.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#ifndef CONSOLE_H_
#define CONSOLE_H_

#include "console_thread.h"
#include "terminal.h"

/* Main menu selections */
#define SELECT_MEDIA_OPERATION          (1U)
#define SELECT_DIR_OPERATION            (2U)
#define SELECT_FILE_OPERATION           (3U)

/* Media operation menu selections */
#define SELECT_MEDIA_OPEN               (1U)
#define SELECT_MEDIA_PROPERTY           (2U)
#define SELECT_MEDIA_FORMAT             (3U)
#define SELECT_MEDIA_CLOSE              (4U)
#define SELECT_MEDIA_GO_BACK            (5U)

/* Directory operation menu selections */
#define SELECT_DIR_CREATE               (1U)
#define SELECT_DIR_PROPERTY             (2U)
#define SELECT_DIR_DELETE               (3U)
#define SELECT_DIR_GO_BACK              (4U)

/* File operation menu selections */
#define SELECT_FILE_CREATE              (1U)
#define SELECT_FILE_WRITE               (2U)
#define SELECT_FILE_READ                (3U)
#define SELECT_FILE_DELETE              (4U)
#define SELECT_FILE_GO_BACK             (5U)

/* Mask for FileX file system request event flags */
#define FILE_SYSTEM_REQUEST_MASK        (0x00001FFC)

/* Function declarations */
void console_thread_entry_run(void);

#endif /* CONSOLE_H_ */
