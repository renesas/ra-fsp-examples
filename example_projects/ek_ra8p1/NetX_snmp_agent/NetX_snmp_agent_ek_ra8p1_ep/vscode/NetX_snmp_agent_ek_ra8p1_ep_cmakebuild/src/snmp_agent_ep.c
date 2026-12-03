/***********************************************************************************************************************
 * File Name    : snmp_agent_ep.c
 * Description  : Contains data structures and functions used in snmp_agent_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "snmp_agent_ep.h"

/* Global variables */

/* Packet pool instance (If this is a Trustzone part, the memory must be placed in Non-secure memory) */
NX_PACKET_POOL g_packet_pool0;
uint8_t g_packet_pool0_pool_memory[G_PACKET_POOL0_PACKET_NUM * (G_PACKET_POOL0_PACKET_SIZE + sizeof(NX_PACKET))]\
        BSP_ALIGN_VARIABLE(4);

/* IP instance */
NX_IP g_ip0;

/* Stack memory for g_ip0 */
uint8_t g_ip0_stack_memory[G_IP0_TASK_STACK_SIZE] BSP_PLACE_IN_SECTION(".stack.g_ip0")\
        BSP_ALIGN_VARIABLE(BSP_STACK_ALIGNMENT);

/* ARP cache memory for g_ip0 */
uint8_t g_ip0_arp_cache_memory[G_IP0_ARP_CACHE_SIZE] BSP_ALIGN_VARIABLE(4);

/* DHCP instance */
NX_DHCP g_dhcp_client0;

/* SNMP agent instance */
NX_SNMP_AGENT g_snmp_agent0;
uint8_t g_snmp_agent0_stack_memory[NX_SNMP_AGENT_THREAD_STACK_SIZE] BSP_PLACE_IN_SECTION(".stack.g_snmp_agent0")\
        BSP_ALIGN_VARIABLE(BSP_STACK_ALIGNMENT);

/* Private variables */
static bool s_dhcp_client_created = false;
static bool s_snmp_agent_created = false;
static UCHAR s_kit_name[KIT_NAME_SIZE] = "Renesas";
static ULONG s_oid_var = 1234U;

#if SNMP_V3
/* Authentication key and privacy key of the SNMPv3 */
static NX_SNMP_SECURITY_KEY s_v3_authentication_key;
static NX_SNMP_SECURITY_KEY s_v3_privacy_key;
#endif /* SNMP_V3 */

/* MIB entry list */
mib_entry_t g_mib_entries[] =
{
    {(UCHAR *)KIT_NAME_OID, &s_oid_var, mib_integer_get, mib_integer_set},
    {NX_NULL, NX_NULL, NX_NULL, NX_NULL}
};

/*******************************************************************************************************************//**
 * @brief     This function initializes the NetX system.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void nx_common_init(void)
{
    /* Initialize the NetX system */
    nx_system_initialize();
}

/*******************************************************************************************************************//**
 * @brief     This function creates the packet pool.
 * @param[in] None.
 * @retval    NX_SUCCESS                Created successfully.
 * @retval    Any other error codes     Failed to create.
 **********************************************************************************************************************/
UINT packet_pool_init(void)
{
    UINT err = NX_SUCCESS;

    /* Create the packet pool */
    err = nx_packet_pool_create(&g_packet_pool0, PACKET_POOL_NAME, G_PACKET_POOL0_PACKET_SIZE,
                                &g_packet_pool0_pool_memory[0],
                                G_PACKET_POOL0_PACKET_NUM * (G_PACKET_POOL0_PACKET_SIZE + sizeof(NX_PACKET)));

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function creates the IP instance and enables ARP, UDP, ICMP, and IP fragmentation.
 * @param[in] None.
 * @retval    NX_SUCCESS                Created successfully.
 * @retval    Any other error codes     Failed to create.
 **********************************************************************************************************************/
UINT ip_init(void)
{
    UINT err = NX_SUCCESS;

    /* Create the IP instance */
    err = nx_ip_create(&g_ip0, IP_NAME, G_IP0_ADDRESS, G_IP0_SUBNET_MASK, &g_packet_pool0, g_netxduo_ether_0,
                       &g_ip0_stack_memory[0], G_IP0_TASK_STACK_SIZE, G_IP0_TASK_PRIORITY);
    if (NX_SUCCESS != err)
    {
        return err;
    }

    /* Set the gateway address if it is configured */
    if (IP_ADDRESS(0, 0, 0, 0) != G_IP0_GATEWAY_ADDRESS)
    {
        err = nx_ip_gateway_address_set(&g_ip0, G_IP0_GATEWAY_ADDRESS);
        if (NX_SUCCESS != err)
        {
            return err;
        }
    }

    /* Enable the Address Resolution Protocol (ARP) */
    err = nx_arp_enable(&g_ip0, &g_ip0_arp_cache_memory[0], G_IP0_ARP_CACHE_SIZE);
    if (NX_SUCCESS != err)
    {
        return err;
    }

    /* Enable the UDP */
    err = nx_udp_enable(&g_ip0);
    if (NX_SUCCESS != err)
    {
        return err;
    }

    /* Enable the Internet Control Message Protocol (ICMP) */
    err = nx_icmp_enable(&g_ip0);
    if (NX_SUCCESS != err)
    {
        return err;
    }

    /* Enable the IP fragmentation */
    err = nx_ip_fragment_enable(&g_ip0);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function waits for the Ethernet link to be enabled.
 * @param[in] None.
 * @retval    NX_SUCCESS                The link is enabled.
 * @retval    Any other error codes     The link is not enabled within the wait time.
 **********************************************************************************************************************/
UINT ip_link_check(void)
{
    UINT err = NX_SUCCESS;
    ULONG current_state = RESET_VALUE;

    /* Check the Ethernet link status */
    err = nx_ip_status_check(&g_ip0, NX_IP_LINK_ENABLED, &current_state, LINK_ENABLE_WAIT_TIME);
    if ((NX_SUCCESS == err) && (NX_IP_LINK_ENABLED != current_state))
    {
        err = NX_NOT_ENABLED;
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function creates the DHCP client, sets its packet pool, and starts it.
 * @param[in] None.
 * @retval    NX_SUCCESS                Initialized and started successfully.
 * @retval    Any other error codes     Failed to initialize or to start.
 **********************************************************************************************************************/
UINT dhcp_client_init(void)
{
    UINT err = NX_SUCCESS;

    /* Create the DHCP instance */
    err = nx_dhcp_create(&g_dhcp_client0, &g_ip0, DHCP_CLIENT_NAME);
    if (NX_SUCCESS != err)
    {
        return err;
    }
    s_dhcp_client_created = true;

    /* Set the DHCP client packet pool */
    err = nx_dhcp_packet_pool_set(&g_dhcp_client0, &g_packet_pool0);
    if (NX_SUCCESS != err)
    {
        return err;
    }

    /* Start the DHCP client service */
    err = nx_dhcp_start(&g_dhcp_client0);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function waits until an IP address is acquired via DHCP.
 * @param[in] None.
 * @retval    NX_SUCCESS                An IP address is acquired.
 * @retval    Any other error codes     No IP address is acquired within the wait time.
 **********************************************************************************************************************/
UINT ip_address_resolved_wait(void)
{
    UINT err = NX_SUCCESS;
    ULONG requested_status = RESET_VALUE;

    /* Wait until an IP address is acquired via DHCP */
    err = nx_ip_status_check(&g_ip0, NX_IP_ADDRESS_RESOLVED, &requested_status, LINK_ENABLE_WAIT_TIME);
    if ((NX_SUCCESS == err) && (NX_IP_ADDRESS_RESOLVED != requested_status))
    {
        err = NX_NOT_SUCCESSFUL;
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief      This function gets the IP address assigned to the client.
 * @param[out] p_ip_address             Pointer to the IP address.
 * @retval     NX_SUCCESS               Got successfully.
 * @retval     Any other error codes    Failed to get.
 **********************************************************************************************************************/
UINT ip_address_get(ULONG * const p_ip_address)
{
    UINT err = NX_SUCCESS;
    ULONG network_mask = RESET_VALUE;

    /* Retrieve the client IP address and the network mask */
    err = nx_ip_address_get(&g_ip0, p_ip_address, &network_mask);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function creates the SNMP agent instance.
 * @param[in] p_username_handler        Pointer to the function validating the username of a request.
 * @param[in] p_get_handler             Pointer to the function handling a GET request.
 * @param[in] p_set_handler             Pointer to the function handling a SET request.
 * @retval    NX_SUCCESS                Created successfully.
 * @retval    Any other error codes     Failed to create.
 **********************************************************************************************************************/
UINT snmp_agent_init(snmp_username_handler_t p_username_handler, snmp_object_handler_t p_get_handler,
                     snmp_object_handler_t p_set_handler)
{
    UINT err = NX_SUCCESS;

    /* Create the SNMP agent instance */
    err = nx_snmp_agent_create(&g_snmp_agent0, SNMP_AGENT_NAME, &g_ip0, g_snmp_agent0_stack_memory,
                               NX_SNMP_AGENT_THREAD_STACK_SIZE, &g_packet_pool0, p_username_handler, p_get_handler,
                               p_get_handler, p_set_handler);
    if (NX_SUCCESS == err)
    {
        s_snmp_agent_created = true;
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function sets the private and public community strings of the SNMP agent.
 * @param[in] None.
 * @retval    NX_SUCCESS                Set successfully.
 * @retval    Any other error codes     Failed to set.
 **********************************************************************************************************************/
UINT snmp_agent_community_set(void)
{
    UINT err = NX_SUCCESS;

    /* Set the SNMP private community string */
    err = nx_snmp_agent_private_string_set(&g_snmp_agent0, (UCHAR *)SNMP_W_COMMUNITY);
    if (NX_SUCCESS != err)
    {
        return err;
    }

    /* Set the SNMP public community string */
    err = nx_snmp_agent_public_string_set(&g_snmp_agent0, (UCHAR *)SNMP_UNAME);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function sets the context engine ID and creates and uses the authentication and privacy keys of the
 *            SNMPv3.
 * @param[in] None.
 * @retval    NX_SUCCESS                Set successfully.
 * @retval    Any other error codes     Failed to set.
 **********************************************************************************************************************/
UINT snmp_agent_v3_keys_set(void)
{
    UINT err = NX_SUCCESS;

#if SNMP_V3
    UCHAR context_engine_id[] = {0x80, 0x00, 0xC7, 0x38, 0x03, 0x00, 0x30, 0x55, 0x23, 0x44, 0x55};

    /* Set the context engine ID */
    err = nx_snmp_agent_context_engine_set(&g_snmp_agent0, context_engine_id, sizeof(context_engine_id));
    if (NX_SUCCESS != err)
    {
        return err;
    }

    /* To use an SHA key, replace nx_snmp_agent_md5_key_create with nx_snmp_agent_sha_key_create */
    /* Create an authentication key */
    err = nx_snmp_agent_md5_key_create(&g_snmp_agent0, (UCHAR *)SNMP_V3_AUTH_KEY, &s_v3_authentication_key);
    if (NX_SUCCESS != err)
    {
        return err;
    }

    /* Use the authentication key */
    err = nx_snmp_agent_authenticate_key_use(&g_snmp_agent0, &s_v3_authentication_key);
    if (NX_SUCCESS != err)
    {
        return err;
    }

    /* Create a privacy key */
    err = nx_snmp_agent_md5_key_create(&g_snmp_agent0, (UCHAR *)SNMP_V3_PRIV_KEY, &s_v3_privacy_key);
    if (NX_SUCCESS != err)
    {
        return err;
    }

    /* Use the privacy key */
    err = nx_snmp_agent_privacy_key_use(&g_snmp_agent0, &s_v3_privacy_key);
#endif /* SNMP_V3 */

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function starts the SNMP agent.
 * @param[in] None.
 * @retval    NX_SUCCESS                Started successfully.
 * @retval    Any other error codes     Failed to start.
 **********************************************************************************************************************/
UINT snmp_agent_start(void)
{
    UINT err = NX_SUCCESS;

    /* Start the SNMP instance */
    err = nx_snmp_agent_start(&g_snmp_agent0);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function sends an SNMP trap version 2 with the kit name to the SNMP manager.
 * @param[in] None.
 * @retval    NX_SUCCESS                Sent successfully.
 * @retval    Any other error codes     Failed to send.
 **********************************************************************************************************************/
UINT snmp_trap_v2_send(void)
{
    UINT err = NX_SUCCESS;
    NX_SNMP_TRAP_OBJECT trap_list[2];
    NX_SNMP_OBJECT_DATA trap_data;

    /* Get the SNMP object data string from the kit name */
    err = nx_snmp_object_string_get((void *)s_kit_name, &trap_data);
    if (NX_SUCCESS != err)
    {
        return err;
    }

    trap_list[0].nx_snmp_object_string_ptr = (UCHAR *)KIT_NAME_OID;
    trap_list[0].nx_snmp_object_data = &trap_data;
    trap_list[1].nx_snmp_object_string_ptr = NULL;

    /* Send an SNMPv2 trap to the manager */
    err = nx_snmp_agent_trapv2_send(&g_snmp_agent0, MANAGER_IP_ADDRESS, (UCHAR *)SNMP_TRAP_COMMUNITY,
                                    NX_SNMP_TRAP_COLDSTART, tx_time_get(), trap_list);

    return err;
}

/*******************************************************************************************************************//**
 * @brief      This function finds the MIB entry matching a requested OID.
 * @param[in]  p_object_requested       Pointer to the requested OID string (in dotted decimal format).
 * @param[out] p_index                  Pointer to the index of the MIB entry found.
 * @retval     NX_SUCCESS               The MIB entry is found.
 * @retval     Any other error codes    The MIB entry is not found.
 **********************************************************************************************************************/
UINT mib_entry_find(UCHAR * p_obj, UINT * p_index)
{
    UINT err = NX_SNMP_ERROR;
    UINT index = RESET_VALUE;

    while (NULL != g_mib_entries[index].object_name)
    {
        err = nx_snmp_object_compare(p_obj, g_mib_entries[index].object_name);
        if (NX_SUCCESS == err)
        {
            *p_index = index;
            break;
        }
        index++;
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief      This function gets the integer value from an SNMP object data source.
 * @param[in]  source_ptr               Pointer to the SNMP object source.
 * @param[out] object_data              Pointer to the SNMP object data structure.
 * @retval     NX_SUCCESS               Got successfully.
 * @retval     Any other error codes    Failed to get.
 **********************************************************************************************************************/
UINT mib_integer_get(VOID * p_src, NX_SNMP_OBJECT_DATA * object_data)
{
    UINT err = NX_SUCCESS;

    /* Get the integer value from the SNMP object source */
    err = nx_snmp_object_integer_get(p_src, object_data);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function sets the integer value to an SNMP object data destination.
 * @param[in] destination_ptr           Pointer to the SNMP object data destination.
 * @param[in] object_data               Pointer to the SNMP object data structure.
 * @retval    NX_SUCCESS                Set successfully.
 * @retval    Any other error codes     Failed to set.
 **********************************************************************************************************************/
UINT mib_integer_set(VOID * p_des, NX_SNMP_OBJECT_DATA * object_data)
{
    UINT err = NX_SUCCESS;

    /* Set the integer value to the SNMP object destination */
    err = nx_snmp_object_integer_set(p_des, object_data);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function de-initializes the SNMP agent if it has been created.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void snmp_agent_deinit(void)
{
    /* Delete the SNMP agent only if it has been created */
    if (s_snmp_agent_created)
    {
        nx_snmp_agent_delete(&g_snmp_agent0);
        s_snmp_agent_created = false;
    }
}

/*******************************************************************************************************************//**
 * @brief     This function de-initializes the DHCP client if it has been created.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void dhcp_client_deinit(void)
{
    /* Delete the DHCP client only if it has been created */
    if (s_dhcp_client_created)
    {
        nx_dhcp_delete(&g_dhcp_client0);
        s_dhcp_client_created = false;
    }
}
