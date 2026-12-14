/***********************************************************************************************************************
 * File Name    : psfp_ep.h
 * Description  : Reusable PSFP (IEEE 802.1Qci) setup module.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef PSFP_EP_H_
#define PSFP_EP_H_

#include "hal_data.h"
#include "psfp_config.h"

/* Operating mode of the MSDU filter or single-bucket meter */
typedef enum e_psfp_ep_filter_mode
{
    PSFP_EP_FILTER_MODE_NORMAL   = 0,
    PSFP_EP_FILTER_MODE_THROTTLE = 1
} psfp_ep_filter_mode_t;

/* Public functions declarations */

/* Open the layer3 switch instance. */
fsp_err_t psfp_ep_open(void);

/* Close the layer3 switch instance. */
fsp_err_t psfp_ep_close(void);

/* Wait for link up; return any PHY error other than link down. */
fsp_err_t psfp_ep_wait_link(void);

/* Poll the layer3 switch link status of one port every 1 ms until the link is up; returns the first error. */
fsp_err_t psfp_ep_wait_port_link(uint32_t port);

/* Delay 1 ms while the example checks UART input. */
void psfp_ep_wait_for_input(void);

/* Configure the layer3 table and add the entry that forwards without PSFP filtering. */
fsp_err_t psfp_ep_init_table(void);

/* Clear the MSDU and meter error status for PSFP_CONFIG_FILTER_ID. */
fsp_err_t psfp_ep_clear_error_status(void);

/* Add the enabled stream entry with an MSDU filter in the given mode. */
fsp_err_t psfp_ep_set_msdu_filter(psfp_ep_filter_mode_t mode);

/* Add the enabled stream entry with a single-bucket meter (CIR = bandwidth_mbps) in the given mode. */
fsp_err_t psfp_ep_set_meter_single_bucket(psfp_ep_filter_mode_t mode, uint32_t bandwidth_mbps);

/* Add the enabled stream entry with a double-bucket meter (green CIR/CBS, yellow EIR/EBS), NORMAL mode. */
fsp_err_t psfp_ep_set_meter_double_bucket(uint32_t green_mbps, uint32_t yellow_mbps);

/* Build the UC2 test frame and create the Port 2 transmit descriptor queue. */
fsp_err_t psfp_ep_create_tx_queue(void);

/* Set the UC2 test frame size in bytes and rebuild the frame; the destination MAC is reset, so select the stream again. */
fsp_err_t psfp_ep_set_test_frame_size(uint32_t frame_size);

/* Queue one UC2 test frame on the Port 2 transmit descriptor queue. */
fsp_err_t psfp_ep_send_test_frame(void);

/* Delay PSFP_CONFIG_UC2_SEND_INTERVAL_US between UC2 test frames. */
void psfp_ep_wait_send_interval(void);

/* Point the UC2 test frame destination MAC at the disable entry (unfiltered stream). */
void psfp_ep_select_unfiltered_stream(void);

/* Point the UC2 test frame destination MAC at the enable entry (filtered stream). */
void psfp_ep_select_filtered_stream(void);

/* Set the PCP bits of the UC2 test frame S-tag. */
void psfp_ep_set_test_frame_pcp(uint8_t pcp);

/* Start the configured GPT and reset the UC2 elapsed-time counter. */
void psfp_ep_timer_start(void);

/* Return the milliseconds elapsed since psfp_ep_timer_start. */
uint32_t psfp_ep_timer_elapsed_ms(void);

#endif /* PSFP_EP_H_ */
