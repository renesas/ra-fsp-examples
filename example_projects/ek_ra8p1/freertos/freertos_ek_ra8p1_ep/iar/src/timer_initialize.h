/***********************************************************************************************************************
 * File Name    : timer_initialize.h
 * Description  : Contains macros and functions used in timer_initialize.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef TIMER_INITIALIZE_H_
#define TIMER_INITIALIZE_H_

#include "hal_data.h"

#if (BSP_PERIPHERAL_TAU_PRESENT)
#define TIMER_INSTANCE                      tau_instance_ctrl_t
#define TIMER_OPEN(ctrl, cfg)               (R_TAU_Open((ctrl), (cfg)))
#define TIMER_START(ctrl)                   (R_TAU_Start((ctrl)))
#define TIMER_STOP(ctrl)                    (R_TAU_Stop((ctrl)))
#define TIMER_CLOSE(ctrl)                   (R_TAU_Close((ctrl)))
#elif (BSP_PERIPHERAL_GPT_PRESENT)
#define TIMER_INSTANCE                      gpt_instance_ctrl_t
#define TIMER_OPEN(ctrl, cfg)               (R_GPT_Open((ctrl), (cfg)))
#define TIMER_START(ctrl)                   (R_GPT_Start((ctrl)))
#define TIMER_STOP(ctrl)                    (R_GPT_Stop((ctrl)))
#define TIMER_CLOSE(ctrl)                   (R_GPT_Close((ctrl)))
#endif /* Specific timer */

/* Function declarations */
fsp_err_t timer_init(TIMER_INSTANCE * p_timer_ctrl, const timer_cfg_t * p_timer_cfg);
fsp_err_t timer_deinit(TIMER_INSTANCE * p_timer_ctrl);
fsp_err_t timer_stop(TIMER_INSTANCE * p_timer_ctrl);

#endif /* TIMER_INITIALIZE_H_ */
