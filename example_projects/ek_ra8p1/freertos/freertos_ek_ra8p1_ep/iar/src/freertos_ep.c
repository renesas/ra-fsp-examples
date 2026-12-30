/***********************************************************************************************************************
 * File Name    : freertos_ep.c
 * Description  : Contains data structures and functions used in freertos_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "freertos_ep.h"

/* Flag to check Message Queue task completion */
volatile bool g_suspend_msqq_task = false;

/* Flag to suspend Semaphore task */
volatile bool g_suspend_semphr_task = false;

/*******************************************************************************************************************//**
 * @brief     This function handles timer interrupts for semaphore operations.
 * @param[in] p_args                    Pointer to timer callback argument.
 * @retval    None
 **********************************************************************************************************************/
void periodic_timer_semphr_cb(timer_callback_args_t *p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);

    /* Counter to track task suspend count */
    static uint8_t semphr_counter = RESET_VALUE;

    /* Variable is set to true if the priority of the unblocked task is higher
     * than that of the task that was running when the interrupt occurred */
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    /* Set the suspension flag after the configured number of timer interrupts */
    if (TASK_SUSPEND_COUNT == semphr_counter)
    {
        /* Set flag to suspend the Semaphore Task */
        g_suspend_semphr_task = true;
    }
    else
    {
        /* Release semaphore */
        xSemaphoreGiveFromISR(g_binary_semaphore, &xHigherPriorityTaskWoken);

        /* Increment counter to suspend task */
        semphr_counter++;
    }

    /* A context switch will be performed if xHigherPriorityTaskWoken is set to pdTRUE */
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/*******************************************************************************************************************//**
 * @brief     This function handles timer interrupts for Message Queue operations.
 * @param[in] p_args                    Pointer to callback argument.
 * @retval    None
 **********************************************************************************************************************/
void periodic_timer_msgq_cb(timer_callback_args_t *p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);

    /* Counter to track task suspend count */
    static uint8_t msgq_counter = RESET_VALUE;

    /* Variable is set to true if the priority of the unblocked task is higher
     * than that of the task that was running when the interrupt occurred */
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    /* Message sent to the queue from the timer callback */
    static msg_t message_to_task = {200, "Timer Callback"};

    /* Set the suspension flag after the configured number of timer interrupts */
    if (TASK_SUSPEND_COUNT == msgq_counter)
    {
        /* Set flag to suspend the Sender Task */
        g_suspend_msqq_task = true;
    }
    else
    {
        /* Send message to Message Queue */
        if (pdPASS == xQueueSendToBackFromISR(g_queue, &message_to_task, &xHigherPriorityTaskWoken))
        {
            /* Increment counter on successfully sending message */
            msgq_counter++;
        }
    }

    /* A context switch will be performed if xHigherPriorityTaskWoken is set to pdTRUE */
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}
