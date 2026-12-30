/***********************************************************************************************************************
 * File Name    : semaphore_task_thread_entry.c
 * Description  : Contains the Semaphore Task thread entry function.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "freertos_example_app.h"

/*******************************************************************************************************************//**
 * @brief     This function is the Semaphore Task thread entry.
 * @param[in] pvParameters              Thread input parameter.
 * @retval    None.
 **********************************************************************************************************************/
void semaphore_task_thread_entry(void *pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);
    semaphore_task_thread_entry_run();
}
