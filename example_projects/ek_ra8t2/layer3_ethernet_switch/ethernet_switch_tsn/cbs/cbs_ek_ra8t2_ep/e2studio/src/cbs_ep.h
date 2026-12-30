/***********************************************************************************************************************
 * File Name    : cbs_ep.h
 * Description  : Public interface for the reusable Credit-Based Shaper setup module.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef CBS_EP_H_
#define CBS_EP_H_

#include <stdbool.h>
#include <stdint.h>
#include "hal_data.h"
#include "cbs_config.h"

typedef struct st_cbs_class_info
{
    uint8_t  ipv_queue;
    uint8_t  queue_depth;
    uint16_t shaped_bandwidth_mbps;
    uint8_t  effective_bandwidth_percent;
    uint8_t  destination_mac[6];
} cbs_class_info_t;

typedef struct st_cbs_info
{
    uint8_t          use_case;
    bool             shaping_enabled;
    uint8_t          source_port;
    uint8_t          destination_port;
    uint8_t          class_count;
    fsp_err_t        cleanup_error;
    cbs_class_info_t classes[CBS_CLASS_COUNT];
} cbs_info_t;

/* Public functions declarations */
fsp_err_t cbs_init(cbs_profile_t const * p_profile, cbs_info_t * p_info);
fsp_err_t cbs_close(void);
fsp_err_t cbs_wait_links(cbs_profile_t const * p_profile);
fsp_err_t cbs_tx_queue_create(cbs_profile_t const * p_profile);
fsp_err_t cbs_send_frames(cbs_profile_t const * p_profile);
void      cbs_idle(void);
void      cbs_wait_for_input(void);

#endif /* CBS_EP_H_ */
