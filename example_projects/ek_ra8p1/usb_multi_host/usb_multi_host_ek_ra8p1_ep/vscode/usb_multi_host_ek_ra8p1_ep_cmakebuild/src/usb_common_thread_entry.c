/***********************************************************************************************************************
 * File Name    : usb_common_thread_entry.c
 * Description  : Contains the USB Common thread entry function.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2024 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "usb_multi_host_example_app.h"

/*******************************************************************************************************************//**
 * @brief     This function is the USB Common thread entry.
 * @param[in] pvParameters              Thread input parameter.
 * @retval    None.
 **********************************************************************************************************************/
void usb_common_thread_entry(void *pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);
    usb_common_thread_entry_run();
}
