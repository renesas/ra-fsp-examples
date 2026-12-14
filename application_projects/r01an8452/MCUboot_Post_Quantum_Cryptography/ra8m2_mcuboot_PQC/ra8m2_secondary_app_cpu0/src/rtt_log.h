/***********************************************************************************************************************
 * File Name    : rtt_log.h
 * Description  : Contains macros interfaces used for printing logs use SEGGER RTT Viewer.
 ***********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#ifndef RTT_LOG_H_
#define RTT_LOG_H_

/* SEGGER RTT Enable Printing
 * To reduce application code size and ignore information from Segger RTT Viewer, please disable it*/
#define ENABLE_APP_PRINT       (1)

#if defined (ENABLE_APP_PRINT)

#define SECONDARY_APP_PRINT ("\r\nSECONDARY IMAGE CPU0 is running\r\n")

/* SEGGER RTT and error related headers */
#include "SEGGER_RTT/SEGGER_RTT.h"

#define SEGGER_INDEX            (0)

#define AP_VERSION              ("1.0.0")

#define APP_PRINT(fn_, ...)      (SEGGER_RTT_printf (SEGGER_INDEX,(fn_), ##__VA_ARGS__))

#endif

#endif /* RTT_LOG_H_ */
