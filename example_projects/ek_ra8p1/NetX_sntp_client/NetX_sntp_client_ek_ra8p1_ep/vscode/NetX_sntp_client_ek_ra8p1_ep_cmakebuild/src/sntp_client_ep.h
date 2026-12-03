/***********************************************************************************************************************
 * File Name    : sntp_client_ep.h
 * Description  : Contains macros, data structures, and functions used in sntp_client_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef SNTP_CLIENT_EP_H_
#define SNTP_CLIENT_EP_H_

#include <stdbool.h>
#include "sntp_client_thread.h"
#include "terminal.h"

/* Macro for the reset value */
#define RESET_VALUE                     (0x00)

/* Macro for the null character */
#define NULL_CHAR                       ('\0')

/* Macros for the names of the NetX Duo resources */
#define PACKET_POOL_NAME                "g_packet_pool0 Packet Pool"
#define IP_NAME                         "g_ip0 IP Instance"
#define DHCP_CLIENT_NAME                "g_dhcp_client0"
#define DNS_CLIENT_NAME                 "g_dns0"

/* Macro for the wait time for the link and the DHCP IP address. This timeout is defined for 10 seconds */
#define LINK_ENABLE_WAIT_TIME           (10U * TX_TIMER_TICKS_PER_SECOND)

/* Macro for the wait time for the SNTP time update event in the init mode. This timeout is defined for 30 seconds */
#define INIT_MODE_EVENT_WAIT_TIME       (30U * TX_TIMER_TICKS_PER_SECOND)

/* Macro for the wait time for the SNTP time update event in the retry mode. This timeout is defined for 5 seconds */
#define RETRY_MODE_EVENT_WAIT_TIME      (5U * TX_TIMER_TICKS_PER_SECOND)

/* Macro for the timeout for DNS resolution. This timeout is defined for 60 seconds */
#define NETWORK_TIMEOUT                 (60U * TX_TIMER_TICKS_PER_SECOND)

/* Macros for the DNS server list */
#define IP_V4_SIZE                      (4U)
#define MAX_DNS_SERVERS                 (5U)

/* Macro for the SNTP client time update event */
#define SNTP_UPDATE_EVENT               (1U)

/* Macro to select the SNTP client mode. Set it to 1 for the unicast mode or to 0 for the broadcast mode */
#define UNICAST                         (1U)

/* Macro for the maximum number of server URLs */
#define SERVER_URL_MAX_VAL              (4U)

/* Macros for the base local time of the SNTP client: Jan 24, 2012 UTC */
#define SNTP_BASE_SECONDS               (0xD2C96B90UL)
#define SNTP_BASE_FRACTION              (0xA132DB1EUL)

/* Macro for the length of the time string requested from the SNTP client */
#define SNTP_TIME_LENGTH                (100U)

/* Union for splitting an IPv4 address into its four bytes */
typedef union
{
    ULONG ip_address;
    struct
    {
        UCHAR ip_d;
        UCHAR ip_c;
        UCHAR ip_b;
        UCHAR ip_a;
    } IP_t;
} ip_address_t;

/* Enumeration for SNTP client modes */
typedef enum sntp_client_mode
{
    INIT_MODE,
    RETRY_MODE
} sntp_client_mode_t;

/* Function declarations */
void nx_common_init(void);
UINT packet_pool_init(void);
UINT ip_init(void);
UINT ip_link_check(void);
UINT dhcp_client_init(void);
UINT ip_address_resolved_wait(void);
UINT dhcp_dns_server_list_get(ULONG * const p_list, UINT max_count, UINT * const p_count);
UINT ip_address_get(ULONG * const p_ip_address);
UINT dns_client_init(ULONG dns_server_address);
UINT dns_host_by_name_get(UCHAR * p_server_url, ULONG * const p_server_address);
UINT sntp_client_create(void);
UINT sntp_client_mode_init(ULONG server_address);
UINT sntp_client_base_time_set(void);
UINT sntp_client_run(void);
UINT sntp_client_stop(void);
UINT sntp_client_delete(void);
void sntp_client_deinit(void);
UINT sntp_update_event_wait(ULONG wait_time);
UINT sntp_server_status_check(UINT * const p_server_status);
UINT sntp_network_time_get(CHAR * const p_time_data, UINT size);

#endif /* SNTP_CLIENT_EP_H_ */
