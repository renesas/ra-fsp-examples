/***********************************************************************************************************************
 * File Name    : sntp_client_ep.c
 * Description  : Contains data structures and functions used in sntp_client_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "sntp_client_ep.h"

/* Global variables */

/* Packet pool instance (If this is a TrustZone part, the memory must be placed in Non-secure memory) */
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

/* DNS instance */
NX_DNS g_dns0;

/* SNTP client instance */
NX_SNTP_CLIENT g_sntp_client0;

/* Private variable */
static bool s_b_sntp_client_created = false;

/* Private function */
static void sntp_time_update_callback(NX_SNTP_TIME_MESSAGE * p_time_update, NX_SNTP_TIME * p_local_time);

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
 * @brief     This function creates the IP instance and enables ARP, UDP, and ICMP.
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

    /* Enable the Address Resolution Protocol (ARP) */
    err = nx_arp_enable(&g_ip0, &g_ip0_arp_cache_memory[RESET_VALUE], G_IP0_ARP_CACHE_SIZE);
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

    /* Enable the Internet Control Message Protocol (ICMP) for ping */
    err = nx_icmp_enable(&g_ip0);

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

    /* Wait for the link to be enabled */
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

    /* Set the DHCP client packet pool */
    err = nx_dhcp_packet_pool_set(&g_dhcp_client0, &g_packet_pool0);
    if (NX_SUCCESS != err)
    {
        return err;
    }

    /* Start the DHCP client */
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
 * @brief      This function gets the list of the DNS server addresses provided by the DHCP server.
 * @param[out] p_list                   Pointer to the array storing the DNS server addresses.
 * @param[in]  max_count                Maximum number of DNS server addresses the array can store.
 * @param[out] p_count                  Pointer to the number of DNS server addresses retrieved.
 * @retval     NX_SUCCESS               Retrieved successfully.
 * @retval     Any other error codes    Failed to retrieve.
 **********************************************************************************************************************/
UINT dhcp_dns_server_list_get(ULONG * const p_list, UINT max_count, UINT * const p_count)
{
    UINT err = NX_SUCCESS;
    UINT size = IP_V4_SIZE;

    /* Query the DHCP client for the DNS server addresses */
    err = nx_dhcp_user_option_retrieve(&g_dhcp_client0, NX_DHCP_OPTION_DNS_SVR, (UCHAR *)p_list, &size);
    while (NX_DHCP_DEST_TO_SMALL == err)
    {
        /* Increase the buffer size */
        if (size < (max_count * IP_V4_SIZE))
        {
            size = size + IP_V4_SIZE;
            err = nx_dhcp_user_option_retrieve(&g_dhcp_client0, NX_DHCP_OPTION_DNS_SVR, (UCHAR *)p_list, &size);
        }
        else
        {
            break;
        }
    }

    if (NX_SUCCESS == err)
    {
        *p_count = size / IP_V4_SIZE;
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

    /* Obtain the client IP address from this NetX service */
    err = nx_ip_address_get(&g_ip0, p_ip_address, &network_mask);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function creates the DNS client, sets its packet pool, and adds the DNS server address.
 * @param[in] dns_server_address        DNS server address.
 * @retval    NX_SUCCESS                Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
UINT dns_client_init(ULONG dns_server_address)
{
    UINT err = NX_SUCCESS;

    /* Create the DNS instance */
    err = nx_dns_create(&g_dns0, &g_ip0, (UCHAR *)DNS_CLIENT_NAME);
    if (NX_SUCCESS != err)
    {
        return err;
    }

    /* Set the DNS client packet pool */
    err = nx_dns_packet_pool_set(&g_dns0, &g_packet_pool0);
    if (NX_SUCCESS != err)
    {
        return err;
    }

    /* Add the IPv4 DNS server address to the client list */
    err = nx_dns_server_add(&g_dns0, dns_server_address);

    return err;
}

/*******************************************************************************************************************//**
 * @brief      This function resolves the IP address of the SNTP server from its URL.
 * @param[in]  p_server_url             Pointer to the SNTP server URL.
 * @param[out] p_server_address         Pointer to the IP address of the SNTP server.
 * @retval     NX_SUCCESS               Resolved successfully.
 * @retval     Any other error codes    Failed to resolve.
 **********************************************************************************************************************/
UINT dns_host_by_name_get(UCHAR * p_server_url, ULONG * const p_server_address)
{
    UINT err = NX_SUCCESS;

    /* Get the IP address of the SNTP server */
    err = nx_dns_host_by_name_get(&g_dns0, p_server_url, p_server_address, NETWORK_TIMEOUT);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function creates the SNTP client and sets the time update callback function.
 * @param[in] None.
 * @retval    NX_SUCCESS                Created successfully.
 * @retval    Any other error codes     Failed to create.
 **********************************************************************************************************************/
UINT sntp_client_create(void)
{
    UINT err = NX_SUCCESS;

    /* Create the SNTP client instance */
    err = nx_sntp_client_create(&g_sntp_client0, &g_ip0, G_SNTP_CLIENT0_INDEX_NETWORK_INTERFACE, &g_packet_pool0,
                                NULL, NULL, NULL);
    if (NX_SUCCESS != err)
    {
        return err;
    }
    s_b_sntp_client_created = true;

    /* Set the time update callback function */
    err = nx_sntp_client_set_time_update_notify(&g_sntp_client0, sntp_time_update_callback);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function initializes the SNTP client for the unicast or broadcast mode.
 * @param[in] server_address            IP address of the SNTP server.
 * @retval    NX_SUCCESS                Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
UINT sntp_client_mode_init(ULONG server_address)
{
    UINT err = NX_SUCCESS;

#if UNICAST
    /* Initialize the SNTP client for the unicast mode */
    err = nx_sntp_client_initialize_unicast(&g_sntp_client0, server_address);
#else
    /* Initialize the SNTP client for the broadcast mode */
    err = nx_sntp_client_initialize_broadcast(&g_sntp_client0, NX_NULL, server_address);
#endif /* UNICAST */

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function sets the base local time of the SNTP client.
 * @param[in] None.
 * @retval    NX_SUCCESS                Set successfully.
 * @retval    Any other error codes     Failed to set.
 **********************************************************************************************************************/
UINT sntp_client_base_time_set(void)
{
    UINT err = NX_SUCCESS;

    /* Set the base local time for the SNTP client */
    err = nx_sntp_client_set_local_time(&g_sntp_client0, SNTP_BASE_SECONDS, SNTP_BASE_FRACTION);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function starts the SNTP client service for the unicast or broadcast mode.
 * @param[in] None.
 * @retval    NX_SUCCESS                Started successfully.
 * @retval    Any other error codes     Failed to start.
 **********************************************************************************************************************/
UINT sntp_client_run(void)
{
    UINT err = NX_SUCCESS;

#if UNICAST
    /* Start the SNTP client service for the unicast mode */
    err = nx_sntp_client_run_unicast(&g_sntp_client0);
#else
    /* Start the SNTP client service for the broadcast mode */
    err = nx_sntp_client_run_broadcast(&g_sntp_client0);
#endif /* UNICAST */

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function stops the SNTP client service.
 * @param[in] None.
 * @retval    NX_SUCCESS                Stopped successfully.
 * @retval    Any other error codes     Failed to stop.
 **********************************************************************************************************************/
UINT sntp_client_stop(void)
{
    UINT err = NX_SUCCESS;

    /* Stop the SNTP client service */
    err = nx_sntp_client_stop(&g_sntp_client0);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function deletes the SNTP client instance.
 * @param[in] None.
 * @retval    NX_SUCCESS                Deleted successfully.
 * @retval    Any other error codes     Failed to delete.
 **********************************************************************************************************************/
UINT sntp_client_delete(void)
{
    UINT err = NX_SUCCESS;

    /* Delete the SNTP client instance */
    err = nx_sntp_client_delete(&g_sntp_client0);
    if (NX_SUCCESS == err)
    {
        s_b_sntp_client_created = false;
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function de-initializes the SNTP client if it has been created.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void sntp_client_deinit(void)
{
    /* Delete the SNTP client only if it has been created */
    if (s_b_sntp_client_created)
    {
        nx_sntp_client_delete(&g_sntp_client0);
        s_b_sntp_client_created = false;
    }
}

/*******************************************************************************************************************//**
 * @brief     This function waits for the SNTP time update event.
 * @param[in] wait_time                 Wait time for the event in ticks.
 * @retval    TX_SUCCESS                The time update event is received.
 * @retval    Any other error codes     The time update event is not received within the wait time.
 **********************************************************************************************************************/
UINT sntp_update_event_wait(ULONG wait_time)
{
    UINT err = TX_SUCCESS;
    ULONG actual_events = RESET_VALUE;

    /* Wait for a server update event */
    err = tx_event_flags_get(&g_sntp_flags, SNTP_UPDATE_EVENT, TX_OR_CLEAR, &actual_events, wait_time);
    if ((TX_SUCCESS == err) && (SNTP_UPDATE_EVENT != actual_events))
    {
        err = TX_NO_EVENTS;
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief      This function checks if the SNTP client is receiving time updates from the server.
 * @param[out] p_server_status          Pointer to the status of the time updates (NX_TRUE or NX_FALSE).
 * @retval     NX_SUCCESS               Checked successfully.
 * @retval     Any other error codes    Failed to check.
 **********************************************************************************************************************/
UINT sntp_server_status_check(UINT * const p_server_status)
{
    UINT err = NX_SUCCESS;

    /* Check if the SNTP client is receiving updates from the server */
    err = nx_sntp_client_receiving_updates(&g_sntp_client0, p_server_status);

    return err;
}

/*******************************************************************************************************************//**
 * @brief      This function gets the current network time from the SNTP client as a date and time string.
 * @param[out] p_time_data              Pointer to the buffer storing the date and time string.
 * @param[in]  size                     Size of the buffer in bytes.
 * @retval     NX_SUCCESS               Got successfully.
 * @retval     Any other error codes    Failed to get.
 **********************************************************************************************************************/
UINT sntp_network_time_get(CHAR * const p_time_data, UINT size)
{
    UINT err = NX_SUCCESS;
    ULONG seconds = RESET_VALUE;
    ULONG fraction = RESET_VALUE;

    /* Retrieve the current local time from the SNTP client */
    err = nx_sntp_client_get_local_time_extended(&g_sntp_client0, &seconds, &fraction, p_time_data, SNTP_TIME_LENGTH);
    if (NX_SUCCESS != err)
    {
        return err;
    }

    /* Convert the NTP time to a readable date and time string */
    err = nx_sntp_client_utility_display_date_time(&g_sntp_client0, p_time_data, size);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function is a callback for NetX Duo SNTP client module.
 * @param[in] p_time_update               Pointer to the SNTP time update message.
 * @param[in] p_local_time                Pointer to the local time structure.
 * @retval    None.
 **********************************************************************************************************************/
static void sntp_time_update_callback(NX_SNTP_TIME_MESSAGE * p_time_update, NX_SNTP_TIME * p_local_time)
{
    NX_PARAMETER_NOT_USED(p_time_update);
    NX_PARAMETER_NOT_USED(p_local_time);

    /* Set the SNTP time update event flag */
    tx_event_flags_set(&g_sntp_flags, SNTP_UPDATE_EVENT, TX_OR);
}
