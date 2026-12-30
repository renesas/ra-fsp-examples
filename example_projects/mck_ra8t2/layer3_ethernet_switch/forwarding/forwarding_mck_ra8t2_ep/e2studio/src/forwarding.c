/***********************************************************************************************************************
 * File Name    : forwarding.c
 * Description  : Contains data structures and functions for the Layer 3 Switch forwarding tables (MAC / VLAN /
 *                Layer 3 / Layer 3 routing) and the transmit and receive descriptor queues used by the Forwarding
 *                example.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#include <stdio.h>
#include <string.h>
#include "hal_data.h"
#include "forwarding.h"

#define FORWARDING_EXAMPLE_PORT0                                       (0)
#define FORWARDING_EXAMPLE_PORT1                                       (1)
#define FORWARDING_EXAMPLE_CPU_PORT                                    (2)
#define FORWARDING_EXAMPLE_UDP_PORT                                    (50000)
#define FORWARDING_EXAMPLE_REJECTED_PORT                               (0)

#define FORWARDING_EXAMPLE_ENTRY_MAX_NUM                               (10)

/* The TX queue uses slot 0 for the frame and slot 1 as the terminator (set to LEMPTY by the driver). The queue
 * indexes are reset by R_LAYER3_SWITCH_StartDescriptorQueue(), so slot 0 is reused for every frame. */
#define FORWARDING_EXAMPLE_TX_DESCRIPTOR_ARRAY_LENGTH                  (2)
#define FORWARDING_EXAMPLE_ETHERNET_FRAME_SIZE                         (1514)

/* Descriptor format: 0 = Ethernet descriptor, the frame is forwarded according to the forwarding rules. */
#define FORWARDING_EXAMPLE_USE_DESCRIPTOR_FORMAT_FORWARDING            (0)

/* MAC addresses (the frames of the VLAN and Layer 3 tables use the same destination MAC address) */
#define FORWARDING_EXAMPLE_DESTINATION_MAC_ADDRESS                     0x44, 0x44, 0x44, 0x44, 0x44, 0x44
#define FORWARDING_EXAMPLE_SOURCE_MAC_ADDRESS                          0x70, 0xB3, 0xD5, 0x34, 0x00, 0x00
#define FORWARDING_EXAMPLE_PORT0_DESTINATION_MAC_ADDRESS               0x44, 0x44, 0x44, 0x00, 0x00, 0x0A
#define FORWARDING_EXAMPLE_PORT1_DESTINATION_MAC_ADDRESS               0x44, 0x44, 0x44, 0x00, 0x00, 0x0B
#define FORWARDING_EXAMPLE_REJECT_DESTINATION_MAC_ADDRESS              0x44, 0x44, 0x44, 0x00, 0x00, 0x0C
#define FORWARDING_EXAMPLE_PORT0_AND_PORT1_DESTINATION_MAC_ADDRESS     0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF

/* IPv4 addresses of the Layer 3 table */
#define FORWARDING_EXAMPLE_PORT0_IPV4_IP_DESTINATION_ADDRESS           192, 168, 10, 1
#define FORWARDING_EXAMPLE_PORT1_IPV4_IP_DESTINATION_ADDRESS           192, 168, 10, 2
#define FORWARDING_EXAMPLE_REJECT_IPV4_IP_DESTINATION_ADDRESS          192, 168, 10, 3
#define FORWARDING_EXAMPLE_PORT0_AND_PORT1_IPV4_IP_DESTINATION_ADDRESS 255, 255, 255, 255
#define FORWARDING_EXAMPLE_IPV4_IP_SOURCE_ADDRESS                      192, 168, 10, 4

/* IPv4 addresses of the Layer 3 routing table: one subnet behind each port, and a third subnet that is rejected */
#define FORWARDING_EXAMPLE_ROUTING_PORT0_IPV4_IP_DESTINATION_ADDRESS   192, 168, 10, 1
#define FORWARDING_EXAMPLE_ROUTING_PORT1_IPV4_IP_DESTINATION_ADDRESS   192, 168, 20, 1
#define FORWARDING_EXAMPLE_ROUTING_REJECT_IPV4_IP_DESTINATION_ADDRESS  192, 168, 30, 1

/* Next hop of each port of the Layer 3 routing table: the L3 Switch writes this address to the destination MAC
 * address of the routed frame (locally administered addresses). The source MAC address of the routed frame is the MAC
 * address of the output port. */
#define FORWARDING_EXAMPLE_ROUTING_PORT0_NEXT_HOP_MAC_ADDRESS          0x02, 0x00, 0x00, 0x00, 0x10, 0x01
#define FORWARDING_EXAMPLE_ROUTING_PORT1_NEXT_HOP_MAC_ADDRESS          0x02, 0x00, 0x00, 0x00, 0x20, 0x01

/* VLAN IDs of the VLAN table (the Layer 3 table frames use VLAN ID 10) */
#define FORWARDING_EXAMPLE_VLAN_ID_10                                  (10)
#define FORWARDING_EXAMPLE_VLAN_ID_20                                  (20)
#define FORWARDING_EXAMPLE_VLAN_ID_30                                  (30)
#define FORWARDING_EXAMPLE_VLAN_ID_40                                  (40)
#define FORWARDING_EXAMPLE_VLAN_CTAG_TPID                              (0x8100)

/* Frame layout (the send frame size is 114 bytes for every table)
 * MAC   : DA(6) SA(6) Length(2) = 100                      payload(100)
 * VLAN  : DA(6) SA(6) TPID(2) TCI(2) Length(2) = 96        payload(96)
 * LAYER3: DA(6) SA(6) TPID(2) TCI(2) IPv4 type(2) IPv4(20) UDP(8) payload(68)                                */
#define FORWARDING_EXAMPLE_MAC_PAYLOAD_LENGTH                          (100)
#define FORWARDING_EXAMPLE_VLAN_PAYLOAD_LENGTH                         (96)
#define FORWARDING_EXAMPLE_LAYER3_PAYLOAD_LENGTH                       (68)
#define FORWARDING_EXAMPLE_IPV4_FRAME_TYPE                             (0x0800)
#define FORWARDING_EXAMPLE_IPV4_HEADER_LENGTH                          (20)
#define FORWARDING_EXAMPLE_UDP_HEADER_LENGTH                           (8)

/* The RX queue has 8 receive buffers and one more descriptor that links the queue to its start. The queue stops after
 * all the buffers are filled, so the descriptors are set again every time the 8 buffers are read. */
#define FORWARDING_EXAMPLE_RX_BUFFER_NUM                               (8)
#define FORWARDING_EXAMPLE_RX_DESCRIPTOR_ARRAY_LENGTH                  (FORWARDING_EXAMPLE_RX_BUFFER_NUM + 1)

/* Address of the RMAC of each port */
#define FORWARDING_EXAMPLE_RMAC(port)                                  (((port) == FORWARDING_EXAMPLE_PORT0) ? R_RMAC0 : R_RMAC1)

uint32_t g_tx_queue_index = 0;
uint32_t g_tx_frame_count = 0;
uint32_t g_tx_skip_count  = 0;

BSP_ALIGN_VARIABLE(32) layer3_switch_tx_descriptor_t gp_tx_descriptor_array[FORWARDING_EXAMPLE_TX_DESCRIPTOR_ARRAY_LENGTH];
BSP_ALIGN_VARIABLE(32) uint8_t gp_tx_buffer[FORWARDING_EXAMPLE_ETHERNET_FRAME_SIZE];

layer3_switch_descriptor_queue_cfg_t g_tx_queue_cfg;

/* Receive descriptor queue (created the first time the Watch mode is used) */
BSP_ALIGN_VARIABLE(32) layer3_switch_rx_descriptor_t gp_rx_descriptor_array[FORWARDING_EXAMPLE_RX_DESCRIPTOR_ARRAY_LENGTH];
BSP_ALIGN_VARIABLE(32) uint8_t gp_rx_buffer[FORWARDING_EXAMPLE_RX_BUFFER_NUM][FORWARDING_EXAMPLE_RX_BUFFER_SIZE];

layer3_switch_descriptor_queue_cfg_t g_rx_queue_cfg;
static uint32_t g_rx_queue_index   = 0;
static bool     g_rx_queue_created = false;
static uint32_t g_rx_read_count    = 0;

/* Software totals of the RMAC frame counters (the hardware counters are cleared when they are read) */
static forwarding_example_port_counter_t gp_port_total[FORWARDING_EXAMPLE_ETHERNET_PORT_NUM];

/* Addresses used by the forwarding rules and the frames */
static uint8_t gp_source_mac_address[FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH]                = {FORWARDING_EXAMPLE_SOURCE_MAC_ADDRESS};
static uint8_t gp_destination_address[FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH]               = {FORWARDING_EXAMPLE_DESTINATION_MAC_ADDRESS};
static uint8_t gp_destination_port0_mac_address[FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH]     = {FORWARDING_EXAMPLE_PORT0_DESTINATION_MAC_ADDRESS};
static uint8_t gp_destination_port1_mac_address[FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH]     = {FORWARDING_EXAMPLE_PORT1_DESTINATION_MAC_ADDRESS};
static uint8_t gp_destination_reject_mac_address[FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH]    = {FORWARDING_EXAMPLE_REJECT_DESTINATION_MAC_ADDRESS};
static uint8_t gp_destination_both_mac_address[FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH]      = {FORWARDING_EXAMPLE_PORT0_AND_PORT1_DESTINATION_MAC_ADDRESS};

static uint8_t gp_ip_destination_address_port0[FORWARDING_EXAMPLE_IP_ADDRESS_LENGTH]       = {FORWARDING_EXAMPLE_PORT0_IPV4_IP_DESTINATION_ADDRESS};
static uint8_t gp_ip_destination_address_port1[FORWARDING_EXAMPLE_IP_ADDRESS_LENGTH]       = {FORWARDING_EXAMPLE_PORT1_IPV4_IP_DESTINATION_ADDRESS};
static uint8_t gp_ip_destination_address_reject[FORWARDING_EXAMPLE_IP_ADDRESS_LENGTH]      = {FORWARDING_EXAMPLE_REJECT_IPV4_IP_DESTINATION_ADDRESS};
static uint8_t gp_ip_destination_address_both[FORWARDING_EXAMPLE_IP_ADDRESS_LENGTH]        = {FORWARDING_EXAMPLE_PORT0_AND_PORT1_IPV4_IP_DESTINATION_ADDRESS};
static uint8_t gp_ip_source_address[FORWARDING_EXAMPLE_IP_ADDRESS_LENGTH]                  = {FORWARDING_EXAMPLE_IPV4_IP_SOURCE_ADDRESS};

/* Addresses of the Layer 3 routing table */
static uint8_t gp_routing_ip_destination_address_port0[FORWARDING_EXAMPLE_IP_ADDRESS_LENGTH]  = {FORWARDING_EXAMPLE_ROUTING_PORT0_IPV4_IP_DESTINATION_ADDRESS};
static uint8_t gp_routing_ip_destination_address_port1[FORWARDING_EXAMPLE_IP_ADDRESS_LENGTH]  = {FORWARDING_EXAMPLE_ROUTING_PORT1_IPV4_IP_DESTINATION_ADDRESS};
static uint8_t gp_routing_ip_destination_address_reject[FORWARDING_EXAMPLE_IP_ADDRESS_LENGTH] = {FORWARDING_EXAMPLE_ROUTING_REJECT_IPV4_IP_DESTINATION_ADDRESS};
static uint8_t gp_routing_next_hop_mac_address_port0[FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH]   = {FORWARDING_EXAMPLE_ROUTING_PORT0_NEXT_HOP_MAC_ADDRESS};
static uint8_t gp_routing_next_hop_mac_address_port1[FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH]   = {FORWARDING_EXAMPLE_ROUTING_PORT1_NEXT_HOP_MAC_ADDRESS};

/* Destination MAC address, VLAN ID and destination IPv4 address of frame A, B, C and D */
static const uint8_t * const gp_frame_destination_mac[FORWARDING_EXAMPLE_FRAME_NUM] =
{
    gp_destination_port0_mac_address,
    gp_destination_port1_mac_address,
    gp_destination_reject_mac_address,
    gp_destination_both_mac_address
};

static const uint8_t gp_frame_vlan_id[FORWARDING_EXAMPLE_FRAME_NUM] =
{
    FORWARDING_EXAMPLE_VLAN_ID_10,
    FORWARDING_EXAMPLE_VLAN_ID_20,
    FORWARDING_EXAMPLE_VLAN_ID_30,
    FORWARDING_EXAMPLE_VLAN_ID_40
};

static const uint8_t * const gp_frame_destination_ip[FORWARDING_EXAMPLE_FRAME_NUM] =
{
    gp_ip_destination_address_port0,
    gp_ip_destination_address_port1,
    gp_ip_destination_address_reject,
    gp_ip_destination_address_both
};

static const uint8_t * const gp_routing_frame_destination_ip[FORWARDING_EXAMPLE_FRAME_NUM] =
{
    gp_routing_ip_destination_address_port0,
    gp_routing_ip_destination_address_port1,
    gp_routing_ip_destination_address_reject,
    gp_ip_destination_address_both
};

/* Frames sent by the CPU: A (-> Port 0), B (-> Port 1), C (rejected), D (-> Port 0 and Port 1) */
static uint8_t gp_send_data[FORWARDING_EXAMPLE_FRAME_NUM][FORWARDING_EXAMPLE_SEND_FRAME_SIZE];

static uint8_t * forwarding_example_put_data(uint8_t * p_dst, const uint8_t * p_src, uint32_t length);
static uint8_t * forwarding_example_put_word(uint8_t * p_dst, uint16_t value);
static uint8_t * forwarding_example_put_payload(uint8_t * p_dst, uint32_t length);

/*******************************************************************************************************************//**
 * @brief      Checks the given error code. On failure, prints the failing call and de-initializes (closes) the
 *             Layer 3 switch module instead of asserting.
 * @param[in]  err      The FSP error code to check.
 * @param[in]  p_msg    Message identifying the failing call, printed on error.
 * @retval     None.
 **********************************************************************************************************************/
void forwarding_handle_error(fsp_err_t err, const char * p_msg)
{
    if (FSP_SUCCESS != err)
    {
        printf("ERROR: %s (0x%x)\r\n", p_msg, (unsigned int) err);

        if (0U != g_layer3_switch0_ctrl.open)
        {
            R_LAYER3_SWITCH_Close(&g_layer3_switch0_ctrl);
        }
    }
}

/*******************************************************************************************************************//**
 * @brief      Configures the selected forwarding table and adds the three forwarding rules (CPU to Port 0, CPU to
 *             Port 1, and CPU to none = reject). Frames that do not match a rule are forwarded to Port 0 and Port 1
 *             according to the CPU port forwarding property of the Layer 3 Switch stack. Calling this function again
 *             resets the table, so the table can be changed at runtime.
 *             The Layer 3 routing table is the Layer 3 table with an L2/L3 update on the rules of Port 0 and Port 1: the
 *             L3 Switch decrements the TTL of the frame (and corrects the IPv4 header checksum), writes the next hop
 *             to the destination MAC address, and writes the MAC address of the output port to the source MAC address.
 *             The rule of Port 1 also changes the VLAN ID of the C-TAG from 10 to 20 (routing between VLANs).
 * @param[in]  table    Forwarding table to use (MAC, VLAN, Layer 3, or Layer 3 routing).
 * @retval     FSP_SUCCESS    The table is configured and the three rules are added.
 * @retval     Other          Error code returned by the Layer 3 Switch driver.
 **********************************************************************************************************************/
fsp_err_t forwarding_example_table_configure(forwarding_example_table_t table)
{
    fsp_err_t                        err = FSP_SUCCESS;
    layer3_switch_table_cfg_t        table_cfg;
    layer3_switch_table_entry_t      table_entry_port0;
    layer3_switch_table_entry_t      table_entry_port1;
    layer3_switch_table_entry_t      table_entry_reject;
    layer3_switch_l3_update_config_t update_port0;
    layer3_switch_l3_update_config_t update_port1;
    uint8_t                        * p_ip_port0  = gp_ip_destination_address_port0;
    uint8_t                        * p_ip_port1  = gp_ip_destination_address_port1;
    uint8_t                        * p_ip_reject = gp_ip_destination_address_reject;

    /* Initialize table configuration. */
    memset(&table_cfg, 0, sizeof(table_cfg));
    memset(&table_entry_port0, 0, sizeof(table_entry_port0));
    memset(&table_entry_port1, 0, sizeof(table_entry_port1));
    memset(&table_entry_reject, 0, sizeof(table_entry_reject));

    table_cfg.unsecure_entry_maximum_num = FORWARDING_EXAMPLE_ENTRY_MAX_NUM;

    if (FORWARDING_EXAMPLE_TABLE_MAC == table)
    {
        /* Enable MAC table. The MAC table is searched with the destination MAC address of the frame. */
        table_cfg.port_cfg_list[FORWARDING_EXAMPLE_CPU_PORT].mac_table_enable  = true;
        table_cfg.port_cfg_list[FORWARDING_EXAMPLE_CPU_PORT].mac_address_search = LAYER3_SWITCH_MAC_ADDRESS_SEARCH_DESTINATION;
    }
    else if (FORWARDING_EXAMPLE_TABLE_VLAN == table)
    {
        /* Enable VLAN table. */
        table_cfg.vlan_mode                                                    = LAYER3_SWITCH_VLAN_MODE_C_TAG;
        table_cfg.port_cfg_list[FORWARDING_EXAMPLE_PORT0].vlan_egress_mode     = LAYER3_SWITCH_VLAN_EGRESS_MODE_C_TAG;
        table_cfg.port_cfg_list[FORWARDING_EXAMPLE_PORT1].vlan_egress_mode     = LAYER3_SWITCH_VLAN_EGRESS_MODE_C_TAG;
        table_cfg.port_cfg_list[FORWARDING_EXAMPLE_CPU_PORT].vlan_table_enable = true;
        table_cfg.port_cfg_list[FORWARDING_EXAMPLE_CPU_PORT].vlan_ingress_mode = LAYER3_SWITCH_VLAN_INGRESS_MODE_TAG_BASED;
        table_cfg.port_cfg_list[FORWARDING_EXAMPLE_CPU_PORT].vlan_egress_mode  = LAYER3_SWITCH_VLAN_EGRESS_MODE_C_TAG;
    }
    else
    {
        /* Enable Layer 3 table. */
        table_cfg.vlan_mode                                                            = LAYER3_SWITCH_VLAN_MODE_C_TAG;
        table_cfg.port_cfg_list[FORWARDING_EXAMPLE_PORT0].vlan_egress_mode             = LAYER3_SWITCH_VLAN_EGRESS_MODE_C_TAG;
        table_cfg.port_cfg_list[FORWARDING_EXAMPLE_PORT1].vlan_egress_mode             = LAYER3_SWITCH_VLAN_EGRESS_MODE_C_TAG;
        table_cfg.port_cfg_list[FORWARDING_EXAMPLE_CPU_PORT].vlan_ingress_mode         = LAYER3_SWITCH_VLAN_INGRESS_MODE_TAG_BASED;
        table_cfg.port_cfg_list[FORWARDING_EXAMPLE_CPU_PORT].vlan_egress_mode          = LAYER3_SWITCH_VLAN_EGRESS_MODE_C_TAG;
        table_cfg.port_cfg_list[FORWARDING_EXAMPLE_CPU_PORT].layer3_table_enable       = true;
        table_cfg.port_cfg_list[FORWARDING_EXAMPLE_CPU_PORT].layer3_l2_filter_enable   = true;
        table_cfg.port_cfg_list[FORWARDING_EXAMPLE_CPU_PORT].layer3_ipv4_filter_enable = true;
        table_cfg.l3_stream_filter_cfg.filter_field_bitmask = (LAYER3_SWITCH_L3_FILTER_BITMASK_MAC_DESTINATION |
                                                               LAYER3_SWITCH_L3_FILTER_BITMASK_MAC_SOURCE |
                                                               LAYER3_SWITCH_L3_FILTER_BITMASK_CTAG_ID |
                                                               LAYER3_SWITCH_L3_FILTER_BITMASK_CTAG_PCP |
                                                               LAYER3_SWITCH_L3_FILTER_BITMASK_CTAG_DEI |
                                                               LAYER3_SWITCH_L3_FILTER_BITMASK_PROTOCOL |
                                                               LAYER3_SWITCH_L3_FILTER_BITMASK_IP_SOURCE_ADDRESS |
                                                               LAYER3_SWITCH_L3_FILTER_BITMASK_IP_DESTINATION_ADDRESS |
                                                               LAYER3_SWITCH_L3_FILTER_BITMASK_IP_SOURCE_PORT |
                                                               LAYER3_SWITCH_L3_FILTER_BITMASK_IP_DESTINATION_PORT);
    }

    err = R_LAYER3_SWITCH_ConfigureTable(&g_layer3_switch0_ctrl, &table_cfg);
    forwarding_handle_error(err, "layer3 switch configure table");
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Rule for Port 0: frames from the CPU port are forwarded to Port 0. */
    table_entry_port0.entry_cfg.entry_enable            = true;
    table_entry_port0.entry_cfg.destination_ports       = LAYER3_SWITCH_PORT_BITMASK_PORT0;
    table_entry_port0.entry_cfg.source_ports            = LAYER3_SWITCH_PORT_BITMASK_PORT2;
    table_entry_port0.target_frame.p_source_mac_address = gp_source_mac_address;

    /* Rule for Port 1: frames from the CPU port are forwarded to Port 1. */
    table_entry_port1.entry_cfg.entry_enable            = true;
    table_entry_port1.entry_cfg.destination_ports       = LAYER3_SWITCH_PORT_BITMASK_PORT1;
    table_entry_port1.entry_cfg.source_ports            = LAYER3_SWITCH_PORT_BITMASK_PORT2;
    table_entry_port1.target_frame.p_source_mac_address = gp_source_mac_address;

    /* Rejected rule: no destination port, so the frames are discarded. */
    table_entry_reject.entry_cfg.entry_enable            = true;
    table_entry_reject.entry_cfg.destination_ports       = FORWARDING_EXAMPLE_REJECTED_PORT;
    table_entry_reject.entry_cfg.source_ports            = LAYER3_SWITCH_PORT_BITMASK_PORT2;
    table_entry_reject.target_frame.p_source_mac_address = gp_source_mac_address;

    if (FORWARDING_EXAMPLE_TABLE_MAC == table)
    {
        /* MAC table: the destination MAC address selects the rule. */
        table_entry_port0.target_frame.entry_type                 = LAYER3_SWITCH_TABLE_ENTRY_TYPE_MAC;
        table_entry_port0.target_frame.p_destination_mac_address  = gp_destination_port0_mac_address;

        table_entry_port1.target_frame.entry_type                 = LAYER3_SWITCH_TABLE_ENTRY_TYPE_MAC;
        table_entry_port1.target_frame.p_destination_mac_address  = gp_destination_port1_mac_address;

        table_entry_reject.target_frame.entry_type                = LAYER3_SWITCH_TABLE_ENTRY_TYPE_MAC;
        table_entry_reject.target_frame.p_destination_mac_address = gp_destination_reject_mac_address;
    }
    else if (FORWARDING_EXAMPLE_TABLE_VLAN == table)
    {
        /* VLAN table: the VLAN ID selects the rule. */
        table_entry_port0.target_frame.entry_type                 = LAYER3_SWITCH_TABLE_ENTRY_TYPE_VLAN;
        table_entry_port0.target_frame.p_destination_mac_address  = gp_destination_address;
        table_entry_port0.target_frame.vlan_c_tag.id              = FORWARDING_EXAMPLE_VLAN_ID_10;

        table_entry_port1.target_frame.entry_type                 = LAYER3_SWITCH_TABLE_ENTRY_TYPE_VLAN;
        table_entry_port1.target_frame.p_destination_mac_address  = gp_destination_address;
        table_entry_port1.target_frame.vlan_c_tag.id              = FORWARDING_EXAMPLE_VLAN_ID_20;

        table_entry_reject.target_frame.entry_type                = LAYER3_SWITCH_TABLE_ENTRY_TYPE_VLAN;
        table_entry_reject.target_frame.p_destination_mac_address = gp_destination_address;
        table_entry_reject.target_frame.vlan_c_tag.id             = FORWARDING_EXAMPLE_VLAN_ID_30;
    }
    else
    {
        if (FORWARDING_EXAMPLE_TABLE_ROUTING == table)
        {
            /* Layer 3 routing table: one subnet behind each port. */
            p_ip_port0  = gp_routing_ip_destination_address_port0;
            p_ip_port1  = gp_routing_ip_destination_address_port1;
            p_ip_reject = gp_routing_ip_destination_address_reject;

            /* Port 0: decrement the TTL, write the next hop to the destination MAC address, and write the MAC address
             * of Port 0 to the source MAC address. */
            memset(&update_port0, 0, sizeof(update_port0));
            update_port0.enable_destination_ports = LAYER3_SWITCH_PORT_BITMASK_PORT0;
            update_port0.update_field_bitmask     = (LAYER3_SWITCH_L3_UPDATE_BITMASK_TTL |
                                                     LAYER3_SWITCH_L3_UPDATE_BITMASK_MAC_DESTINATION |
                                                     LAYER3_SWITCH_L3_UPDATE_BITMASK_MAC_SOURCE);
            update_port0.p_mac_destination_address = gp_routing_next_hop_mac_address_port0;

            /* Port 1: the same update, and the VLAN ID of the C-TAG is changed to 20. */
            memset(&update_port1, 0, sizeof(update_port1));
            update_port1.enable_destination_ports = LAYER3_SWITCH_PORT_BITMASK_PORT1;
            update_port1.update_field_bitmask     = (LAYER3_SWITCH_L3_UPDATE_BITMASK_TTL |
                                                     LAYER3_SWITCH_L3_UPDATE_BITMASK_MAC_DESTINATION |
                                                     LAYER3_SWITCH_L3_UPDATE_BITMASK_MAC_SOURCE |
                                                     LAYER3_SWITCH_L3_UPDATE_BITMASK_CTAG_ID);
            update_port1.p_mac_destination_address = gp_routing_next_hop_mac_address_port1;
            update_port1.vlan_c_tag.id             = FORWARDING_EXAMPLE_VLAN_ID_20;

            table_entry_port0.entry_cfg.layer3.p_update_configs = &update_port0;
            table_entry_port0.entry_cfg.layer3.number_of_configs = 1;
            table_entry_port1.entry_cfg.layer3.p_update_configs = &update_port1;
            table_entry_port1.entry_cfg.layer3.number_of_configs = 1;
        }

        /* Layer 3 table: the destination IPv4 address (and the UDP stream) select the rule. */
        table_entry_port0.target_frame.entry_type                 = LAYER3_SWITCH_TABLE_ENTRY_TYPE_LAYER3;
        table_entry_port0.target_frame.p_destination_mac_address  = gp_destination_address;
        table_entry_port0.target_frame.vlan_c_tag.id              = FORWARDING_EXAMPLE_VLAN_ID_10;
        table_entry_port0.target_frame.ip_version                 = LAYER3_SWITCH_IP_VERSION_IPV4;
        table_entry_port0.target_frame.protocol                   = LAYER3_SWITCH_IP_PROTOCOL_UDP;
        table_entry_port0.target_frame.p_source_ip_address        = gp_ip_source_address;
        table_entry_port0.target_frame.p_destination_ip_address   = p_ip_port0;
        table_entry_port0.target_frame.layer4_destination_port    = FORWARDING_EXAMPLE_UDP_PORT;
        table_entry_port0.target_frame.layer4_source_port         = FORWARDING_EXAMPLE_UDP_PORT;

        table_entry_port1.target_frame.entry_type                 = LAYER3_SWITCH_TABLE_ENTRY_TYPE_LAYER3;
        table_entry_port1.target_frame.p_destination_mac_address  = gp_destination_address;
        table_entry_port1.target_frame.vlan_c_tag.id              = FORWARDING_EXAMPLE_VLAN_ID_10;
        table_entry_port1.target_frame.ip_version                 = LAYER3_SWITCH_IP_VERSION_IPV4;
        table_entry_port1.target_frame.protocol                   = LAYER3_SWITCH_IP_PROTOCOL_UDP;
        table_entry_port1.target_frame.p_source_ip_address        = gp_ip_source_address;
        table_entry_port1.target_frame.p_destination_ip_address   = p_ip_port1;
        table_entry_port1.target_frame.layer4_destination_port    = FORWARDING_EXAMPLE_UDP_PORT;
        table_entry_port1.target_frame.layer4_source_port         = FORWARDING_EXAMPLE_UDP_PORT;

        table_entry_reject.target_frame.entry_type                = LAYER3_SWITCH_TABLE_ENTRY_TYPE_LAYER3;
        table_entry_reject.target_frame.p_destination_mac_address = gp_destination_address;
        table_entry_reject.target_frame.vlan_c_tag.id             = FORWARDING_EXAMPLE_VLAN_ID_10;
        table_entry_reject.target_frame.ip_version                = LAYER3_SWITCH_IP_VERSION_IPV4;
        table_entry_reject.target_frame.protocol                  = LAYER3_SWITCH_IP_PROTOCOL_UDP;
        table_entry_reject.target_frame.p_source_ip_address       = gp_ip_source_address;
        table_entry_reject.target_frame.p_destination_ip_address  = p_ip_reject;
        table_entry_reject.target_frame.layer4_destination_port   = FORWARDING_EXAMPLE_UDP_PORT;
        table_entry_reject.target_frame.layer4_source_port        = FORWARDING_EXAMPLE_UDP_PORT;
    }

    /* Add the three table entries. */
    err = R_LAYER3_SWITCH_AddTableEntry(&g_layer3_switch0_ctrl,
                                        &table_entry_port0.target_frame,
                                        &table_entry_port0.entry_cfg);
    forwarding_handle_error(err, "layer3 switch add table entry (Port 0)");
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    err = R_LAYER3_SWITCH_AddTableEntry(&g_layer3_switch0_ctrl,
                                        &table_entry_port1.target_frame,
                                        &table_entry_port1.entry_cfg);
    forwarding_handle_error(err, "layer3 switch add table entry (Port 1)");
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    err = R_LAYER3_SWITCH_AddTableEntry(&g_layer3_switch0_ctrl,
                                        &table_entry_reject.target_frame,
                                        &table_entry_reject.entry_cfg);
    forwarding_handle_error(err, "layer3 switch add table entry (reject)");

    return err;
}

/*******************************************************************************************************************//**
 * @brief      Configures the L3 Switch for the Watch mode: no forwarding rule is used, and the CPU port keeps the VLAN
 *             C-TAG of the frames it receives, so that the VLAN ID of a received frame can be printed. (By default the
 *             switch removes the VLAN tag from the frames that it forwards to the CPU.) Calling this function resets
 *             the forwarding table.
 * @param[in]  None.
 * @retval     FSP_SUCCESS    The L3 Switch is configured.
 * @retval     Other          Error code returned by the Layer 3 Switch driver.
 **********************************************************************************************************************/
fsp_err_t forwarding_example_watch_configure(void)
{
    fsp_err_t                 err = FSP_SUCCESS;
    layer3_switch_table_cfg_t table_cfg;

    memset(&table_cfg, 0, sizeof(table_cfg));

    table_cfg.unsecure_entry_maximum_num                                  = FORWARDING_EXAMPLE_ENTRY_MAX_NUM;
    table_cfg.vlan_mode                                                   = LAYER3_SWITCH_VLAN_MODE_C_TAG;
    table_cfg.port_cfg_list[FORWARDING_EXAMPLE_CPU_PORT].vlan_egress_mode = LAYER3_SWITCH_VLAN_EGRESS_MODE_C_TAG;

    err = R_LAYER3_SWITCH_ConfigureTable(&g_layer3_switch0_ctrl, &table_cfg);
    forwarding_handle_error(err, "layer3 switch configure table (watch)");

    return err;
}

/*******************************************************************************************************************//**
 * @brief      Copies a block of bytes to the frame under construction.
 * @param[in]  p_dst     Destination in the frame.
 * @param[in]  p_src     Source data.
 * @param[in]  length    Number of bytes to copy.
 * @retval     Pointer to the byte following the copied data.
 **********************************************************************************************************************/
static uint8_t * forwarding_example_put_data(uint8_t * p_dst, const uint8_t * p_src, uint32_t length)
{
    memcpy(p_dst, p_src, length);

    return &p_dst[length];
}

/*******************************************************************************************************************//**
 * @brief      Writes a 16-bit value in network byte order to the frame under construction.
 * @param[in]  p_dst    Destination in the frame.
 * @param[in]  value    Value to write.
 * @retval     Pointer to the byte following the written value.
 **********************************************************************************************************************/
static uint8_t * forwarding_example_put_word(uint8_t * p_dst, uint16_t value)
{
    p_dst[0] = (uint8_t) (value >> 8);
    p_dst[1] = (uint8_t) (value & 0xFF);

    return &p_dst[2];
}

/*******************************************************************************************************************//**
 * @brief      Writes the payload pattern (01 02 ... 09 00, repeated) to the frame under construction.
 * @param[in]  p_dst     Destination in the frame.
 * @param[in]  length    Number of payload bytes.
 * @retval     Pointer to the byte following the payload.
 **********************************************************************************************************************/
static uint8_t * forwarding_example_put_payload(uint8_t * p_dst, uint32_t length)
{
    for (uint32_t i = 0; i < length; i++)
    {
        p_dst[i] = (uint8_t) (((i % 10U) == 9U) ? 0U : ((i % 10U) + 1U));
    }

    return &p_dst[length];
}

/*******************************************************************************************************************//**
 * @brief      Calculates the IPv4 header checksum. Calling it with the checksum field set to the checksum of the
 *             header returns 0 (this is used to check a received header).
 * @param[in]  p_header    IPv4 header with the checksum field set to 0 (to calculate), or as received (to check).
 * @param[in]  length      Header length in bytes (even).
 * @retval     The checksum.
 **********************************************************************************************************************/
uint16_t forwarding_example_ipv4_checksum(const uint8_t * p_header, uint32_t length)
{
    uint32_t sum = 0;

    for (uint32_t i = 0; i < length; i += 2)
    {
        sum += (uint32_t) (((uint32_t) p_header[i] << 8) | (uint32_t) p_header[i + 1U]);
    }

    while (0U != (sum >> 16))
    {
        sum = (sum & 0xFFFFU) + (sum >> 16);
    }

    return (uint16_t) (~sum);
}

/*******************************************************************************************************************//**
 * @brief      Builds the four frames (A, B, C, D) that match the selected forwarding table. All frames are
 *             FORWARDING_EXAMPLE_SEND_FRAME_SIZE bytes long.
 * @param[in]  table    Forwarding table to build the frames for (MAC, VLAN, Layer 3, or Layer 3 routing).
 * @retval     None.
 **********************************************************************************************************************/
void forwarding_example_send_data_set(forwarding_example_table_t table)
{
    for (uint32_t frame = 0; frame < FORWARDING_EXAMPLE_FRAME_NUM; frame++)
    {
        uint8_t * p_start = gp_send_data[frame];
        uint8_t * p       = p_start;

        memset(p_start, 0, FORWARDING_EXAMPLE_SEND_FRAME_SIZE);

        if (FORWARDING_EXAMPLE_TABLE_MAC == table)
        {
            /* Ethernet header: the destination MAC address selects the rule, the type field holds the length. */
            p = forwarding_example_put_data(p, gp_frame_destination_mac[frame], FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH);
            p = forwarding_example_put_data(p, gp_source_mac_address, FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH);
            p = forwarding_example_put_word(p, FORWARDING_EXAMPLE_MAC_PAYLOAD_LENGTH);
            p = forwarding_example_put_payload(p, FORWARDING_EXAMPLE_MAC_PAYLOAD_LENGTH);
        }
        else if (FORWARDING_EXAMPLE_TABLE_VLAN == table)
        {
            /* Ethernet header with a VLAN C-TAG: the VLAN ID selects the rule. */
            p = forwarding_example_put_data(p, gp_destination_address, FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH);
            p = forwarding_example_put_data(p, gp_source_mac_address, FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH);
            p = forwarding_example_put_word(p, FORWARDING_EXAMPLE_VLAN_CTAG_TPID);
            p = forwarding_example_put_word(p, gp_frame_vlan_id[frame]);
            p = forwarding_example_put_word(p, FORWARDING_EXAMPLE_VLAN_PAYLOAD_LENGTH);
            p = forwarding_example_put_payload(p, FORWARDING_EXAMPLE_VLAN_PAYLOAD_LENGTH);
        }
        else
        {
            /* Ethernet header with a VLAN C-TAG (ID 10), IPv4 header, and UDP header: the destination IPv4 address
             * selects the rule. */
            uint8_t * p_ip = NULL;

            p = forwarding_example_put_data(p, gp_destination_address, FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH);
            p = forwarding_example_put_data(p, gp_source_mac_address, FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH);
            p = forwarding_example_put_word(p, FORWARDING_EXAMPLE_VLAN_CTAG_TPID);
            p = forwarding_example_put_word(p, FORWARDING_EXAMPLE_VLAN_ID_10);
            p = forwarding_example_put_word(p, FORWARDING_EXAMPLE_IPV4_FRAME_TYPE);

            /* IPv4 header */
            p_ip = p;
            *p++ = 0x45;                                                 /* Version, IHL                     */
            *p++ = 0x00;                                                 /* ToS                              */
            p    = forwarding_example_put_word(p, (uint16_t) (FORWARDING_EXAMPLE_IPV4_HEADER_LENGTH +
                                                              FORWARDING_EXAMPLE_UDP_HEADER_LENGTH +
                                                              FORWARDING_EXAMPLE_LAYER3_PAYLOAD_LENGTH));
            p    = forwarding_example_put_word(p, 0x0000);               /* Identification                   */
            p    = forwarding_example_put_word(p, 0x0000);               /* Flags, fragment offset           */
            *p++ = FORWARDING_EXAMPLE_IPV4_TTL;                          /* TTL                              */
            *p++ = LAYER3_SWITCH_IP_PROTOCOL_UDP;                        /* Protocol                         */
            p    = forwarding_example_put_word(p, 0x0000);               /* Header checksum (set below)      */
            p    = forwarding_example_put_data(p, gp_ip_source_address, FORWARDING_EXAMPLE_IP_ADDRESS_LENGTH);
            p    = forwarding_example_put_data(p,
                                               (FORWARDING_EXAMPLE_TABLE_ROUTING == table) ?
                                               gp_routing_frame_destination_ip[frame] : gp_frame_destination_ip[frame],
                                               FORWARDING_EXAMPLE_IP_ADDRESS_LENGTH);
            forwarding_example_put_word(&p_ip[10], forwarding_example_ipv4_checksum(p_ip, FORWARDING_EXAMPLE_IPV4_HEADER_LENGTH));

            /* UDP header (checksum 0 = not used) */
            p = forwarding_example_put_word(p, FORWARDING_EXAMPLE_UDP_PORT);
            p = forwarding_example_put_word(p, FORWARDING_EXAMPLE_UDP_PORT);
            p = forwarding_example_put_word(p, (uint16_t) (FORWARDING_EXAMPLE_UDP_HEADER_LENGTH +
                                                           FORWARDING_EXAMPLE_LAYER3_PAYLOAD_LENGTH));
            p = forwarding_example_put_word(p, 0x0000);

            p = forwarding_example_put_payload(p, FORWARDING_EXAMPLE_LAYER3_PAYLOAD_LENGTH);
        }

        FSP_PARAMETER_NOT_USED(p);
    }
}

/*******************************************************************************************************************//**
 * @brief      Creates the TX descriptor queue. The driver marks every descriptor of the new queue as LEMPTY, so
 *             slot 0 is free for the first frame and slot 1 terminates the queue.
 * @param[in]  None.
 * @retval     Index of the created TX descriptor queue, to be used with forwarding_example_transmit_update().
 **********************************************************************************************************************/
uint32_t forwarding_example_transmit_descriptor_initialize(void)
{
    fsp_err_t err            = FSP_SUCCESS;
    uint32_t  tx_queue_index = 0;

    memset(&g_tx_queue_cfg, 0, sizeof(g_tx_queue_cfg));
    g_tx_queue_cfg.array_length          = FORWARDING_EXAMPLE_TX_DESCRIPTOR_ARRAY_LENGTH;
    g_tx_queue_cfg.descriptor_format     = LAYER3_SWITCH_DISCRIPTOR_FORMTAT_EXTENDED;
    g_tx_queue_cfg.p_descriptor_array    = gp_tx_descriptor_array;
    g_tx_queue_cfg.p_ts_descriptor_array = NULL;
    g_tx_queue_cfg.ports                 = LAYER3_SWITCH_PORT_BITMASK_PORT0 | LAYER3_SWITCH_PORT_BITMASK_PORT1 |
                                           LAYER3_SWITCH_PORT_BITMASK_PORT2;
    g_tx_queue_cfg.rx_timestamp_storage  = LAYER3_SWITCH_RX_TIMESTAMP_STORAGE_DISABLE;
    g_tx_queue_cfg.type                  = LAYER3_SWITCH_QUEUE_TYPE_TX;
    g_tx_queue_cfg.write_back_mode       = LAYER3_SWITCH_WRITE_BACK_MODE_FULL;

    err = R_LAYER3_SWITCH_CreateDescriptorQueue(&g_layer3_switch0_ctrl, &tx_queue_index, &g_tx_queue_cfg);
    forwarding_handle_error(err, "tx descriptor queue create");

    return tx_queue_index;
}

/*******************************************************************************************************************//**
 * @brief      Copies the given frame to the TX buffer, programs the TX descriptor, and starts the queue. The L3 Switch
 *             forwards the frame according to the forwarding rules (descriptor format 0). The frame is skipped if the
 *             previous frame is still being transmitted.
 * @param[in]  frame    Frame to send (A, B, C, or D).
 * @retval     true if the frame was handed to the switch, false if it was skipped.
 **********************************************************************************************************************/
bool forwarding_example_transmit_update(forwarding_example_frame_t frame)
{
    fsp_err_t                     err = FSP_SUCCESS;
    layer3_switch_tx_descriptor_t tx_descriptor;

    /* Slot 0 stays FSINGLE until the hardware has finished sending the previous frame. */
    if (LAYER3_SWITCH_DESCRIPTOR_TYPE_FSINGLE == gp_tx_descriptor_array[0].basic.dt)
    {
        g_tx_skip_count++;

        return false;
    }

    memcpy(gp_tx_buffer, gp_send_data[frame], FORWARDING_EXAMPLE_SEND_FRAME_SIZE);

    memset(&tx_descriptor, 0, sizeof(tx_descriptor));
    tx_descriptor.basic.ds_h  = (uint8_t) ((FORWARDING_EXAMPLE_SEND_FRAME_SIZE & 0x0F00) >> 0x8);
    tx_descriptor.basic.ds_l  = (uint8_t) (FORWARDING_EXAMPLE_SEND_FRAME_SIZE & 0xFF);
    tx_descriptor.basic.die   = 1;
    tx_descriptor.basic.ptr_h = 0;
    tx_descriptor.basic.ptr_l = (uintptr_t) gp_tx_buffer;
    tx_descriptor.basic.dt    = LAYER3_SWITCH_DESCRIPTOR_TYPE_FSINGLE;

    tx_descriptor.info1_tx.fmt = FORWARDING_EXAMPLE_USE_DESCRIPTOR_FORMAT_FORWARDING;
    tx_descriptor.info1_tx.dv  = 0;

    /* The queue indexes were reset by the previous R_LAYER3_SWITCH_StartDescriptorQueue(), so this fills slot 0. */
    err = R_LAYER3_SWITCH_SetDescriptor(&g_layer3_switch0_ctrl, g_tx_queue_index, &tx_descriptor);
    if (FSP_ERR_IN_USE == err)
    {
        g_tx_skip_count++;

        return false;
    }
    forwarding_handle_error(err, "tx set descriptor");

    err = R_LAYER3_SWITCH_StartDescriptorQueue(&g_layer3_switch0_ctrl, g_tx_queue_index);
    forwarding_handle_error(err, "tx start descriptor queue");

    g_tx_frame_count++;

    return true;
}

/*******************************************************************************************************************//**
 * @brief      Loads the receive descriptors with the receive buffers (marked as empty) and starts the RX queue. The
 *             queue receives the frames of Port 0 and Port 1 that the L3 Switch forwards to the CPU, until all the
 *             buffers are filled.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
static void forwarding_example_reception_descriptor_set(void)
{
    fsp_err_t err = FSP_SUCCESS;

    for (uint32_t buffer = 0; buffer < FORWARDING_EXAMPLE_RX_BUFFER_NUM; buffer++)
    {
        layer3_switch_rx_descriptor_t rx_descriptor;

        memset(&rx_descriptor, 0, sizeof(rx_descriptor));
        rx_descriptor.basic.ds_l  = (uint8_t) (FORWARDING_EXAMPLE_RX_BUFFER_SIZE & 0xFF);
        rx_descriptor.basic.ds_h  = (uint8_t) ((FORWARDING_EXAMPLE_RX_BUFFER_SIZE & 0x0F00) >> 0x8);
        rx_descriptor.basic.die   = 1;
        rx_descriptor.basic.ptr_h = 0;
        rx_descriptor.basic.ptr_l = (uintptr_t) gp_rx_buffer[buffer];
        rx_descriptor.basic.dt    = LAYER3_SWITCH_DESCRIPTOR_TYPE_FEMPTY;

        err = R_LAYER3_SWITCH_SetDescriptor(&g_layer3_switch0_ctrl, g_rx_queue_index, &rx_descriptor);
        forwarding_handle_error(err, "rx set descriptor");
    }

    err = R_LAYER3_SWITCH_StartDescriptorQueue(&g_layer3_switch0_ctrl, g_rx_queue_index);
    forwarding_handle_error(err, "rx start descriptor queue");

    g_rx_read_count = 0;
}

/*******************************************************************************************************************//**
 * @brief      Creates the RX descriptor queue of Port 0 and Port 1 and starts it. Starting the queue enables the
 *             reception of the CPU on both ports (the "Forwarding" property of the ports includes the CPU). Nothing is
 *             done if the queue already exists.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
void forwarding_example_reception_descriptor_initialize(void)
{
    fsp_err_t err = FSP_SUCCESS;

    if (g_rx_queue_created)
    {
        return;
    }

    memset(&g_rx_queue_cfg, 0, sizeof(g_rx_queue_cfg));
    g_rx_queue_cfg.array_length          = FORWARDING_EXAMPLE_RX_DESCRIPTOR_ARRAY_LENGTH;
    g_rx_queue_cfg.descriptor_format     = LAYER3_SWITCH_DISCRIPTOR_FORMTAT_EXTENDED;
    g_rx_queue_cfg.p_descriptor_array    = gp_rx_descriptor_array;
    g_rx_queue_cfg.p_ts_descriptor_array = NULL;
    g_rx_queue_cfg.ports                 = LAYER3_SWITCH_PORT_BITMASK_PORT0 | LAYER3_SWITCH_PORT_BITMASK_PORT1;
    g_rx_queue_cfg.rx_timestamp_storage  = LAYER3_SWITCH_RX_TIMESTAMP_STORAGE_DISABLE;
    g_rx_queue_cfg.type                  = LAYER3_SWITCH_QUEUE_TYPE_RX;
    g_rx_queue_cfg.write_back_mode       = LAYER3_SWITCH_WRITE_BACK_MODE_FULL;

    err = R_LAYER3_SWITCH_CreateDescriptorQueue(&g_layer3_switch0_ctrl, &g_rx_queue_index, &g_rx_queue_cfg);
    forwarding_handle_error(err, "rx descriptor queue create");
    if (FSP_SUCCESS != err)
    {
        return;
    }

    g_rx_queue_created = true;

    forwarding_example_reception_descriptor_set();
}

/*******************************************************************************************************************//**
 * @brief      Discards the frames that were received while the Watch mode was not used. The buffers that are still
 *             empty keep receiving frames.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
void forwarding_example_reception_flush(void)
{
    uint8_t  port_num = 0;
    uint8_t  buffer[FORWARDING_EXAMPLE_RX_BUFFER_SIZE];
    uint32_t read_count;

    do
    {
        read_count = g_rx_read_count;
        forwarding_example_reception_update(&port_num, buffer, sizeof(buffer));
    } while (g_rx_read_count != read_count);
}

/*******************************************************************************************************************//**
 * @brief      Polls the RX descriptor queue for a newly received frame. If one is available and free of errors, copies
 *             it into p_recv_buffer and returns the port that received it. When all the receive buffers were read, the
 *             descriptors are set again so that the queue keeps receiving.
 * @param[out] p_port_num         Receives the number of the port that received the frame (0 or 1).
 * @param[out] p_recv_buffer      Buffer to copy the received frame into.
 * @param[in]  recv_buffer_size   Size of p_recv_buffer, in bytes.
 * @retval     Number of bytes copied into p_recv_buffer (0 if no frame was received).
 **********************************************************************************************************************/
uint32_t forwarding_example_reception_update(uint8_t * p_port_num, uint8_t * p_recv_buffer, uint32_t recv_buffer_size)
{
    fsp_err_t                     err         = FSP_SUCCESS;
    uint32_t                      recv_length = 0;
    layer3_switch_rx_descriptor_t rx_descriptor;

    if (!g_rx_queue_created)
    {
        return 0;
    }

    memset(&rx_descriptor, 0, sizeof(rx_descriptor));

    err = R_LAYER3_SWITCH_GetDescriptor(&g_layer3_switch0_ctrl, g_rx_queue_index, &rx_descriptor);
    if (FSP_ERR_IN_USE == err)
    {
        /* No frame was received yet. */
        return 0;
    }
    forwarding_handle_error(err, "rx get descriptor");
    if (FSP_SUCCESS != err)
    {
        return 0;
    }

    if (0 == rx_descriptor.basic.err)
    {
        recv_length  = (uint32_t) (rx_descriptor.basic.ds_l);
        recv_length |= (uint32_t) (rx_descriptor.basic.ds_h << 8);

        if (recv_buffer_size < recv_length)
        {
            recv_length = recv_buffer_size;
        }

        memcpy(p_recv_buffer, (uint8_t *) (uintptr_t) rx_descriptor.basic.ptr_l, recv_length);
        *p_port_num = (uint8_t) rx_descriptor.info1_rx.spn;
    }

    g_rx_read_count++;
    if (FORWARDING_EXAMPLE_RX_BUFFER_NUM <= g_rx_read_count)
    {
        forwarding_example_reception_descriptor_set();
    }

    return recv_length;
}

/*******************************************************************************************************************//**
 * @brief      Reads the good frame counters of the Ethernet MAC (RMAC) of the given port and returns the totals
 *             since forwarding_example_port_counter_clear(). The counters count the frames that the port really
 *             transmitted to and received from the cable, so they show where the L3 Switch forwarded the frames sent
 *             by the CPU. The hardware counters (MTGFCE, MRGFCE) are cleared when they are read, so every read is
 *             added to a software total.
 * @param[in]  port_num      Ethernet port number (0 or 1).
 * @param[out] p_counter     Receives the transmitted and received frame counts.
 * @retval     None.
 **********************************************************************************************************************/
void forwarding_example_port_counter_get(uint8_t port_num, forwarding_example_port_counter_t * p_counter)
{
    R_RMAC0_Type * p_rmac = FORWARDING_EXAMPLE_RMAC(port_num);

    gp_port_total[port_num].tx += p_rmac->MTGFCE;
    gp_port_total[port_num].rx += p_rmac->MRGFCE;

    *p_counter = gp_port_total[port_num];
}

/*******************************************************************************************************************//**
 * @brief      Clears the frame counters of both Ethernet ports (the hardware counters and the software totals).
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
void forwarding_example_port_counter_clear(void)
{
    forwarding_example_port_counter_t counter;

    for (uint8_t port = 0; port < FORWARDING_EXAMPLE_ETHERNET_PORT_NUM; port++)
    {
        /* Reading the hardware counters clears them. */
        forwarding_example_port_counter_get(port, &counter);

        gp_port_total[port].tx = 0;
        gp_port_total[port].rx = 0;
    }
}
