/***********************************************************************************************************************
 * File Name    : forwarding.h
 * Description  : Contains macros, data structures, and function declarations for the Layer 3 Switch forwarding tables
 *                and the transmit and receive descriptor queues used by the Forwarding example.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#ifndef FORWARDING_H_
#define FORWARDING_H_

#include "bsp_api.h"

#define FORWARDING_EXAMPLE_ETHERNET_PORT_NUM    (2)
#define FORWARDING_EXAMPLE_LINK_WAIT_MS         (5000)  /* Wait time for the second port after the first link is up */
#define FORWARDING_EXAMPLE_SEND_FRAME_SIZE      (114)
#define FORWARDING_EXAMPLE_MAC_ADDRESS_LENGTH   (6)
#define FORWARDING_EXAMPLE_IP_ADDRESS_LENGTH    (4)

/* Number of frames sent in one cycle (frame A, B, C, D) */
#define FORWARDING_EXAMPLE_FRAME_NUM            (4)

/* Time To Live of the IPv4 frames sent by the CPU. The L3 Switch decrements it when it routes a frame. */
#define FORWARDING_EXAMPLE_IPV4_TTL             (64)

/* Size of the receive buffers (the received frames are longer than the sent frames only if the cable carries other
 * traffic; a frame longer than the buffer is received in several descriptors and is not printed). */
#define FORWARDING_EXAMPLE_RX_BUFFER_SIZE       (256)

/* Forwarding table used to classify the frames, selected on the console */
typedef enum e_forwarding_example_table
{
    FORWARDING_EXAMPLE_TABLE_MAC,
    FORWARDING_EXAMPLE_TABLE_VLAN,
    FORWARDING_EXAMPLE_TABLE_LAYER3,
    FORWARDING_EXAMPLE_TABLE_ROUTING,  /* Layer 3 table with the L2/L3 update (TTL, MAC addresses, VLAN ID) */
    FORWARDING_EXAMPLE_TABLE_NUM
} forwarding_example_table_t;

/* Frames sent by the CPU in every cycle */
typedef enum e_forwarding_example_frame
{
    FORWARDING_EXAMPLE_FRAME_A,        /* Forwarded to Port 0               */
    FORWARDING_EXAMPLE_FRAME_B,        /* Forwarded to Port 1               */
    FORWARDING_EXAMPLE_FRAME_C,        /* Rejected, not forwarded           */
    FORWARDING_EXAMPLE_FRAME_D         /* Forwarded to Port 0 and Port 1    */
} forwarding_example_frame_t;

/* Frame counters of the Ethernet MAC (RMAC) of one port */
typedef struct st_forwarding_example_port_counter
{
    uint32_t tx;                       /* Frames transmitted by the port */
    uint32_t rx;                       /* Frames received by the port    */
} forwarding_example_port_counter_t;

extern uint32_t g_tx_queue_index;
extern uint32_t g_tx_frame_count;
extern uint32_t g_tx_skip_count;

void        forwarding_handle_error(fsp_err_t err, const char * p_msg);

/* Forwarding rules and frames */
fsp_err_t   forwarding_example_table_configure(forwarding_example_table_t table);
void        forwarding_example_send_data_set(forwarding_example_table_t table);

/* Transmit descriptor queue */
uint32_t    forwarding_example_transmit_descriptor_initialize(void);
bool        forwarding_example_transmit_update(forwarding_example_frame_t frame);

/* Watch mode: receive descriptor queue and switch configuration */
fsp_err_t   forwarding_example_watch_configure(void);
void        forwarding_example_reception_descriptor_initialize(void);
void        forwarding_example_reception_flush(void);
uint32_t    forwarding_example_reception_update(uint8_t * p_port_num, uint8_t * p_recv_buffer, uint32_t recv_buffer_size);

/* IPv4 header checksum (returns 0 for a header with a correct checksum) */
uint16_t    forwarding_example_ipv4_checksum(const uint8_t * p_header, uint32_t length);

/* Frame counters of the Ethernet ports */
void        forwarding_example_port_counter_get(uint8_t port_num, forwarding_example_port_counter_t * p_counter);
void        forwarding_example_port_counter_clear(void);

#endif /* FORWARDING_H_ */
