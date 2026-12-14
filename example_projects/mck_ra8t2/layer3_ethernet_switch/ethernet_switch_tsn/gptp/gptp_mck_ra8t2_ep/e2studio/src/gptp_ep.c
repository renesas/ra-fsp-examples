/***********************************************************************************************************************
 * File Name    : gptp_gm_ep.c
 * Description  : Grand Master ESWM initialization for RA8T2.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <string.h>
#include "gptp_ep.h"
#include "data_sets.h"
#include "bmca.h"
#include "board_mac.h"

/* Mean link delay threshold in nanoseconds; 5 us covers the measured MII delay. */
#define GPTP_MEAN_LINK_DELAY_THRESHOLD_NS (5000U)

extern uint8_t                           g_sync_state[];
extern st_domain_information_t           g_domains[];
extern st_master_selection_information_t g_master_selection[];

/* Non-static, defined in ra_gen/gptp_thread.c (external linkage, just not
 * declared in gptp_thread.h -- "do not edit" generated file, so declare our
 * own extern instead of adding to it). */
extern uint8_t g_ether0_mac_address[6];
extern uint8_t g_ether1_mac_address[6];

static volatile bool    s_gptp_ready       = false;
static volatile uint8_t s_local_priority1  = GPTP_DEFAULT_PRIORITY;
static volatile uint8_t s_boot_priority1   = GPTP_DEFAULT_PRIORITY;

static bool gptp_apply_local_priority(uint8_t priority1)
{
    uint8_t api_result;

    /* The public middleware setter calls port_state_selection(), so every
     * instance re-runs BMCA as soon as this function returns. */
    for (uint8_t i = 1; i <= NUMBER_OF_INSTANCES; i++)
    {
        api_result = set_priority_1(i, priority1);
        if ((err_successful != api_result) && (err_parameter_already_set != api_result))
        {
            return false;
        }

        /* update_priority1() re-runs BMCA, but a node that was already in
         * MASTER state keeps its selected flag. In that case middleware does
         * not restart the Announce timer even though priority1 just made this
         * node eligible for GM. Clear it and run selection once more so a
         * live RTT change immediately emits a fresh Announce. */
        for (uint8_t port = 0; port < NUMBER_OF_ETHERNET_PORTS; port++)
        {
            g_master_selection[i - 1U].selected[port] = false;
            g_master_selection[i - 1U].reselect[port] = true;
        }

        port_state_selection(i - 1U);
    }

    s_local_priority1 = priority1;
    return true;
}

static gptp_eswm_cfg_t  s_gptp_cfg;
static ether_api_t      s_rmac_api_tx_ts;
static ether_instance_t s_ether_wrapped[BSP_FEATURE_ETHER_NUM_CHANNELS];

/* Runs after every RMAC frame write of the gPTP middleware. Clears tx_timestamp_enable so only the frame the
 * middleware armed in gptp_write() (hw_adapt.c) is stamped; the middleware reads the TX timestamp after this returns. */
static fsp_err_t gptp_ep_ether_write(ether_ctrl_t * const p_ctrl, void * const p_buffer, uint32_t const frame_length)
{
    fsp_err_t err = g_ether_on_rmac.write(p_ctrl, p_buffer, frame_length);

    rmac_write_cfg_t clear_cfg = {.tx_timestamp_enable = 0,};
    R_RMAC_SetWriteConfig(p_ctrl, &clear_cfg);

    return err;
}

/* Builds the gPTP config used to open the middleware: a copy of g_gptp_eswm0_cfg whose Ethernet instances are copies
 * with the same p_ctrl/p_cfg and an RMAC api table whose write is gptp_ep_ether_write(). */
static void gptp_ep_prepare_wrapped_cfg(void)
{
    s_rmac_api_tx_ts       = g_ether_on_rmac;
    s_rmac_api_tx_ts.write = gptp_ep_ether_write;

    memcpy(&s_gptp_cfg, &g_gptp_eswm0_cfg, sizeof(s_gptp_cfg));
    for (uint8_t i = 0U; i < BSP_FEATURE_ETHER_NUM_CHANNELS; i++)
    {
        if (NULL != g_gptp_eswm0_cfg.p_ether_instances[i])
        {
            s_ether_wrapped[i]              = *g_gptp_eswm0_cfg.p_ether_instances[i];
            s_ether_wrapped[i].p_api        = &s_rmac_api_tx_ts;
            s_gptp_cfg.p_ether_instances[i] = &s_ether_wrapped[i];
        }
    }
}

/***********************************************************************************************************************
 *  Function Name: gptp_gm_init
 *  Description  : Derives this board's per-port MAC from its factory unique ID, initializes the gPTP ESWM instance,
 *                 and applies the default (non-GM-candidate) BMCA priority1. Does not force this node to be
 *                 Grandmaster -- see gptp_set_local_priority() / the RTT console's "gptp prio" command.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS   ESWM initialized and default priority applied.
 *                 Any other error code apart from FSP_SUCCESS.
 **********************************************************************************************************************/
fsp_err_t gptp_gm_init(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* One firmware image for every board: derive this board's MAC from its
     * factory unique ID instead of a per-project hardcoded value -- must run
     * BEFORE rm_gptp_eswm_init(), which opens the ether driver and reads
     * g_ether0_cfg.p_mac_address (== &g_ether0_mac_address) at that point. */
    board_mac_derive(g_ether0_mac_address, 0);
    board_mac_derive(g_ether1_mac_address, 1);

    /* Bring up the gPTP ESWM instance, with its Ethernet instances wrapped for TX timestamp clearing. */
    gptp_ep_prepare_wrapped_cfg();
    err = rm_gptp_eswm_init(&g_gptp_eswm0_ctrl, &s_gptp_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Instance 1 is this initialized GM; set each Ethernet port once. */
    for (uint16_t port = 1U; port <= NUMBER_OF_ETHERNET_PORTS; port++)
    {
        uint8_t const result = set_mean_link_delay_threshold(1U, port, GPTP_MEAN_LINK_DELAY_THRESHOLD_NS);
        if ((err_successful != result) && (err_parameter_already_set != result))
        {
            return FSP_ERR_INVALID_ARGUMENT;
        }
    }

    /* Do not force a priority here -- the Configurator's own priority1
     * default (set on the gPTP stack's "Domain" properties) already applies
     * once ESWM is initialized. Just read it back so RTT diagnostics report
     * the real value instead of assuming one. */
    uint8_t configured_priority1 = GPTP_DEFAULT_PRIORITY;
    (void) get_priority1(1, &configured_priority1);
    s_boot_priority1  = configured_priority1;
    s_local_priority1 = configured_priority1;
    s_gptp_ready = true;

    return err;
}
/***********************************************************************************************************************
* End of function gptp_gm_init.
***********************************************************************************************************************/

bool gptp_set_local_priority(uint8_t priority1)
{
    if (!s_gptp_ready)
    {
        return false;
    }

    return gptp_apply_local_priority(priority1);
}

uint8_t gptp_get_local_priority(void)
{
    return s_local_priority1;
}

/***********************************************************************************************************************
 *  Function Name: gptp_get_boot_priority
 *  Description  : Returns the priority1 value read from the Configurator during initialization.
 *  Arguments    : None.
 *  Return Value : The boot priority1 value.
 **********************************************************************************************************************/
uint8_t gptp_get_boot_priority(void)
{
    return s_boot_priority1;
}
/***********************************************************************************************************************
* End of function gptp_get_boot_priority.
***********************************************************************************************************************/

bool gptp_is_ready(void)
{
    return s_gptp_ready;
}

/***********************************************************************************************************************
 *  Function Name: gptp_service_tick
 *  Description  : Services the gPTP stack for one tick: keeps the link state current, processes one RX/TX/timer
 *                 cycle, and blocks until the next tick is due. Call this in a tight loop; it never returns early.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
void gptp_service_tick(void)
{
    /* Create ptp task. */
    rm_gptp_sys_freertos_create_ptp_task(g_gptp_eswm0_ctrl.p_cfg->p_gptp_sys_port_instance->p_ctrl);

    /* Create ptp message generation task. */
    rm_gptp_sys_freertos_create_ptp_message_gen_task(g_gptp_eswm0_ctrl.p_cfg->p_gptp_sys_port_instance->p_ctrl);

    /* Create ptp read task. */
    rm_gptp_sys_freertos_create_ptp_read_task(g_gptp_eswm0_ctrl.p_cfg->p_gptp_sys_port_instance->p_ctrl);
}
/***********************************************************************************************************************
* End of function gptp_service_tick.
***********************************************************************************************************************/

void gptp_get_status(gptp_status_t * p_status)
{
    uint8_t const   instance = 0;
    time_interval_t offset_raw = 0;

    (void) read_domain_number(instance, &p_status->domain);

    p_status->sync_state = g_sync_state[instance];
    p_status->priority1 = gptp_get_local_priority();
    p_status->p0_up = (IS_AS_CAPABLE == g_domains[instance].per_port[0].as_capable);
    p_status->p1_up = (IS_AS_CAPABLE == g_domains[instance].per_port[1].as_capable);
    p_status->wait_gm = ((SYNC_MASTER == p_status->sync_state) && (255U == p_status->priority1));
    p_status->offset_ns = 0;
    p_status->gm_clock_identity = g_domains[instance].this_clock;

    if (SYNC_SLAVE == p_status->sync_state)
    {
        (void) read_offset_from_master(instance, &offset_raw);
        p_status->offset_ns = (int32_t) (offset_raw / 65536LL);
        p_status->gm_clock_identity =
            g_master_selection[instance].gm_priority.system_identity.clock_identity;
    }
}
