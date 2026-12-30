/***********************************************************************************************************************
 * File Name    : freertos_example_app.c
 * Description  : Example application layer for the FreeRTOS EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - receiver_task_thread_entry.c calls a single function: receiver_task_thread_entry_run().
 *                - semaphore_task_thread_entry.c calls a single function: semaphore_task_thread_entry_run().
 *                - sender_task_thread_entry.c calls a single function: sender_task_thread_entry_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdio.h>
#include "freertos_example_app.h"
#include "timer_initialize.h"
#include "console/uart_console.h"

/* Private function */
static void handle_error(fsp_err_t err, const char * err_str);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the Sender Task Thread.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void sender_task_thread_entry_run(void)
{
    fsp_err_t err = FSP_SUCCESS;
    fsp_pack_version_t version = {RESET_VALUE};
    eTaskState task_state = (eTaskState)RESET_VALUE;
    msg_t message_to_task = {100, "Sender_Task"};
    TickType_t queue_wait_ticks = pdMS_TO_TICKS(WAIT_TIME);
    TickType_t last_execution_time;

    uint32_t status = uart_console_init();
    if (FSP_SUCCESS != status)
    {
        return;     /* UART failed to open — cannot print anything */
    }

    /* Get FSP version information */
    R_FSP_VersionGet(&version);

    /* Example project information printed on the terminal */
    printf(BANNER_INFO, EP_VERSION, version.version_id_b.major, version.version_id_b.minor, version.version_id_b.patch);
    printf(EP_INFO);

    /* Initialize the variable used by the call to vTaskDelayUntil() */
    last_execution_time = xTaskGetTickCount();

    /* Check the task state, if in running or ready state only,
     * suspend Semaphore task. Semaphore task will be resumed after
     * Message Queue task has completed execution */
    task_state = eTaskGetState(semaphore_task_thread);
    if ((eBlocked == task_state) || (eRunning == task_state) || (eReady == task_state))
    {
        vTaskSuspend(semaphore_task_thread);
    }

    printf("\r\n\r\n================== Message Queue Operation ==================\r\n");
    printf("\r\nSender Task: Starting g_periodic_timer_msgq timer");

    /* Start timer to send messages to the queue every second from the timer callback */
    err = timer_init(&g_periodic_timer_msgq_ctrl, &g_periodic_timer_msgq_cfg);
    handle_error(err, "timer_init for g_periodic_timer_msgq timer failed");

    while (true)
    {
        /* Check the suspension flag and continue sending messages every 500 ms until it is set */
        if (true != g_suspend_msqq_task)
        {
            /* Send message to back of Message Queue */
            if (pdPASS == xQueueSendToBack(g_queue, &message_to_task, queue_wait_ticks))
            {
                printf("\r\nSender Task: Message posted to queue successfully");
                printf("\r\nSender Task: Waiting for 500 ms");

                /* Block the task until the next 500 ms period */
                vTaskDelayUntil(&last_execution_time, WAIT_TIME);

                printf("\r\nSender Task: Resumed after 500 ms");
            }
        }
        else
        {
            /* Flush the message from the Queue before suspending the task */
            if (pdPASS == xQueueReset(g_queue))
            {
                printf("\r\nSender Task: Message queue reset");

                /* Stop the Message Queue timer before switching to the Semaphore Task */
                err = timer_stop(&g_periodic_timer_msgq_ctrl);
                handle_error(err, "timer_stop for g_periodic_timer_msgq timer failed");

                printf("\r\nSender Task: Timer stopped");

                err = timer_deinit(&g_periodic_timer_msgq_ctrl);
                handle_error(err, "timer_deinit for g_periodic_timer_msgq timer failed");

                vTaskSuspend(receiver_task_thread);
                printf("\r\nSender Task: Receiver Task suspended");

                /* Resume the Semaphore Task before suspending the current task */
                vTaskResume(semaphore_task_thread);
                printf("\r\nSender Task: Semaphore Task resumed");
                printf("\r\nSender Task: Sender Task suspended");

                /* Suspend the calling task */
                vTaskSuspend(RESET_VALUE);
            }
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the Receiver Task Thread.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void receiver_task_thread_entry_run(void)
{
    /* Message variable to receive message */
    msg_t message_from_task = {RESET_VALUE, (char *)NULL};

    while (true)
    {
        /* Wait for messages from the queue and print the received data */
        if (pdPASS == xQueueReceive(g_queue, &message_from_task, portMAX_DELAY))
        {
            printf("\r\n\r\nReceiver Task: Message received successfully");
            printf("\r\nData: %d", message_from_task.data);
            printf("\r\nSender: %s", message_from_task.task_name);
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the Semaphore Task Thread.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void semaphore_task_thread_entry_run(void)
{
    fsp_err_t err = FSP_SUCCESS;
    TickType_t semphr_wait_ticks = pdMS_TO_TICKS(WAIT_TIME);

    printf("\r\n\r\n==================== Semaphore Operation ====================\r\n");
    printf("\r\nSemaphore Task: Starting g_periodic_timer_sem timer");

    /* Start timer to release the semaphore every second */
    err = timer_init(&g_periodic_timer_sem_ctrl, &g_periodic_timer_sem_cfg);
    handle_error(err, "timer_init for g_periodic_timer_sem timer failed");

    while (true)
    {
        if (true != g_suspend_semphr_task)
        {
            printf("\r\nSemaphore Task: Waiting for timer ISR to release semaphore");

            if (pdPASS == xSemaphoreTake(g_binary_semaphore, semphr_wait_ticks))
            {
                printf("\r\nSemaphore Task: Acquired semaphore successfully\r\n");
            }
        }
        else
        {
            /* Stop the timer */
            err = timer_stop(&g_periodic_timer_sem_ctrl);
            handle_error(err, "timer_stop for g_periodic_timer_sem timer failed");

            printf("\r\nSemaphore Task: Timer stopped");

            err = timer_deinit(&g_periodic_timer_sem_ctrl);
            handle_error(err, "timer_deinit for g_periodic_timer_sem timer failed");

            printf("\r\nSemaphore Task: Suspending Semaphore Task");

            printf("\r\n\r\n=================== Application Completion ===================\r\n");
            printf("\r\nApplication completed. Restart to run the application again\r\n");

            /* Suspend the calling task */
            vTaskSuspend(RESET_VALUE);
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     This function handles an error by printing error message and code, de-initializing the related modules,
 *            and entering a trap state.
 * @param[in] err                       Error code.
 * @param[in] err_str                   Error message.
 * @retval    None.
 **********************************************************************************************************************/
static void handle_error(fsp_err_t err, const char * err_str)
{
    if (FSP_SUCCESS != err)
    {
        printf("\r\n[ERR] %s", err_str);
        printf("\r\nReturned Error Code: 0x%x", (unsigned int)err);
        uart_console_flush();
        (void)timer_deinit(&g_periodic_timer_msgq_ctrl);
        (void)timer_deinit(&g_periodic_timer_sem_ctrl);
        __BKPT(0);
    }
}
