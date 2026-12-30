/***********************************************************************************************************************
 * File Name    : freertos_ep.h
 * Description  : Contains macros, data structures, and functions used in freertos_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef FREERTOS_EP_H_
#define FREERTOS_EP_H_

#include <stdbool.h>
#include "receiver_task_thread.h"
#include "semaphore_task_thread.h"
#include "sender_task_thread.h"

/* Macro for the reset value */
#define RESET_VALUE                 (0x00)

/* Macro for task wait time in milliseconds */
#define WAIT_TIME                   (500U)

/* Macro for the number of timer interrupts before task suspension */
#define TASK_SUSPEND_COUNT          (10U)

/* Structure for message queue data */
typedef struct
{
    uint8_t data;
    char *task_name;
} msg_t;

/* External variables */
extern TaskHandle_t receiver_task_thread;
extern TaskHandle_t semaphore_task_thread;
extern volatile bool g_suspend_msqq_task;
extern volatile bool g_suspend_semphr_task;

#endif /* FREERTOS_EP_H_ */
