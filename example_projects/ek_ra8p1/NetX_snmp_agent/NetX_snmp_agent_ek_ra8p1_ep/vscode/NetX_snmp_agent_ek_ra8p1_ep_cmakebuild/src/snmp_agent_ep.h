/***********************************************************************************************************************
 * File Name    : snmp_agent_ep.h
 * Description  : Contains macros, data structures, and functions used in snmp_agent_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef SNMP_AGENT_EP_H_
#define SNMP_AGENT_EP_H_

#include <stdbool.h>
#include "snmp_thread.h"
#include "terminal.h"

/* Macro for the reset value */
#define RESET_VALUE                     (0x00)

/* Macro for the null character */
#define NULL_CHAR                       ('\0')

/* Macros for the names of the NetX Duo resources */
#define PACKET_POOL_NAME                "g_packet_pool0 Packet Pool"
#define IP_NAME                         "g_ip0 IP Instance"
#define DHCP_CLIENT_NAME                "g_dhcp_client0"
#define SNMP_AGENT_NAME                 "g_snmp_agent0"

/* Macro for the wait time for the link and the DHCP IP address. This timeout is defined for 10 seconds */
#define LINK_ENABLE_WAIT_TIME           (10U * TX_TIMER_TICKS_PER_SECOND)

/* Macro for the IPv4 address of the SNMP manager. Update it to the IP address of the host running the SNMP manager */
#define MANAGER_IP_ADDRESS              (IP_ADDRESS(10, 231, 8, 91))

/* Macro to enable the SNMPv3 support */
#define SNMP_V3                         (1U)

/* Macro for the size of the kit name string */
#define KIT_NAME_SIZE                   (10U)

/* Macro for the object identifier (OID) of the kit name */
#define KIT_NAME_OID                    "1.3.6.1.4.1.51000.1.4.0"

/* Macros for the SNMP community strings */
#define SNMP_UNAME                      "public"
#define SNMP_W_COMMUNITY                "private"
#define SNMP_TRAP_COMMUNITY             "public"

/* Macros for the SNMPv3 authentication and privacy keys */
#define SNMP_V3_AUTH_KEY                "authpassword"
#define SNMP_V3_PRIV_KEY                "privpassword"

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

/* MIB data structure */
typedef struct mib_entry
{
    UCHAR * object_name;
    void * object_value_ptr;
    UINT (* object_get_callback)(VOID * source_ptr, NX_SNMP_OBJECT_DATA * object_data);
    UINT (* object_set_callback)(VOID * destination_ptr, NX_SNMP_OBJECT_DATA * object_data);
} mib_entry_t;

/* Type for the function validating the username of an SNMP request */
typedef UINT (* snmp_username_handler_t)(NX_SNMP_AGENT * agent_ptr, UCHAR * username);

/* Type for the function handling an SNMP GET or SET request */
typedef UINT (* snmp_object_handler_t)(NX_SNMP_AGENT * agent_ptr, UCHAR * object_requested,
                                       NX_SNMP_OBJECT_DATA * object_data);

/* External variable - Defined in snmp_agent_ep.c */
extern mib_entry_t g_mib_entries[];

/* Function declarations */
void nx_common_init(void);
UINT packet_pool_init(void);
UINT ip_init(void);
UINT ip_link_check(void);
UINT dhcp_client_init(void);
UINT ip_address_resolved_wait(void);
UINT ip_address_get(ULONG * const p_ip_address);
UINT snmp_agent_init(snmp_username_handler_t p_username_handler, snmp_object_handler_t p_get_handler,
                     snmp_object_handler_t p_set_handler);
UINT snmp_agent_community_set(void);
UINT snmp_agent_v3_keys_set(void);
UINT snmp_agent_start(void);
UINT snmp_trap_v2_send(void);
UINT mib_entry_find(UCHAR * p_obj, UINT * p_index);
UINT mib_integer_get(VOID * p_src, NX_SNMP_OBJECT_DATA * object_data);
UINT mib_integer_set(VOID * p_des, NX_SNMP_OBJECT_DATA * object_data);
void snmp_agent_deinit(void);
void dhcp_client_deinit(void);

#endif /* SNMP_AGENT_EP_H_ */
