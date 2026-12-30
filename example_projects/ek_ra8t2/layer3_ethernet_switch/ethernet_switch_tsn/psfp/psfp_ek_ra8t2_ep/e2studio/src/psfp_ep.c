/***********************************************************************************************************************
 * File Name    : psfp_ep.c
 * Description  : Reusable PSFP setup module. Calls FSP APIs, checks and returns error status, prints nothing.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdbool.h>
#include <string.h>
#include "psfp_ep.h"

/* Private functions declarations */
static void psfp_ep_fill_entry(layer3_switch_table_entry_t * p_entry, uint8_t * p_destination_mac);
static uint32_t psfp_ep_rate_generate(double data_rate_mbps, uint8_t eswclk_mhz);
static void psfp_ep_build_test_frame(void);

/* Layer3 table ports; all use TAG_BASED ingress and SC_TAG egress */
static const uint8_t s_table_port_list[] =
{
    PSFP_CONFIG_SOURCE_PORT,
    PSFP_CONFIG_DESTINATION_PORT,
    PSFP_CONFIG_CPU_PORT,
};

static layer3_switch_table_cfg_t   s_table_cfg;
static layer3_switch_table_entry_t s_disable_table_entry;
static layer3_switch_table_entry_t s_enable_table_entry;
/* PSFP filter configs referenced by s_enable_table_entry */
static layer3_switch_psfp_msdu_filter_cfg_t  s_psfp_msdu_filter_cfg;
static layer3_switch_psfp_meter_filter_cfg_t s_psfp_meter_filter_cfg;

/* UC2 test frame buffer and Port 2 transmit descriptor queue */
#define PSFP_EP_TX_DESC_NUM               (1U)
static const uint8_t                        s_uc2_source_mac[6] = {PSFP_CONFIG_UC2_SOURCE_MAC_BYTES};
static uint8_t                              s_test_frame[PSFP_CONFIG_UC2_MAX_FRAME_SIZE];
static uint32_t                             s_test_frame_size = PSFP_CONFIG_UC2_FRAME_SIZE;
static layer3_switch_tx_descriptor_t s_tx_desc[PSFP_EP_TX_DESC_NUM + 1U];
static uint32_t                             s_tx_queue_index;
static layer3_switch_descriptor_queue_cfg_t s_tx_queue_cfg =
{
    .descriptor_format    = LAYER3_SWITCH_DISCRIPTOR_FORMTAT_EXTENDED,
    .type                 = LAYER3_SWITCH_QUEUE_TYPE_TX,
    .write_back_mode      = LAYER3_SWITCH_WRITE_BACK_MODE_FULL,
    .p_descriptor_array   = s_tx_desc,
    .array_length         = PSFP_EP_TX_DESC_NUM + 1U,
    .rx_timestamp_storage = LAYER3_SWITCH_RX_TIMESTAMP_STORAGE_DISABLE,
    .ports                = LAYER3_SWITCH_PORT_BITMASK_PORT2,
};

/* UC2 elapsed time in milliseconds */
static volatile uint32_t s_timer_ms_count = 0U;
static bool               s_timer_opened   = false;

/***********************************************************************************************************************
 *  Function Name: psfp_ep_open
 *  Description  : Opens the layer3 switch instance.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS     Layer3 switch opened.
 *                 Any other error code from R_LAYER3_SWITCH_Open.
 **********************************************************************************************************************/
fsp_err_t psfp_ep_open(void)
{
    return R_LAYER3_SWITCH_Open(&g_layer3_switch0_ctrl, &g_layer3_switch0_cfg);
}
/***********************************************************************************************************************
* End of function psfp_ep_open.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_close
 *  Description  : Closes the layer3 switch driver so the next psfp_ep_open succeeds.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS     Layer3 switch closed.
 *                 Any other error code from R_LAYER3_SWITCH_Close.
 **********************************************************************************************************************/
fsp_err_t psfp_ep_close(void)
{
    return R_LAYER3_SWITCH_Close(&g_layer3_switch0_ctrl);
}
/***********************************************************************************************************************
* End of function psfp_ep_close.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_wait_link
 *  Description  : Polls the RMAC PHY every 1 ms until the link is up or a non-link error occurs.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS     Link is up.
 *                 Any other error code from R_RMAC_PHY_LinkStatusGet.
 **********************************************************************************************************************/
fsp_err_t psfp_ep_wait_link(void)
{
    fsp_err_t err = R_RMAC_PHY_LinkStatusGet(&g_rmac_phy0_ctrl);

    while (FSP_ERR_ETHER_PHY_ERROR_LINK == err)
    {
        R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MILLISECONDS);
        err = R_RMAC_PHY_LinkStatusGet(&g_rmac_phy0_ctrl);
    }
    return err;
}
/***********************************************************************************************************************
* End of function psfp_ep_wait_link.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_wait_port_link
 *  Description  : Polls the layer3 switch link status of one port every 1 ms until the link is up.
 *  Arguments    : port            Switch port number to wait for.
 *  Return Value : FSP_SUCCESS     Link is up.
 *                 Any other error code from R_LAYER3_SWITCH_LinkStatusCheck.
 **********************************************************************************************************************/
fsp_err_t psfp_ep_wait_port_link(uint32_t port)
{
    fsp_err_t                           err;
    layer3_switch_target_port_bitmaps_t port_bitmaps;
    ether_switch_link_status_bitmaps_t  link_status_bitmaps;

    memset(&port_bitmaps, 0, sizeof(port_bitmaps));
    memset(&link_status_bitmaps, 0, sizeof(link_status_bitmaps));
    port_bitmaps.ports[0] = (1U << port);

    err = R_LAYER3_SWITCH_LinkStatusCheck(&g_layer3_switch0_ctrl, &port_bitmaps, &link_status_bitmaps);
    while ((FSP_SUCCESS == err) && (0U == (link_status_bitmaps.link_status[0] & (1U << port))))
    {
        R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MILLISECONDS);
        err = R_LAYER3_SWITCH_LinkStatusCheck(&g_layer3_switch0_ctrl, &port_bitmaps, &link_status_bitmaps);
    }

    return err;
}
/***********************************************************************************************************************
* End of function psfp_ep_wait_port_link.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_wait_for_input
 *  Description  : Delays 1 ms while the example checks UART input.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
void psfp_ep_wait_for_input(void)
{
    R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MILLISECONDS);
}
/***********************************************************************************************************************
* End of function psfp_ep_wait_for_input.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_init_table
 *  Description  : Clears the table state, configures the layer3 table, adds the entry without PSFP filtering and
 *                 prepares the PSFP entry that the setters below update.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS     Table configured and disable entry added.
 *                 Any other error code from R_LAYER3_SWITCH_ConfigureTable or R_LAYER3_SWITCH_AddTableEntry.
 **********************************************************************************************************************/
fsp_err_t psfp_ep_init_table(void)
{
    fsp_err_t err = FSP_SUCCESS;
    uint32_t  i;

    memset(&s_table_cfg, 0, sizeof(s_table_cfg));
    memset(&s_disable_table_entry, 0, sizeof(s_disable_table_entry));
    memset(&s_enable_table_entry, 0, sizeof(s_enable_table_entry));

    /* Set forwarding rule and enable the layer3 table on the table ports */
    s_table_cfg.unsecure_entry_maximum_num = PSFP_CONFIG_ENTRY_MAX_NUM;
    s_table_cfg.vlan_mode = LAYER3_SWITCH_VLAN_MODE_SC_TAG;

    for (i = 0U; i < (sizeof(s_table_port_list) / sizeof(s_table_port_list[0])); i++)
    {
        s_table_cfg.port_cfg_list[s_table_port_list[i]].vlan_ingress_mode         = LAYER3_SWITCH_VLAN_INGRESS_MODE_TAG_BASED;
        s_table_cfg.port_cfg_list[s_table_port_list[i]].vlan_egress_mode          = LAYER3_SWITCH_VLAN_EGRESS_MODE_SC_TAG;
        s_table_cfg.port_cfg_list[s_table_port_list[i]].layer3_table_enable       = true;
        s_table_cfg.port_cfg_list[s_table_port_list[i]].layer3_ipv4_filter_enable = true;
    }

    s_table_cfg.l3_stream_filter_cfg.filter_field_bitmask = (LAYER3_SWITCH_L3_FILTER_BITMASK_MAC_DESTINATION |
                                                             LAYER3_SWITCH_L3_FILTER_BITMASK_PROTOCOL |
                                                             LAYER3_SWITCH_L3_FILTER_BITMASK_IP_DESTINATION_ADDRESS |
                                                             LAYER3_SWITCH_L3_FILTER_BITMASK_IP_SOURCE_ADDRESS |
                                                             LAYER3_SWITCH_L3_FILTER_BITMASK_IP_SOURCE_PORT |
                                                             LAYER3_SWITCH_L3_FILTER_BITMASK_IP_DESTINATION_PORT);

    err = R_LAYER3_SWITCH_ConfigureTable(&g_layer3_switch0_ctrl, &s_table_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Layer3 entry that forwards without filtering */
    psfp_ep_fill_entry(&s_disable_table_entry, g_psfp_disable_mac_destination);
    err = R_LAYER3_SWITCH_AddTableEntry(&g_layer3_switch0_ctrl,
                                        &s_disable_table_entry.target_frame,
                                        &s_disable_table_entry.entry_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Layer3 entry that PSFP filters; its PSFP configuration is set by the setters */
    psfp_ep_fill_entry(&s_enable_table_entry, g_psfp_enable_mac_destination);

    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function psfp_ep_init_table.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_clear_error_status
 *  Description  : Clears the MSDU and meter error status flags for PSFP_CONFIG_FILTER_ID.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS     Error status cleared.
 *                 Any other error code from R_LAYER3_SWITCH_PsfpClearErrorStatus.
 **********************************************************************************************************************/
fsp_err_t psfp_ep_clear_error_status(void)
{
    layer3_switch_psfp_error_status_bitmask_t error_status_bitmask =
    {
        .msdu_filter_bitmask  = 0x1UL << PSFP_CONFIG_FILTER_ID,
        .meter_filter_bitmask = 0x1UL << PSFP_CONFIG_FILTER_ID,
    };

    return R_LAYER3_SWITCH_PsfpClearErrorStatus(&g_layer3_switch0_ctrl, error_status_bitmask);
}
/***********************************************************************************************************************
* End of function psfp_ep_clear_error_status.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_set_msdu_filter
 *  Description  : Adds the enabled stream entry with the MSDU filter's derived frame-size threshold.
 *  Arguments    : mode            NORMAL or THROTTLE operating mode.
 *  Return Value : FSP_SUCCESS     Entry added.
 *                 Any other error code from R_LAYER3_SWITCH_AddTableEntry.
 **********************************************************************************************************************/
fsp_err_t psfp_ep_set_msdu_filter(psfp_ep_filter_mode_t mode)
{
    s_psfp_msdu_filter_cfg = (layer3_switch_psfp_msdu_filter_cfg_t)
    {
        .msdu_filter_id     = PSFP_CONFIG_FILTER_ID,
        .maximum_frame_size = PSFP_CONFIG_MSDU_MAX_FRAME_SIZE,
    };

    if (PSFP_EP_FILTER_MODE_NORMAL == mode)
    {
        s_psfp_msdu_filter_cfg.mode = LAYER3_SWITCH_MSDU_FILTER_NORMAL_MODE;
    }
    else
    {
        s_psfp_msdu_filter_cfg.mode = LAYER3_SWITCH_MSDU_FILTER_THROTTLE_MODE;
    }

    s_enable_table_entry.entry_cfg.p_psfp_msdu_filter_cfg = &s_psfp_msdu_filter_cfg;

    return R_LAYER3_SWITCH_AddTableEntry(&g_layer3_switch0_ctrl,
                                         &s_enable_table_entry.target_frame,
                                         &s_enable_table_entry.entry_cfg);
}
/***********************************************************************************************************************
* End of function psfp_ep_set_msdu_filter.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_set_meter_single_bucket
 *  Description  : Adds the enabled stream entry with a single-bucket meter (CIR from bandwidth_mbps, CBS fixed).
 *  Arguments    : mode            NORMAL or THROTTLE operating mode.
 *                 bandwidth_mbps  Committed information rate in Mbps.
 *  Return Value : FSP_SUCCESS     Entry added.
 *                 Any other error code from R_LAYER3_SWITCH_AddTableEntry.
 **********************************************************************************************************************/
fsp_err_t psfp_ep_set_meter_single_bucket(psfp_ep_filter_mode_t mode, uint32_t bandwidth_mbps)
{
    s_psfp_meter_filter_cfg = (layer3_switch_psfp_meter_filter_cfg_t)
    {
        .meter_filter_id     = PSFP_CONFIG_FILTER_ID,
        .coupling_enable     = LAYER3_SWITCH_METER_FILTER_COUPLING_STATUS_DISABLE,
        .drop_red_frame      = LAYER3_SWITCH_METER_FILTER_DROP_RED_FRAME,
        .dei_handling_policy = LAYER3_SWITCH_METER_FILTER_DEI_HANDLING_POLICY_YELLOW,
        .pcp_handling_policy = LAYER3_SWITCH_METER_FILTER_PCP_HANDLING_POLICY_YELLOW_BELOW_5,
        .cbs                 = PSFP_CONFIG_METER_CBS,
        .cir                 = psfp_ep_rate_generate(bandwidth_mbps, PSFP_CONFIG_ESWCLK_MHZ),
        .ebs                 = 0,
        .eir                 = 0,
    };

    if (PSFP_EP_FILTER_MODE_NORMAL == mode)
    {
        s_psfp_meter_filter_cfg.mode = LAYER3_SWITCH_METER_FILTER_NORMAL_MODE;
    }
    else
    {
        s_psfp_meter_filter_cfg.mode = LAYER3_SWITCH_METER_FILTER_THROTTLE_MODE;
    }

    s_enable_table_entry.entry_cfg.p_psfp_meter_filter_cfg = &s_psfp_meter_filter_cfg;

    return R_LAYER3_SWITCH_AddTableEntry(&g_layer3_switch0_ctrl,
                                         &s_enable_table_entry.target_frame,
                                         &s_enable_table_entry.entry_cfg);
}
/***********************************************************************************************************************
* End of function psfp_ep_set_meter_single_bucket.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_set_meter_double_bucket
 *  Description  : Adds the enabled stream entry with a two-rate meter: green CIR/CBS and yellow EIR/EBS, NORMAL mode.
 *  Arguments    : green_mbps    Committed information rate in Mbps.
 *                 yellow_mbps   Excess information rate in Mbps.
 *  Return Value : FSP_SUCCESS     Entry added.
 *                 Any other error code from R_LAYER3_SWITCH_AddTableEntry.
 **********************************************************************************************************************/
fsp_err_t psfp_ep_set_meter_double_bucket(uint32_t green_mbps, uint32_t yellow_mbps)
{
    s_psfp_meter_filter_cfg = (layer3_switch_psfp_meter_filter_cfg_t)
    {
        .meter_filter_id     = PSFP_CONFIG_FILTER_ID,
        .coupling_enable     = LAYER3_SWITCH_METER_FILTER_COUPLING_STATUS_DISABLE,
        .drop_red_frame      = LAYER3_SWITCH_METER_FILTER_DROP_RED_FRAME,
        .dei_handling_policy = LAYER3_SWITCH_METER_FILTER_DEI_HANDLING_POLICY_IGNORE,
        .pcp_handling_policy = LAYER3_SWITCH_METER_FILTER_PCP_HANDLING_POLICY_YELLOW_BELOW_5,
        .cbs                 = PSFP_CONFIG_METER_CBS,
        .cir                 = psfp_ep_rate_generate(green_mbps, PSFP_CONFIG_ESWCLK_MHZ),
        .ebs                 = PSFP_CONFIG_METER_EBS,
        .eir                 = psfp_ep_rate_generate(yellow_mbps, PSFP_CONFIG_ESWCLK_MHZ),
        .mode                = LAYER3_SWITCH_METER_FILTER_NORMAL_MODE,
    };

    s_enable_table_entry.entry_cfg.p_psfp_meter_filter_cfg = &s_psfp_meter_filter_cfg;

    return R_LAYER3_SWITCH_AddTableEntry(&g_layer3_switch0_ctrl,
                                         &s_enable_table_entry.target_frame,
                                         &s_enable_table_entry.entry_cfg);
}
/***********************************************************************************************************************
* End of function psfp_ep_set_meter_double_bucket.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_fill_entry
 *  Description  : Fills one layer3 table entry: source/destination ports, IPv4 UDP frame match, PSFP pointers NULL.
 *  Arguments    : p_entry             Entry to fill.
 *                 p_destination_mac   Destination MAC address table for the frame match.
 *  Return Value : None.
 **********************************************************************************************************************/
static void psfp_ep_fill_entry(layer3_switch_table_entry_t * p_entry, uint8_t * p_destination_mac)
{
    p_entry->entry_cfg.entry_enable            = true;
    p_entry->entry_cfg.destination_ports       = (1 << PSFP_CONFIG_DESTINATION_PORT);
    p_entry->entry_cfg.source_ports            = (1 << PSFP_CONFIG_SOURCE_PORT) | (1 << PSFP_CONFIG_CPU_PORT);
    p_entry->entry_cfg.p_psfp_msdu_filter_cfg  = NULL;
    p_entry->entry_cfg.p_psfp_meter_filter_cfg = NULL;
    p_entry->target_frame.entry_type                = LAYER3_SWITCH_TABLE_ENTRY_TYPE_LAYER3;
    p_entry->target_frame.ip_version                = LAYER3_SWITCH_IP_VERSION_IPV4;
    p_entry->target_frame.protocol                  = LAYER3_SWITCH_IP_PROTOCOL_UDP;
    p_entry->target_frame.p_destination_mac_address = p_destination_mac;
    p_entry->target_frame.p_source_mac_address      = NULL;
    p_entry->target_frame.p_destination_ip_address  = g_psfp_ipv4_destination;
    p_entry->target_frame.p_source_ip_address       = g_psfp_ipv4_source;
    p_entry->target_frame.layer4_source_port        = PSFP_CONFIG_UDP_PORT;
    p_entry->target_frame.layer4_destination_port   = PSFP_CONFIG_UDP_PORT;
}
/***********************************************************************************************************************
* End of function psfp_ep_fill_entry.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_rate_generate
 *  Description  : Converts a data rate in Mbps to the switch rate register value for an ESWM clock in MHz.
 *  Arguments    : data_rate_mbps   Data rate in Mbps.
 *                 eswclk_mhz       ESWM clock in MHz.
 *  Return Value : Rate register value.
 **********************************************************************************************************************/
static uint32_t psfp_ep_rate_generate(double data_rate_mbps, uint8_t eswclk_mhz)
{
    double result_rate;

    result_rate =
        (((data_rate_mbps * PSFP_CONFIG_RATE_1MHZ / PSFP_CONFIG_RATE_BITS_PER_BYTE) /
          (eswclk_mhz * PSFP_CONFIG_RATE_1MHZ)) * PSFP_CONFIG_RATE_SCALE);

    return (uint32_t) result_rate;
}
/***********************************************************************************************************************
* End of function psfp_ep_rate_generate.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_build_test_frame
 *  Description  : Fills the UC2 test frame: an S-tag/C-tag IPv4/UDP frame that matches the PSFP enable entry.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
static void psfp_ep_build_test_frame(void)
{
    uint16_t outer_tci      = (uint16_t) ((PSFP_CONFIG_UC2_PCP << 13) | 0x000AU);
    uint16_t ipv4_total_len = (uint16_t) (s_test_frame_size - 28U);
    uint16_t udp_length     = (uint16_t) (s_test_frame_size - 48U);
    uint32_t checksum_sum   = 0U;
    uint16_t checksum;
    uint32_t i;
    memset(s_test_frame, 0, sizeof(s_test_frame));

    /* Destination and source MAC */
    memcpy(&s_test_frame[0], g_psfp_enable_mac_destination, 6U);
    memcpy(&s_test_frame[6], s_uc2_source_mac, 6U);

    /* S-tag and C-tag */
    s_test_frame[12] = 0x88U;
    s_test_frame[13] = 0xA8U;
    s_test_frame[14] = (uint8_t) (outer_tci >> 8U);
    s_test_frame[15] = (uint8_t) (outer_tci & 0xFFU);
    s_test_frame[16] = 0x81U;
    s_test_frame[17] = 0x00U;
    s_test_frame[18] = 0x00U;
    s_test_frame[19] = 0x0AU;
    s_test_frame[20] = 0xF1U;
    s_test_frame[21] = 0xC1U;

    /* EtherType IPv4 */
    s_test_frame[26] = 0x08U;
    s_test_frame[27] = 0x00U;

    /* IPv4 header: version/IHL, total length, TTL, protocol UDP, source and destination address */
    s_test_frame[28] = 0x45U;
    s_test_frame[30] = (uint8_t) (ipv4_total_len >> 8U);
    s_test_frame[31] = (uint8_t) (ipv4_total_len & 0xFFU);
    s_test_frame[36] = 0xFFU;
    s_test_frame[37] = 0x11U;
    memcpy(&s_test_frame[40], g_psfp_ipv4_source, 4U);
    memcpy(&s_test_frame[44], g_psfp_ipv4_destination, 4U);

    /* Calculate the IPv4 header checksum */
    for (i = 28U; i < 48U; i += 2U)
    {
        checksum_sum += (uint32_t) (((uint16_t) s_test_frame[i] << 8U) | s_test_frame[i + 1U]);
    }
    while (0U != (checksum_sum >> 16U))
    {
        checksum_sum = (checksum_sum & 0xFFFFU) + (checksum_sum >> 16U);
    }
    checksum = (uint16_t) ~checksum_sum;
    s_test_frame[38] = (uint8_t) (checksum >> 8U);
    s_test_frame[39] = (uint8_t) (checksum & 0xFFU);

    /* UDP header: source and destination port, length */
    s_test_frame[48] = (uint8_t) (PSFP_CONFIG_UDP_PORT >> 8U);
    s_test_frame[49] = (uint8_t) (PSFP_CONFIG_UDP_PORT & 0xFFU);
    s_test_frame[50] = (uint8_t) (PSFP_CONFIG_UDP_PORT >> 8U);
    s_test_frame[51] = (uint8_t) (PSFP_CONFIG_UDP_PORT & 0xFFU);
    s_test_frame[52] = (uint8_t) (udp_length >> 8U);
    s_test_frame[53] = (uint8_t) (udp_length & 0xFFU);

    /* Payload */
    for (i = 56U; i < s_test_frame_size; i++)
    {
        s_test_frame[i] = 0x11U;
    }
}
/***********************************************************************************************************************
* End of function psfp_ep_build_test_frame.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_create_tx_queue
 *  Description  : Builds the UC2 test frame and creates the Port 2 transmit descriptor queue.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS     Frame built and queue created.
 *                 Any other error code from R_LAYER3_SWITCH_CreateDescriptorQueue.
 **********************************************************************************************************************/
fsp_err_t psfp_ep_create_tx_queue(void)
{
    s_test_frame_size = PSFP_CONFIG_UC2_FRAME_SIZE;
    psfp_ep_build_test_frame();

    return R_LAYER3_SWITCH_CreateDescriptorQueue(&g_layer3_switch0_ctrl, &s_tx_queue_index, &s_tx_queue_cfg);
}
/***********************************************************************************************************************
* End of function psfp_ep_create_tx_queue.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_set_test_frame_size
 *  Description  : Sets the UC2 test frame size and rebuilds the frame. The destination MAC is reset to the filtered
 *                 stream, so select the stream again after this call.
 *  Arguments    : frame_size      Frame size in bytes, PSFP_CONFIG_UC2_MIN_FRAME_SIZE to PSFP_CONFIG_UC2_MAX_FRAME_SIZE.
 *  Return Value : FSP_SUCCESS     Frame size set and frame rebuilt.
 *                 FSP_ERR_INVALID_ARGUMENT  frame_size out of range; frame unchanged.
 **********************************************************************************************************************/
fsp_err_t psfp_ep_set_test_frame_size(uint32_t frame_size)
{
    if ((frame_size < PSFP_CONFIG_UC2_MIN_FRAME_SIZE) || (frame_size > PSFP_CONFIG_UC2_MAX_FRAME_SIZE))
    {
        return FSP_ERR_INVALID_ARGUMENT;
    }

    s_test_frame_size = frame_size;
    psfp_ep_build_test_frame();

    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function psfp_ep_set_test_frame_size.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_send_test_frame
 *  Description  : Submits one UC2 test frame on the Port 2 transmit descriptor queue and kicks the queue.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS     Frame submitted.
 *                 Any other error code from R_LAYER3_SWITCH_SetDescriptor or R_LAYER3_SWITCH_StartDescriptorQueue.
 **********************************************************************************************************************/
fsp_err_t psfp_ep_send_test_frame(void)
{
    fsp_err_t                  err;
    layer3_switch_tx_descriptor_t desc = {0};

    desc.basic.dt     = LAYER3_SWITCH_DESCRIPTOR_TYPE_FSINGLE;
    desc.basic.ds_l   = (uint8_t) (s_test_frame_size & 0xFFU);
    desc.basic.ds_h   = (uint8_t) ((s_test_frame_size >> 8U) & 0x0FU);
    desc.basic.die    = 1U;
    desc.basic.ptr_l  = (uint32_t) (uintptr_t) s_test_frame;
    desc.basic.ptr_h  = 0U;
    desc.info1_tx.fmt = PSFP_CONFIG_UC2_DESCRIPTOR_FMT;

    do
    {
        /* Submit descriptor */
        err = R_LAYER3_SWITCH_SetDescriptor(&g_layer3_switch0_ctrl, s_tx_queue_index, &desc);
        if (FSP_ERR_IN_USE == err)
        {
            /* Wait for descriptor slot to free */
            R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MILLISECONDS);
        }
    } while (FSP_ERR_IN_USE == err);

    if (FSP_SUCCESS != err)
    {
        return err;
    }

    do
    {
        /* Kick TX queue */
        err = R_LAYER3_SWITCH_StartDescriptorQueue(&g_layer3_switch0_ctrl, s_tx_queue_index);
        if (FSP_ERR_IN_USE == err)
        {
            /* Wait for queue to free */
            R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MILLISECONDS);
        }
    } while (FSP_ERR_IN_USE == err);

    return err;
}
/***********************************************************************************************************************
* End of function psfp_ep_send_test_frame.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_wait_send_interval
 *  Description  : Delays PSFP_CONFIG_UC2_SEND_INTERVAL_US between UC2 test frames.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
void psfp_ep_wait_send_interval(void)
{
    R_BSP_SoftwareDelay(PSFP_CONFIG_UC2_SEND_INTERVAL_US, BSP_DELAY_UNITS_MICROSECONDS);
}
/***********************************************************************************************************************
* End of function psfp_ep_wait_send_interval.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_select_unfiltered_stream
 *  Description  : Points the UC2 test frame destination MAC at the disable entry, so frames forward without PSFP.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
void psfp_ep_select_unfiltered_stream(void)
{
    memcpy(&s_test_frame[0], g_psfp_disable_mac_destination, 6U);
}
/***********************************************************************************************************************
* End of function psfp_ep_select_unfiltered_stream.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_select_filtered_stream
 *  Description  : Points the UC2 test frame destination MAC at the enable entry, so frames pass through PSFP.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
void psfp_ep_select_filtered_stream(void)
{
    memcpy(&s_test_frame[0], g_psfp_enable_mac_destination, 6U);
}
/***********************************************************************************************************************
* End of function psfp_ep_select_filtered_stream.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_set_test_frame_pcp
 *  Description  : Writes the PCP bits of the UC2 test frame S-tag, keeping DEI and VID.
 *  Arguments    : pcp - PCP value, 0 to 7.
 *  Return Value : None.
 **********************************************************************************************************************/
void psfp_ep_set_test_frame_pcp(uint8_t pcp)
{
    s_test_frame[14] = (uint8_t) ((((uint32_t) pcp) << 5U) | (s_test_frame[14] & 0x1FU));
}
/***********************************************************************************************************************
* End of function psfp_ep_set_test_frame_pcp.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_timer_start
 *  Description  : Starts the configured GPT and restarts the UC2 wall-clock timer from zero.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
void psfp_ep_timer_start(void)
{
    fsp_err_t err;

    s_timer_ms_count = 0U;

    if (!s_timer_opened)
    {
        err = R_GPT_Open(&g_timer_ms_ctrl, &g_timer_ms_cfg);
        if (FSP_SUCCESS != err)
        {
            return;
        }

        s_timer_opened = true;
    }

    err = R_GPT_Enable(&g_timer_ms_ctrl);
    if (FSP_SUCCESS != err)
    {
        return;
    }

    err = R_GPT_Start(&g_timer_ms_ctrl);
    if (FSP_SUCCESS != err)
    {
        return;
    }
}
/***********************************************************************************************************************
* End of function psfp_ep_timer_start.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: psfp_ep_timer_elapsed_ms
 *  Description  : Returns the milliseconds elapsed since psfp_ep_timer_start.
 *  Arguments    : None.
 *  Return Value : Elapsed time in milliseconds.
 **********************************************************************************************************************/
uint32_t psfp_ep_timer_elapsed_ms(void)
{
    return s_timer_ms_count;
}
/***********************************************************************************************************************
* End of function psfp_ep_timer_elapsed_ms.
***********************************************************************************************************************/
void psfp_timer_callback(timer_callback_args_t * p_args)
{
    (void) p_args;
    s_timer_ms_count++;
}
