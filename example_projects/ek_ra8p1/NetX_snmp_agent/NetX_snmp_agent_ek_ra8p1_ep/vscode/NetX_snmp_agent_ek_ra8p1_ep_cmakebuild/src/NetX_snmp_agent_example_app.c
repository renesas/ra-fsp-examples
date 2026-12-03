/***********************************************************************************************************************
 * File Name    : NetX_snmp_agent_example_app.c
 * Description  : Example application layer for the NetX SNMP agent EP.
 *                - All printing via printf (routed to UART via user stdio library) in the terminal thread.
 *                - snmp_thread_entry.c calls a single function: snmp_thread_entry_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "snmp_agent_ep.h"
#include "NetX_snmp_agent_example_app.h"

/* Private functions */
static bool dhcp_ip_address_wait(void);
static bool snmp_agent_services_init(void);
static UINT snmp_username_handler(NX_SNMP_AGENT * agent_ptr, UCHAR * username);
static UINT snmp_get_handler(NX_SNMP_AGENT * agent_ptr, UCHAR * object_requested, NX_SNMP_OBJECT_DATA * object_data);
static UINT snmp_set_handler(NX_SNMP_AGENT * agent_ptr, UCHAR * object_requested, NX_SNMP_OBJECT_DATA * object_data);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the SNMP thread.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void snmp_thread_entry_run(void)
{
    UINT status = NX_SUCCESS;
    CHAR input_char[TERM_IP_MAX_SIZE] = {NULL_CHAR};

    /* Initialize the Terminal thread */
    term_thread_init_check();

    /* Print the EP banner and information */
    term_print_data(TERM_OP_MSG_BANNER, RESET_VALUE, NULL);

    /* Initialize the NetX system */
    nx_common_init();

    /* Initialize the packet pool */
    status = packet_pool_init();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("packet_pool_init failed");
        ERROR_TRAP(status);
        return;
    }

    /* Create the IP instance */
    status = ip_init();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ip_init failed");
        ERROR_TRAP(status);
        return;
    }

    /* Wait for the IP link to be enabled */
    status = ip_link_check();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ip_link_check failed");
        ERROR_TRAP(status);
        return;
    }
    PRINT_INFO_STR("Ethernet link is up");

    /* Initialize the DHCP client */
    status = dhcp_client_init();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("dhcp_client_init failed");
        ERROR_TRAP(status);
        return;
    }

    /* Wait for an IP address from the DHCP server and print it */
    if (!dhcp_ip_address_wait())
    {
        return;
    }
    PRINT_INFO_STR("Network initialization completed. Initializing SNMP agent services.");

    /* Create the SNMP agent */
    status = snmp_agent_init(snmp_username_handler, snmp_get_handler, snmp_set_handler);
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("snmp_agent_init failed");
        ERROR_TRAP(status);
        return;
    }
    PRINT_INFO_STR("SNMP agent created successfully");

    /* Initialize and start the SNMP agent services */
    if (!snmp_agent_services_init())
    {
        return;
    }

    /* Print the SNMP agent menu */
    term_print_data(TERM_OP_MSG_MENU, RESET_VALUE, NULL);

    while (true)
    {
        /* Get a character of user input through the terminal thread */
        status = term_ip_get(input_char, sizeof(input_char));
        if (TX_SUCCESS == status)
        {
            /* Send an SNMP trap to the manager */
            status = snmp_trap_v2_send();
            if (NX_SUCCESS != status)
            {
                PRINT_ERR_STR("snmp_trap_v2_send failed");
                ERROR_TRAP(status);
                return;
            }
            PRINT_INFO_STR("Trap sent to manager successfully");

            /* Print the SNMP agent menu */
            term_print_data(TERM_OP_MSG_MENU, RESET_VALUE, NULL);
        }

        tx_thread_sleep(1);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function waits until an IP address is acquired via DHCP and prints the client IP address.
 * @param[in] None.
 * @retval    true                      Operated successfully.
 * @retval    false                     Failed to operate.
 **********************************************************************************************************************/
static bool dhcp_ip_address_wait(void)
{
    UINT status = NX_SUCCESS;
    ULONG client_ip_address = RESET_VALUE;

    /* Wait until an IP address is acquired via DHCP */
    status = ip_address_resolved_wait();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ip_address_resolved_wait failed");
        ERROR_TRAP(status);
        return false;
    }
    PRINT_INFO_STR("IP address acquired via DHCP successfully");

    /* Obtain the client IP address from this NetX service */
    status = ip_address_get(&client_ip_address);
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ip_address_get failed");
        ERROR_TRAP(status);
        return false;
    }

    /* Print the client IP address */
    term_print_data(TERM_OP_MSG_CLIENT_IP, sizeof(client_ip_address), &client_ip_address);

    return true;
}

/*******************************************************************************************************************//**
 * @brief     This function sets the community strings and the SNMPv3 keys, and starts the SNMP agent.
 * @param[in] None.
 * @retval    true                      Operated successfully.
 * @retval    false                     Failed to operate.
 **********************************************************************************************************************/
static bool snmp_agent_services_init(void)
{
    UINT status = NX_SUCCESS;

    /* Set the SNMP private and public community strings */
    status = snmp_agent_community_set();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("snmp_agent_community_set failed");
        ERROR_TRAP(status);
        return false;
    }

    /* Set the SNMPv3 keys */
    status = snmp_agent_v3_keys_set();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("snmp_agent_v3_keys_set failed");
        ERROR_TRAP(status);
        return false;
    }

    /* Start the SNMP agent */
    status = snmp_agent_start();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("snmp_agent_start failed");
        ERROR_TRAP(status);
        return false;
    }
    PRINT_INFO_STR("SNMP agent started successfully and is ready for use");

    return true;
}

/*******************************************************************************************************************//**
 * @brief     This function validates the username of a request.
 * @param[in] agent_ptr                 Pointer to the SNMP agent control block.
 * @param[in] username                  Pointer to the username string to be validated.
 * @retval    NX_SUCCESS                The username is valid.
 * @retval    NX_SNMP_ERROR             The username is invalid.
 **********************************************************************************************************************/
static UINT snmp_username_handler(NX_SNMP_AGENT * agent_ptr, UCHAR * username)
{
    /* Accept access if the username contains the public or private community string */
    if ((NULL != strstr((CHAR *)username, SNMP_UNAME)) || (NULL != strstr((CHAR *)username, SNMP_W_COMMUNITY)) ||
        (RESET_VALUE != agent_ptr->nx_snmp_agent_current_version))
    {
        return NX_SUCCESS;
    }

    PRINT_ERR_STR("Invalid user");

    return NX_SNMP_ERROR;
}

/*******************************************************************************************************************//**
 * @brief         This function handles a GET request.
 * @param[in]     agent_ptr                   Pointer to the SNMP agent control block.
 * @param[in]     object_requested            Pointer to the requested OID string (in dotted decimal format).
 * @param[in,out] object_data                 Pointer to the SNMP object data structure used to return the response.
 * @retval        NX_SUCCESS                  Processed successfully.
 * @retval        NX_SNMP_ERROR_NOSUCHNAME    The requested OID is not found.
 * @retval        NX_SNMP_ERROR_NOACCESS      The requested OID has no GET function callback.
 **********************************************************************************************************************/
static UINT snmp_get_handler(NX_SNMP_AGENT * agent_ptr, UCHAR * object_requested, NX_SNMP_OBJECT_DATA * object_data)
{
    UINT err = NX_SNMP_ERROR;
    UINT index = RESET_VALUE;

    NX_PARAMETER_NOT_USED(agent_ptr);

    PRINT_INFO_STR("GET handler request: checking OID");

    /* Find the MIB entry of the requested OID */
    err = mib_entry_find(object_requested, &index);
    if (NX_SUCCESS != err)
    {
        PRINT_ERR_STR("mib_entry_find failed");
        return NX_SNMP_ERROR_NOSUCHNAME;
    }

    /* Print the name of the OID found */
    term_print_data(TERM_OP_MSG_OID_NAME, (uint32_t)(strlen((CHAR *)g_mib_entries[index].object_name) + 1U),
                    g_mib_entries[index].object_name);

    /* Determine if the entry has a GET function callback */
    if (NULL != g_mib_entries[index].object_get_callback)
    {
        err = g_mib_entries[index].object_get_callback(g_mib_entries[index].object_value_ptr, object_data);
        if (NX_SUCCESS == err)
        {
            PRINT_INFO_STR("GET request processed successfully");
        }
    }
    else
    {
        PRINT_ERR_STR("No GET function callback available");
        err = NX_SNMP_ERROR_NOACCESS;
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief         This function handles a SET request.
 * @param[in]     agent_ptr                   Pointer to the SNMP agent control block.
 * @param[in]     object_requested            Pointer to the requested OID string (in dotted decimal format).
 * @param[in,out] object_data                 Pointer to the SNMP object data structure containing the value to be set.
 * @retval        NX_SUCCESS                  Processed successfully.
 * @retval        NX_SNMP_ERROR_NOSUCHNAME    The requested OID is not found.
 * @retval        NX_SNMP_ERROR_NOACCESS      The requested OID has no SET function callback.
 **********************************************************************************************************************/
static UINT snmp_set_handler(NX_SNMP_AGENT * agent_ptr, UCHAR * object_requested, NX_SNMP_OBJECT_DATA * object_data)
{
    UINT err = NX_SNMP_ERROR;
    UINT index = RESET_VALUE;

    NX_PARAMETER_NOT_USED(agent_ptr);

    PRINT_INFO_STR("SET handler request: checking OID");

    /* Find the MIB entry of the requested OID */
    err = mib_entry_find(object_requested, &index);
    if (NX_SUCCESS != err)
    {
        PRINT_ERR_STR("mib_entry_find failed");
        return NX_SNMP_ERROR_NOSUCHNAME;
    }

    /* Print the name of the OID found */
    term_print_data(TERM_OP_MSG_OID_NAME, (uint32_t)(strlen((CHAR *)g_mib_entries[index].object_name) + 1U),
                    g_mib_entries[index].object_name);

    /* Determine if the entry has a SET function callback */
    if (NULL != g_mib_entries[index].object_set_callback)
    {
        err = g_mib_entries[index].object_set_callback(g_mib_entries[index].object_value_ptr, object_data);
        if (NX_SUCCESS == err)
        {
            PRINT_INFO_STR("SET request processed successfully");
        }
    }
    else
    {
        PRINT_ERR_STR("No SET function callback available");
        err = NX_SNMP_ERROR_NOACCESS;
    }

    return err;
}
