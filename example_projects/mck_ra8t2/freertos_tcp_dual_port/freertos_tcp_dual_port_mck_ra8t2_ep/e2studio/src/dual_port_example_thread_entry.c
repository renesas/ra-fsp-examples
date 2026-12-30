/***********************************************************************************************************************
 * File Name    : dual_port_example_thread_entry.c
 * Description  : Contains the dual port example thread entry function.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "dual_port_example_app.h"

/*******************************************************************************************************************//**
 * @brief     This function is the dual port example thread entry.
 * @param[in] pvParameters              Thread input parameter.
 * @retval    None.
 **********************************************************************************************************************/
void dual_port_example_thread_entry(void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);
    dual_port_example_app_run();
}
