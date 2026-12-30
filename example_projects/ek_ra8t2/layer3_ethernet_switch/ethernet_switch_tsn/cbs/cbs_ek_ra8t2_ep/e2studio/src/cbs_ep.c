/***********************************************************************************************************************
 * File Name    : cbs_ep.c
 * Description  : Reusable Credit-Based Shaper setup and traffic-generation module.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdint.h>
#include <string.h>
#include "cbs_ep.h"

#define CBS_MAC_ADDRESS_SIZE       (6U)
#define CBS_ETHERNET_HEADER_SIZE   (14U)
#define CBS_PAYLOAD_PATTERN        (0xABU)

/* Private functions declarations */
static bool      cbs_mac_is_set(const uint8_t mac[CBS_MAC_ADDRESS_SIZE]);
static fsp_err_t cbs_bandwidth_mbps_to_percent(uint16_t bandwidth_mbps, uint8_t * p_percent);
static fsp_err_t cbs_validate_config(const cbs_profile_t * p_profile);
static fsp_err_t cbs_prepare_switch_config(const cbs_profile_t * p_profile);
static fsp_err_t cbs_configure_mac_table(const cbs_profile_t * p_profile);
static void      cbs_capture_info(const cbs_profile_t * p_profile, cbs_info_t * p_info);
static fsp_err_t cbs_wait_for_phy(const ether_phy_instance_t * p_phy);
static void      cbs_delay_microseconds(uint32_t delay_us);
static uint16_t  cbs_build_ethernet_frame(uint8_t * p_buffer, const cbs_class_cfg_t * p_class);
static fsp_err_t cbs_submit_frame(uint8_t class_index);

static ether_switch_cfg_t           s_switch_cfg;
static layer3_switch_extended_cfg_t s_switch_extended_cfg;
static layer3_switch_port_cfg_t     s_destination_port_cfg;
static layer3_switch_cbs_cfg_t      s_destination_cbs_cfg;

static layer3_switch_tx_descriptor_t s_tx_descriptors[CBS_TX_DESCRIPTOR_COUNT + 1U];
static uint8_t                    s_tx_frame_buffers[CBS_CLASS_COUNT][CBS_TX_FRAME_SIZE];
static uint32_t                   s_tx_queue_index;
static bool                       s_tx_queue_created;

static layer3_switch_descriptor_queue_cfg_t s_tx_queue_cfg =
{
    .descriptor_format       = LAYER3_SWITCH_DISCRIPTOR_FORMTAT_EXTENDED,
    .type                    = LAYER3_SWITCH_QUEUE_TYPE_TX,
    .write_back_mode         = LAYER3_SWITCH_WRITE_BACK_MODE_FULL,
    .p_descriptor_array      = s_tx_descriptors,
    .p_ts_descriptor_array   = NULL,
    .rx_timestamp_storage    = LAYER3_SWITCH_RX_TIMESTAMP_STORAGE_DISABLE,
    .array_length            = CBS_TX_DESCRIPTOR_COUNT + 1U,
    .ports                   = LAYER3_SWITCH_PORT_BITMASK_PORT2,
};

/***********************************************************************************************************************
 *  Function Name: cbs_mac_is_set
 *  Description  : Checks whether a six-byte MAC address contains a non-zero byte.
 *  Arguments    : mac           MAC address to check.
 *  Return Value : true          At least one byte is non-zero.
 *                 false         Every byte is zero.
 **********************************************************************************************************************/
static bool cbs_mac_is_set(const uint8_t mac[CBS_MAC_ADDRESS_SIZE])
{
    for (uint8_t index = 0U; index < CBS_MAC_ADDRESS_SIZE; index++)
    {
        if (0U != mac[index])
        {
            return true;
        }
    }

    return false;
}
/***********************************************************************************************************************
* End of function cbs_mac_is_set.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_bandwidth_mbps_to_percent
 *  Description  : Converts a CBS rate to the whole percentage supported by the destination PHY link speed.
 *  Arguments    : bandwidth_mbps The requested CBS rate in Mbit/s.
 *                 p_percent      Converted whole percentage.
 *  Return Value : FSP_SUCCESS   The rate maps exactly to a valid percentage.
 *                 FSP_ERR_INVALID_ARGUMENT   The PHY mode or rate is invalid.
 **********************************************************************************************************************/
static fsp_err_t cbs_bandwidth_mbps_to_percent(uint16_t bandwidth_mbps, uint8_t * p_percent)
{
    const layer3_switch_extended_cfg_t * p_extended_cfg =
        (const layer3_switch_extended_cfg_t *) g_layer3_switch0_cfg.p_extend;
    const ether_phy_instance_t * p_phy_instance;
    uint16_t link_speed_mbps;
    uint16_t mbps_per_percent;

    if ((NULL == p_percent) || (NULL == p_extended_cfg))
    {
        return FSP_ERR_INVALID_ARGUMENT;
    }

    p_phy_instance = p_extended_cfg->p_ether_phy_instances[CBS_DESTINATION_PORT];
    if ((NULL == p_phy_instance) || (NULL == p_phy_instance->p_cfg))
    {
        return FSP_ERR_INVALID_ARGUMENT;
    }

    switch (p_phy_instance->p_cfg->mii_type)
    {
        case ETHER_PHY_MII_TYPE_MII:
        case ETHER_PHY_MII_TYPE_RMII:
        {
            link_speed_mbps = 100U;
            break;
        }

        case ETHER_PHY_MII_TYPE_GMII:
        case ETHER_PHY_MII_TYPE_RGMII:
        {
            link_speed_mbps = 1000U;
            break;
        }

        default:
        {
            return FSP_ERR_INVALID_ARGUMENT;
        }
    }

    mbps_per_percent = link_speed_mbps / 100U;
    if ((0U == bandwidth_mbps) ||
        (bandwidth_mbps > link_speed_mbps) ||
        (0U != (bandwidth_mbps % mbps_per_percent)))
    {
        return FSP_ERR_INVALID_ARGUMENT;
    }

    *p_percent = (uint8_t) (bandwidth_mbps / mbps_per_percent);
    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function cbs_bandwidth_mbps_to_percent.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_validate_config
 *  Description  : Validates the selected switch ports and traffic-class queue settings.
 *  Arguments    : p_profile     Runtime-selected traffic-source profile.
 *  Return Value : FSP_SUCCESS   The configuration is valid.
 *                 FSP_ERR_INVALID_ARGUMENT   A port, queue, bandwidth, or MAC setting is invalid.
 **********************************************************************************************************************/
static fsp_err_t cbs_validate_config(const cbs_profile_t * p_profile)
{
    if ((NULL == p_profile) ||
        ((CBS_USE_CASE_EXTERNAL_TRAFFIC != p_profile->use_case) &&
         (CBS_USE_CASE_CPU_GENERATED != p_profile->use_case)) ||
        (CBS_DESTINATION_PORT >= BSP_FEATURE_ETHER_NUM_CHANNELS) ||
        (p_profile->source_port >= (BSP_FEATURE_ETHER_NUM_CHANNELS + 1U)) ||
        (p_profile->source_port == CBS_DESTINATION_PORT))
    {
        return FSP_ERR_INVALID_ARGUMENT;
    }

    for (uint8_t index = 0U; index < CBS_CLASS_COUNT; index++)
    {
        const cbs_class_cfg_t * p_class = &g_cbs_classes[index];
        uint8_t bandwidth_percent;

        if ((p_class->ipv_queue >= BSP_FEATURE_ESWM_ETHA_IPV_QUEUE_NUM) ||
            (FSP_SUCCESS != cbs_bandwidth_mbps_to_percent(p_class->shaped_bandwidth_mbps, &bandwidth_percent)) ||
            !cbs_mac_is_set(p_class->destination_mac))
        {
            return FSP_ERR_INVALID_ARGUMENT;
        }

        for (uint8_t previous = 0U; previous < index; previous++)
        {
            if (p_class->ipv_queue == g_cbs_classes[previous].ipv_queue)
            {
                return FSP_ERR_INVALID_ARGUMENT;
            }
        }
    }

    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function cbs_validate_config.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_prepare_switch_config
 *  Description  : Deep-copies the retained switch configuration chain, applies CBS queue settings to the copies and
 *                 adds the CBS egress port to the source-port forwarding target mask.
 *  Arguments    : p_profile     Runtime-selected traffic-source profile.
 *  Return Value : FSP_SUCCESS   The mutable switch configuration is ready.
 *                 FSP_ERR_INVALID_POINTER   A generated configuration pointer is NULL.
 **********************************************************************************************************************/
static fsp_err_t cbs_prepare_switch_config(const cbs_profile_t * p_profile)
{
    const layer3_switch_extended_cfg_t * p_generated_extended_cfg;
    const layer3_switch_port_cfg_t * p_generated_destination_cfg;

    p_generated_extended_cfg = (const layer3_switch_extended_cfg_t *) g_layer3_switch0_cfg.p_extend;
    if (NULL == p_generated_extended_cfg)
    {
        return FSP_ERR_INVALID_POINTER;
    }

    p_generated_destination_cfg = p_generated_extended_cfg->p_port_cfg_list[CBS_DESTINATION_PORT];
    if ((NULL == p_generated_destination_cfg) ||
        (NULL == p_generated_destination_cfg->p_cbs_cfg))
    {
        return FSP_ERR_INVALID_POINTER;
    }

    memcpy(&s_switch_cfg, &g_layer3_switch0_cfg, sizeof(s_switch_cfg));
    memcpy(&s_switch_extended_cfg, p_generated_extended_cfg, sizeof(s_switch_extended_cfg));
    memcpy(&s_destination_port_cfg, p_generated_destination_cfg, sizeof(s_destination_port_cfg));
    memcpy(&s_destination_cbs_cfg, p_generated_destination_cfg->p_cbs_cfg, sizeof(s_destination_cbs_cfg));

    s_switch_cfg.p_extend = &s_switch_extended_cfg;
    s_switch_extended_cfg.p_port_cfg_list[CBS_DESTINATION_PORT] = &s_destination_port_cfg;
    s_destination_port_cfg.p_cbs_cfg = &s_destination_cbs_cfg;

    /* Add the CBS egress port to the source port forwarding targets */
    s_switch_extended_cfg.forwarding_target_port_masks[p_profile->source_port] |=
        (uint32_t) (1UL << CBS_DESTINATION_PORT);
    for (uint8_t index = 0U; index < CBS_CLASS_COUNT; index++)
    {
        uint8_t queue = g_cbs_classes[index].ipv_queue;
        uint8_t bandwidth_percent;
        fsp_err_t err =
            cbs_bandwidth_mbps_to_percent(g_cbs_classes[index].shaped_bandwidth_mbps, &bandwidth_percent);

        if (FSP_SUCCESS != err)
        {
            return err;
        }

        s_switch_extended_cfg.ipv_queue_depth_list[CBS_DESTINATION_PORT][queue] = CBS_IPV_QUEUE_DEPTH;
#if (1 == CBS_SHAPING_ENABLE)
        s_destination_cbs_cfg.band_width_list[queue] = bandwidth_percent;
#else
        s_destination_cbs_cfg.band_width_list[queue] = CBS_SHAPING_DISABLED_BANDWIDTH_PERCENT;
#endif
    }

    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function cbs_prepare_switch_config.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_configure_mac_table
 *  Description  : Configures MAC forwarding and maps each destination MAC from the selected profile source to its
 *                 IPV queue.
 *  Arguments    : p_profile     Runtime-selected traffic-source profile.
 *  Return Value : FSP_SUCCESS   The table and both entries were configured.
 *                 Any other error code apart from FSP_SUCCESS.
 **********************************************************************************************************************/
static fsp_err_t cbs_configure_mac_table(const cbs_profile_t * p_profile)
{
    layer3_switch_table_cfg_t table_cfg = {0};
    fsp_err_t                 err;

    table_cfg.port_cfg_list[p_profile->source_port].mac_table_enable = true;
    table_cfg.port_cfg_list[p_profile->source_port].mac_address_search =
        LAYER3_SWITCH_MAC_ADDRESS_SEARCH_DESTINATION;
    table_cfg.port_cfg_list[CBS_DESTINATION_PORT].mac_table_enable   = true;
    table_cfg.unsecure_entry_maximum_num = CBS_CLASS_COUNT;

    err = R_LAYER3_SWITCH_ConfigureTable(&g_layer3_switch0_ctrl, &table_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    for (uint8_t index = 0U; index < CBS_CLASS_COUNT; index++)
    {
        layer3_switch_table_entry_t entry = {0};

        entry.target_frame.entry_type = LAYER3_SWITCH_TABLE_ENTRY_TYPE_MAC;
        entry.target_frame.p_destination_mac_address = (uint8_t *) g_cbs_classes[index].destination_mac;
        entry.entry_cfg.entry_enable = true;
        entry.entry_cfg.source_ports = (uint32_t) (1UL << p_profile->source_port);
        entry.entry_cfg.destination_ports = (uint32_t) (1UL << CBS_DESTINATION_PORT);
        entry.entry_cfg.internal_priority_update_enable = true;
        entry.entry_cfg.internal_priority_update_value = g_cbs_classes[index].ipv_queue;

        err = R_LAYER3_SWITCH_AddTableEntry(&g_layer3_switch0_ctrl,
                                            &entry.target_frame,
                                            &entry.entry_cfg);
        if (FSP_SUCCESS != err)
        {
            return err;
        }
    }

    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function cbs_configure_mac_table.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_capture_info
 *  Description  : Copies the programmed selected-profile configuration into an application-readable snapshot.
 *  Arguments    : p_profile     Runtime-selected traffic-source profile.
 *                 p_info        Snapshot to populate.
 *  Return Value : None.
 **********************************************************************************************************************/
static void cbs_capture_info(const cbs_profile_t * p_profile, cbs_info_t * p_info)
{
    p_info->use_case        = (uint8_t) p_profile->use_case;
    p_info->shaping_enabled = (bool) CBS_SHAPING_ENABLE;
    p_info->source_port     = p_profile->source_port;
    p_info->destination_port = CBS_DESTINATION_PORT;
    p_info->class_count     = CBS_CLASS_COUNT;

    for (uint8_t index = 0U; index < CBS_CLASS_COUNT; index++)
    {
        uint8_t queue = g_cbs_classes[index].ipv_queue;

        p_info->classes[index].ipv_queue = queue;
        p_info->classes[index].queue_depth =
            (uint8_t) s_switch_extended_cfg.ipv_queue_depth_list[CBS_DESTINATION_PORT][queue];
        p_info->classes[index].shaped_bandwidth_mbps = g_cbs_classes[index].shaped_bandwidth_mbps;
        p_info->classes[index].effective_bandwidth_percent = s_destination_cbs_cfg.band_width_list[queue];
        memcpy(p_info->classes[index].destination_mac,
               g_cbs_classes[index].destination_mac,
               CBS_MAC_ADDRESS_SIZE);
    }
}
/***********************************************************************************************************************
* End of function cbs_capture_info.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_init
 *  Description  : Opens the switch with copied configuration, configures the CBS egress port, and installs MAC entries.
 *  Arguments    : p_profile     Runtime-selected traffic-source profile.
 *                 p_info        Snapshot populated with the effective CBS configuration.
 *  Return Value : FSP_SUCCESS   CBS initialization completed.
 *                 Any other error code apart from FSP_SUCCESS.
 **********************************************************************************************************************/
fsp_err_t cbs_init(cbs_profile_t const * p_profile, cbs_info_t * p_info)
{
    fsp_err_t err;
    if (NULL == p_info)
    {
        return FSP_ERR_INVALID_POINTER;
    }
    memset(p_info, 0, sizeof(*p_info));

    err = cbs_validate_config(p_profile);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    err = cbs_prepare_switch_config(p_profile);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    err = R_LAYER3_SWITCH_Open(&g_layer3_switch0_ctrl, &s_switch_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    err = R_LAYER3_SWITCH_ConfigurePort(&g_layer3_switch0_ctrl,
                                        CBS_DESTINATION_PORT,
                                        &s_destination_port_cfg);
    if (FSP_SUCCESS != err)
    {
        p_info->cleanup_error = cbs_close();
        return err;
    }

    err = cbs_configure_mac_table(p_profile);
    if (FSP_SUCCESS != err)
    {
        p_info->cleanup_error = cbs_close();
        return err;
    }

    cbs_capture_info(p_profile, p_info);
    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function cbs_init.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_close
 *  Description  : Closes the switch before a runtime profile change and clears the local TX-queue state.
 *  Arguments    : None.
 *  Return Value : FSP_SUCCESS   Switch closed, or was already closed.
 *                 Any other error code apart from FSP_SUCCESS.
 **********************************************************************************************************************/
fsp_err_t cbs_close(void)
{
    fsp_err_t err;

    if (0U == g_layer3_switch0_ctrl.open)
    {
        return FSP_SUCCESS;
    }

    err = R_LAYER3_SWITCH_Close(&g_layer3_switch0_ctrl);
    if (FSP_SUCCESS == err)
    {
        s_tx_queue_created = false;
        s_tx_queue_index   = 0U;
        memset(s_tx_descriptors, 0, sizeof(s_tx_descriptors));
    }

    return err;
}
/***********************************************************************************************************************
* End of function cbs_close.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_delay_microseconds
 *  Description  : Delays descriptor retries without exposing the BSP delay API to the example layer.
 *  Arguments    : delay_us      Delay duration in microseconds.
 *  Return Value : None.
 **********************************************************************************************************************/
static void cbs_delay_microseconds(uint32_t delay_us)
{
    R_BSP_SoftwareDelay(delay_us, BSP_DELAY_UNITS_MICROSECONDS);
}
/***********************************************************************************************************************
* End of function cbs_delay_microseconds.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_wait_for_phy
 *  Description  : Polls one RMAC PHY until its Ethernet link is up and propagates unexpected PHY errors.
 *  Arguments    : p_phy         PHY instance to poll.
 *  Return Value : FSP_SUCCESS   The link is up.
 *                 Any other error code apart from FSP_SUCCESS or the normal link-down status.
 **********************************************************************************************************************/
static fsp_err_t cbs_wait_for_phy(const ether_phy_instance_t * p_phy)
{
    fsp_err_t err;

    if ((NULL == p_phy) || (NULL == p_phy->p_api) || (NULL == p_phy->p_ctrl) ||
        (NULL == p_phy->p_api->linkStatusGet))
    {
        return FSP_ERR_INVALID_POINTER;
    }

    do
    {
        err = p_phy->p_api->linkStatusGet(p_phy->p_ctrl);
        if (FSP_ERR_ETHER_PHY_ERROR_LINK == err)
        {
            R_BSP_SoftwareDelay(CBS_LINK_POLL_DELAY_MS, BSP_DELAY_UNITS_MILLISECONDS);
        }
        else if (FSP_SUCCESS != err)
        {
            return err;
        }
    } while (FSP_SUCCESS != err);

    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function cbs_wait_for_phy.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_wait_links
 *  Description  : Waits for the Port 1 egress link required by both runtime profiles. The external
 *                 Port 0 source link may come up after Use Case 1 becomes active.
 *  Arguments    : p_profile     Runtime-selected traffic-source profile.
 *  Return Value : FSP_SUCCESS   The Port 1 egress link is up.
 *                 Any other error code apart from FSP_SUCCESS.
 **********************************************************************************************************************/
fsp_err_t cbs_wait_links(cbs_profile_t const * p_profile)
{
    if ((NULL == p_profile) ||
        ((CBS_USE_CASE_EXTERNAL_TRAFFIC != p_profile->use_case) &&
         (CBS_USE_CASE_CPU_GENERATED != p_profile->use_case)))
    {
        return FSP_ERR_INVALID_ARGUMENT;
    }

    return cbs_wait_for_phy(&g_rmac_phy1);
}
/***********************************************************************************************************************
* End of function cbs_wait_links.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_build_ethernet_frame
 *  Description  : Builds a near-full Ethernet frame for one CBS traffic class.
 *  Arguments    : p_buffer      Destination frame buffer.
 *                 p_class       Traffic class that supplies the destination MAC and IPV value.
 *  Return Value : Frame length in bytes.
 **********************************************************************************************************************/
static uint16_t cbs_build_ethernet_frame(uint8_t * p_buffer, const cbs_class_cfg_t * p_class)
{
    static const uint8_t source_mac[CBS_MAC_ADDRESS_SIZE] = CBS_TX_SOURCE_MAC;

    memcpy(&p_buffer[0], p_class->destination_mac, CBS_MAC_ADDRESS_SIZE);
    memcpy(&p_buffer[CBS_MAC_ADDRESS_SIZE], source_mac, CBS_MAC_ADDRESS_SIZE);
    p_buffer[12] = (uint8_t) (CBS_TX_ETHERTYPE >> 8U);
    p_buffer[13] = (uint8_t) (CBS_TX_ETHERTYPE & 0xFFU);
    memset(&p_buffer[CBS_ETHERNET_HEADER_SIZE], CBS_PAYLOAD_PATTERN,
           CBS_TX_FRAME_SIZE - CBS_ETHERNET_HEADER_SIZE);
    p_buffer[CBS_ETHERNET_HEADER_SIZE] = p_class->ipv_queue;

    return (uint16_t) CBS_TX_FRAME_SIZE;
}
/***********************************************************************************************************************
* End of function cbs_build_ethernet_frame.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_submit_frame
 *  Description  : Submits one class frame to the GWCA TX queue and retries while the previous frame is active.
 *  Arguments    : class_index   Index of the traffic class to submit.
 *  Return Value : FSP_SUCCESS   The descriptor queue accepted and started the frame.
 *                 Any other error code apart from FSP_SUCCESS.
 **********************************************************************************************************************/
static fsp_err_t cbs_submit_frame(uint8_t class_index)
{
    layer3_switch_tx_descriptor_t descriptor = {0};
    uint64_t                   buffer_address;
    fsp_err_t                  err;

    buffer_address = (uint64_t) (uintptr_t) s_tx_frame_buffers[class_index];
    descriptor.basic.dt     = LAYER3_SWITCH_DESCRIPTOR_TYPE_FSINGLE;
    descriptor.basic.ds_l   = (uint8_t) (CBS_TX_FRAME_SIZE & 0xFFU);
    descriptor.basic.ds_h   = (uint8_t) ((CBS_TX_FRAME_SIZE >> 8U) & 0x0FU);
    descriptor.basic.die    = 1U;
    descriptor.basic.ptr_l  = (uint32_t) buffer_address;
    descriptor.basic.ptr_h  = (uint8_t) ((buffer_address >> 32U) & 0xFFU);
    descriptor.info1_tx.fmt = 1U;
    descriptor.info1_tx.dv  = (uint8_t) (1UL << CBS_DESTINATION_PORT);
    descriptor.info1_tx.ipv = g_cbs_classes[class_index].ipv_queue;

    do
    {
        err = R_LAYER3_SWITCH_SetDescriptor(&g_layer3_switch0_ctrl, s_tx_queue_index, &descriptor);
        if (FSP_ERR_IN_USE == err)
        {
            cbs_delay_microseconds(CBS_TX_RETRY_DELAY_US);
        }
    } while (FSP_ERR_IN_USE == err);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    do
    {
        err = R_LAYER3_SWITCH_StartDescriptorQueue(&g_layer3_switch0_ctrl, s_tx_queue_index);
        if (FSP_ERR_IN_USE == err)
        {
            cbs_delay_microseconds(CBS_TX_RETRY_DELAY_US);
        }
    } while (FSP_ERR_IN_USE == err);

    return err;
}
/***********************************************************************************************************************
* End of function cbs_submit_frame.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_tx_queue_create
 *  Description  : Builds both class frames and creates the CPU-generated-profile GWCA Port 2 TX descriptor queue.
 *  Arguments    : p_profile     Runtime-selected traffic-source profile.
 *  Return Value : FSP_SUCCESS   The descriptor queue was created.
 *                 FSP_ERR_UNSUPPORTED   The selected use case does not generate CPU traffic.
 *                 Any other error code apart from FSP_SUCCESS.
 **********************************************************************************************************************/
fsp_err_t cbs_tx_queue_create(cbs_profile_t const * p_profile)
{
    fsp_err_t err;

    if (NULL == p_profile)
    {
        return FSP_ERR_INVALID_POINTER;
    }
    if (CBS_USE_CASE_CPU_GENERATED != p_profile->use_case)
    {
        return FSP_ERR_UNSUPPORTED;
    }
    if (s_tx_queue_created)
    {
        return FSP_ERR_ALREADY_OPEN;
    }

    for (uint8_t index = 0U; index < CBS_CLASS_COUNT; index++)
    {
        (void) cbs_build_ethernet_frame(s_tx_frame_buffers[index], &g_cbs_classes[index]);
    }

    err = R_LAYER3_SWITCH_CreateDescriptorQueue(&g_layer3_switch0_ctrl,
                                                 &s_tx_queue_index,
                                                 &s_tx_queue_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    s_tx_queue_created = true;
    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function cbs_tx_queue_create.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_send_frames
 *  Description  : Submits one near-full frame for each traffic class through the CPU-generated-profile GWCA TX queue.
 *  Arguments    : p_profile     Runtime-selected traffic-source profile.
 *  Return Value : FSP_SUCCESS   Both class frames were submitted.
 *                 FSP_ERR_NOT_INITIALIZED   The TX queue has not been created.
 *                 FSP_ERR_UNSUPPORTED   The selected use case does not generate CPU traffic.
 *                 Any other error code apart from FSP_SUCCESS.
 **********************************************************************************************************************/
fsp_err_t cbs_send_frames(cbs_profile_t const * p_profile)
{
    fsp_err_t err;

    if (NULL == p_profile)
    {
        return FSP_ERR_INVALID_POINTER;
    }
    if (CBS_USE_CASE_CPU_GENERATED != p_profile->use_case)
    {
        return FSP_ERR_UNSUPPORTED;
    }
    if (!s_tx_queue_created)
    {
        return FSP_ERR_NOT_INITIALIZED;
    }

    for (uint8_t index = 0U; index < CBS_CLASS_COUNT; index++)
    {
        err = cbs_submit_frame(index);
        if (FSP_SUCCESS != err)
        {
            return err;
        }
    }

    return FSP_SUCCESS;
}
/***********************************************************************************************************************
* End of function cbs_send_frames.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_idle
 *  Description  : Keeps the bare-metal example alive while CBS operates in switch hardware.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
void cbs_idle(void)
{
    while (1)
    {
        R_BSP_SoftwareDelay(CBS_IDLE_DELAY_MS, BSP_DELAY_UNITS_MILLISECONDS);
    }
}
/***********************************************************************************************************************
* End of function cbs_idle.
***********************************************************************************************************************/

/***********************************************************************************************************************
 *  Function Name: cbs_wait_for_input
 *  Description  : Delays briefly while the example checks UART input for a runtime profile change.
 *  Arguments    : None.
 *  Return Value : None.
 **********************************************************************************************************************/
void cbs_wait_for_input(void)
{
    R_BSP_SoftwareDelay(CBS_IDLE_DELAY_MS, BSP_DELAY_UNITS_MILLISECONDS);
}
/***********************************************************************************************************************
* End of function cbs_wait_for_input.
***********************************************************************************************************************/
