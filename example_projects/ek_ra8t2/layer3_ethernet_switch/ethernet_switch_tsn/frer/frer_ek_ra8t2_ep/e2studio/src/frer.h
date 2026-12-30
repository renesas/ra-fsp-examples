/***********************************************************************************************************************
 * File Name    : frer.h
 * Description  : Contains macros, data structures, and function declarations for the Layer 3 Switch forwarding rules
 *                (FRER replication / elimination) and the TX / RX descriptor queues used by the FRER example.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#ifndef FRER_H_
#define FRER_H_

#include "bsp_api.h"

#define FRER_EXAMPLE_ETHERNET_PORT_NUM          (2)
#define FRER_EXAMPLE_ETHERNET_FRAME_SIZE        (1514)

/* Sequence history length of the FRER sequence recovery (duplicate detection algorithm).
 * 0     : match algorithm. A frame is a duplicate if its sequence number equals the previous one.
 * 1..15 : vector algorithm. A history window of (value + 1) frames is used, so copies that arrive out of order
 *         are also detected. */
#define FRER_EXAMPLE_HISTORY_LENGTH_MATCH       (0U)
#define FRER_EXAMPLE_HISTORY_LENGTH_VECTOR      (7U)

/* Frame layout seen by the CPU: DA(6) SA(6) R-TAG(6) EtherType(2) IPv4(20) UDP(8) payload */
#define FRER_EXAMPLE_RTAG_SEQUENCE_NUM_OFFSET   (16U)
#define FRER_EXAMPLE_APP_PAYLOAD_OFFSET         (48U)
#define FRER_EXAMPLE_APP_COUNTER_LENGTH         (8U)

/* Role of the board, selected on the console at startup */
typedef enum e_frer_example_role
{
    FRER_EXAMPLE_ROLE_SENDER,
    FRER_EXAMPLE_ROLE_RECEIVER
} frer_example_role_t;

extern uint32_t g_tx_queue_index;
extern uint32_t g_tx_frame_count;
extern uint32_t g_tx_skip_count;
extern uint32_t g_rx_queue_index_port[FRER_EXAMPLE_ETHERNET_PORT_NUM];

void     frer_handle_error(fsp_err_t err, const char * p_msg);
void     frer_example_mac_address_set(frer_example_role_t role);

/* Sender */
void     frer_example_sender_table_configure(void);
uint32_t frer_example_transmit_descriptor_initialize(void);
bool     frer_example_transmit_update(void);

/* Receiver */
void     frer_example_receiver_table_configure(uint32_t sequence_history_length);
uint32_t frer_example_reception_descriptor_initialize(uint8_t port_num);
uint32_t frer_example_reception_update(uint8_t port_num, uint8_t * p_recv_buffer, uint32_t recv_buffer_size);
uint32_t frer_example_discard_count_get(void);

#endif /* FRER_H_ */
