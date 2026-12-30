/***********************************************************************************************************************
 * File Name    : freertos_example_app.h
 * Description  : Public interface for the FreeRTOS example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef FREERTOS_EXAMPLE_APP_H_
#define FREERTOS_EXAMPLE_APP_H_

#include "freertos_ep.h"

#define EP_VERSION      "1.0"

#define MODULE_NAME     "FreeRTOS Message Queue & Semaphore"

#define BANNER_INFO     "\r\n*******************************************************************************"\
                        "\r\n*   Renesas FSP Example Project for "MODULE_NAME" Module *"\
                        "\r\n*   Example Project Version %s                                               *"\
                        "\r\n*   Flex Software Pack Version %d.%d.%d                                          *"\
                        "\r\n*******************************************************************************"\
                        "\r\nRefer to readme.txt file for more details on Example Project and"\
                        "\r\nFSP User's Manual for more information about "MODULE_NAME" driver\r\n"

#define EP_INFO         "\r\nThe example project demonstrates the use of Message Queue and Semaphore between tasks and"\
                        "\r\ninterrupts. Message Queue is demonstrated both between tasks and between a task and an"\
                        "\r\ninterrupt. A timer periodically generates an interrupt every 1000 milliseconds."\
                        "\r\nFor the first few seconds, messages are shared between Sender Task, Receiver Task, and the"\
                        "\r\nMessage Queue ISR. The Receiver Task waits for messages from the queue and displays them"\
                        "\r\non the serial terminal as they are received. For the next few seconds, the Semaphore Task"\
                        "\r\nwaits for a semaphore to be released by the timer ISR. The timer ISR releases the semaphore"\
                        "\r\nevery 1000 milliseconds. All tasks run at the same priority level."

/* Single entry-point called in sender_task_thread_entry.c */
void sender_task_thread_entry_run(void);

/* Single entry-point called in receiver_task_thread_entry.c */
void receiver_task_thread_entry_run(void);

/* Single entry-point called in semaphore_task_thread_entry.c */
void semaphore_task_thread_entry_run(void);

#endif /* FREERTOS_EXAMPLE_APP_H_ */
