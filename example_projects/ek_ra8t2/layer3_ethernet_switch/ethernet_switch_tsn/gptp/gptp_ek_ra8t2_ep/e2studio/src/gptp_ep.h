/***********************************************************************************************************************
 * File Name    : gptp_gm_ep.h
 * Description  : Public interface for Grand Master ESWM initialization.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef GPTP_EP_H_
#define GPTP_EP_H_

/* ---- Port configuration ---------------------------------------------------- */
/* Ethernet port this board runs gPTP on. Must match, in the RA Configurator:
 * - the RMAC instance "Channel" property,
 * - the slot the RMAC instance occupies in the gPTP ESWM "Ethernet" list,
 * - the slot the RMAC PHY instance occupies in the Layer3 Switch "Ethernet PHY" list.
 * The gPTP timer number of this port must be 0 (local clock), because the middleware
 * expects the hardware SFD capture in the Timer0 domain and converts it itself. */

/* ---- Includes -------------------------------------------------------------- */
#include <stdbool.h>
#include <stdint.h>
#include "hal_data.h"
#include "hw_adapt.h"
#include "r_ptp_configuration_api.h"
#include "r_ptp_diagnosis_api.h"
#include "sync_8021_as.h"
#include "gptp_thread.h"

#define STATUS_INTERVAL (5000U)  /* Limits status print frequency (ms). */

/* Fallback value only, used if reading back the middleware's own configured
 * default (DEFAULT_PRIORITY1 in data_sets.c, currently 248) ever fails.
 * gptp_gm_init() does not force a priority -- it just reads back whatever
 * the middleware/Configurator already applied; an operator changes it at
 * runtime with the RTT console's "gptp prio <0..255>" (or "gptp gm" /
 * "gptp auto"). */
#define GPTP_DEFAULT_PRIORITY (255)

typedef struct st_gptp_status
{
    uint8_t             domain;
    uint8_t             sync_state;
    uint8_t             priority1;
    int32_t             offset_ns;
    st_clock_identity_t gm_clock_identity;
    bool                p0_up;
    bool                p1_up;
    bool                wait_gm;
} gptp_status_t;


/* Public functions declarations */
fsp_err_t gptp_gm_init(void);
void gptp_service_tick(void);
void gptp_feature_start(void);
void gptp_get_status(gptp_status_t * p_status);

/** Changes priority1 for every local gPTP instance and immediately triggers
 *  BMCA reselection. A smaller value has higher Grand Master preference.
 *  Valid only after gptp_gm_init() has completed successfully. */
bool gptp_set_local_priority(uint8_t priority1);

/** Returns the currently applied local priority1. */
uint8_t gptp_get_local_priority(void);

/** Returns the priority1 value read from the Configurator during initialization. */
uint8_t gptp_get_boot_priority(void);

/** True once gptp_gm_init() has completed successfully. Polled by
 *  main_thread_entry() before reading per-port BMCA state for LwIP role
 *  detection -- selected_state[] is meaningless before ESWM is up. */
bool gptp_is_ready(void);

#endif /* GPTP_EP_H_ */
