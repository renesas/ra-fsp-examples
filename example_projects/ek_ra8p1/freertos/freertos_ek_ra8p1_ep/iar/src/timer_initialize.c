/***********************************************************************************************************************
 * File Name    : timer_initialize.c
 * Description  : Contains data structures and functions used in timer_initialize.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "freertos_ep.h"
#include "timer_initialize.h"

/*******************************************************************************************************************//**
 * @brief     This function initializes and starts the timer instance.
 * @param[in] p_timer_ctrl              Pointer to the timer instance control structure.
 * @param[in] p_timer_cfg               Pointer to the timer instance configuration structure.
 * @retval    FSP_SUCCESS               Initialized and started successfully.
 * @retval    Any other error codes     Failed to initialize or start.
 **********************************************************************************************************************/
fsp_err_t timer_init(TIMER_INSTANCE * p_timer_ctrl, const timer_cfg_t * p_timer_cfg)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Open the timer instance */
    err = TIMER_OPEN(p_timer_ctrl, p_timer_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Start the timer instance */
    err = TIMER_START(p_timer_ctrl);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function stops the timer instance.
 * @param[in] p_timer_ctrl              Pointer to the timer instance control structure.
 * @retval    FSP_SUCCESS               Stopped successfully.
 * @retval    Any other error codes     Failed to stop.
 **********************************************************************************************************************/
fsp_err_t timer_stop(TIMER_INSTANCE * p_timer_ctrl)
{
    fsp_err_t err = FSP_SUCCESS;

    err = TIMER_STOP(p_timer_ctrl);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function de-initializes the timer instance.
 * @param[in] p_timer_ctrl              Pointer to the timer instance control structure.
 * @retval    FSP_SUCCESS               De-initialized successfully.
 * @retval    Any other error codes     Failed to de-initialize.
 **********************************************************************************************************************/
fsp_err_t timer_deinit(TIMER_INSTANCE * p_timer_ctrl)
{
    fsp_err_t err = FSP_SUCCESS;

    if (p_timer_ctrl->open)
    {
        err = TIMER_CLOSE(p_timer_ctrl);
    }

    return err;
}
