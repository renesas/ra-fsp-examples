/***********************************************************************************************************************
 * File Name    : NetX_sntp_client_example_app.c
 * Description  : Example application layer for the NetX SNTP client EP.
 *                - All printing via printf (routed to UART via user stdio library) in the terminal thread.
 *                - sntp_client_thread_entry.c calls a single function: sntp_client_thread_entry_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "rtc_ep.h"
#include "NetX_sntp_client_example_app.h"

/* Private functions */
static bool rtc_init_and_display_time(void);
static bool dhcp_ip_address_wait(ULONG * const p_dns_server_address);
static bool sntp_client_start(sntp_client_mode_t mode, UCHAR * p_server_url);
static bool network_time_process(void);
static bool rtc_time_update(char * p_time_data);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the SNTP client thread.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void sntp_client_thread_entry_run(void)
{
    UINT status = NX_SUCCESS;
    int8_t retry_count = SERVER_URL_MAX_VAL;
    ULONG dns_server_address = RESET_VALUE;

    /* NTP server pool list */
    UCHAR * p_server_url[SERVER_URL_MAX_VAL] = {(UCHAR *)"0.pool.ntp.org",
                                                (UCHAR *)"1.pool.ntp.org",
                                                (UCHAR *)"2.pool.ntp.org",
                                                (UCHAR *)"3.pool.ntp.org"};

    /* Initialize the Terminal thread */
    term_thread_init_check();

    /* Print the EP banner and information */
    term_print_data(TERM_OP_MSG_BANNER, RESET_VALUE, NULL);

    /* Initialize the RTC and display the RTC time */
    if (!rtc_init_and_display_time())
    {
        return;
    }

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
    PRINT_INFO_STR("Checking Ethernet link...");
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

    /* Wait for an IP address from the DHCP server and print the DNS server and client IP addresses */
    if (!dhcp_ip_address_wait(&dns_server_address))
    {
        return;
    }

    /* Initialize the DNS client */
    status = dns_client_init(dns_server_address);
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("dns_client_init failed");
        ERROR_TRAP(status);
        return;
    }

    /* Create the SNTP client */
    status = sntp_client_create();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("sntp_client_create failed");
        ERROR_TRAP(status);
        return;
    }
    PRINT_INFO_STR("SNTP client created successfully");

    /* Initialize the SNTP related services for the first server from the NTP pool list */
    if (!sntp_client_start(INIT_MODE, p_server_url[RESET_VALUE]))
    {
        return;
    }

    /* Wait for a server update event */
    status = sntp_update_event_wait(INIT_MODE_EVENT_WAIT_TIME);
    if (TX_SUCCESS == status)
    {
        PRINT_INFO_STR("SNTP time update event received");

        /* Receive and process the network time */
        if (!network_time_process())
        {
            return;
        }
    }
    else
    {
        PRINT_INFO_STR("No network time received in init mode --> retry mode on");

        /* Retry with all the available servers from the server list */
        while (--retry_count)
        {
            /* Initialize the SNTP related services in the retry mode */
            if (!sntp_client_start(RETRY_MODE, p_server_url[retry_count]))
            {
                return;
            }

            /* Wait for a server update event */
            status = sntp_update_event_wait(RETRY_MODE_EVENT_WAIT_TIME);
            if (TX_SUCCESS == status)
            {
                PRINT_INFO_STR("SNTP time update event received in retry mode");

                /* Receive and process the network time */
                if (!network_time_process())
                {
                    return;
                }
                break;
            }
        }

        /* Check if all the available NTP servers have been tried in the retry mode */
        if (RESET_VALUE >= retry_count)
        {
            PRINT_INFO_STR("No time update received in retry mode");
        }
    }

    /* Stop the SNTP client service */
    status = sntp_client_stop();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("sntp_client_stop failed");
        ERROR_TRAP(status);
        return;
    }

    /* Delete the SNTP client service */
    status = sntp_client_delete();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("sntp_client_delete failed");
        ERROR_TRAP(status);
        return;
    }
    PRINT_INFO_STR("Stopped and deleted SNTP client services");
    PRINT_INFO_STR("SNTP client EP completed");

    while (true)
    {
        tx_thread_sleep(1);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function initializes the RTC, sets the project build time to it, and displays the RTC time.
 * @param[in] None.
 * @retval    true                      Operated successfully.
 * @retval    false                     Failed to operate.
 **********************************************************************************************************************/
static bool rtc_init_and_display_time(void)
{
    fsp_err_t err = FSP_SUCCESS;
    UINT status = NX_SUCCESS;
    rtc_time_t present_time = {0};

    /* Open the RTC module */
    err = rtc_init();
    if (FSP_SUCCESS != err)
    {
        status = (UINT)err;
        PRINT_ERR_STR("rtc_init failed");
        ERROR_TRAP(status);
        return false;
    }
    PRINT_INFO_STR("RTC initialization completed successfully");

    /* Set the project build time to the RTC */
    err = rtc_build_time_set();
    if (FSP_SUCCESS != err)
    {
        status = (UINT)err;
        PRINT_ERR_STR("rtc_build_time_set failed");
        ERROR_TRAP(status);
        return false;
    }

    /* Get the current RTC time */
    err = rtc_calendar_time_get(&present_time);
    if (FSP_SUCCESS != err)
    {
        status = (UINT)err;
        PRINT_ERR_STR("rtc_calendar_time_get failed");
        ERROR_TRAP(status);
        return false;
    }

    /* Adjust the month and year to a user-readable format */
    rtc_month_year_readability_update(&present_time);

    /* Print the current RTC date and time in a user-readable format */
    PRINT_INFO_STR("Acquired current RTC date and time successfully, current RTC info is:");
    term_print_data(TERM_OP_MSG_DATE_TIME, sizeof(present_time), &present_time);

    return true;
}

/*******************************************************************************************************************//**
 * @brief      This function waits until an IP address is acquired via DHCP, and prints the DNS server addresses and
 *             the client IP address.
 * @param[out] p_dns_server_address     Pointer to the DNS server address (the last one provided by the DHCP server).
 * @retval     true                     Operated successfully.
 * @retval     false                    Failed to operate.
 **********************************************************************************************************************/
static bool dhcp_ip_address_wait(ULONG * const p_dns_server_address)
{
    UINT status = NX_SUCCESS;
    ULONG client_ip_address = RESET_VALUE;
    ULONG dns_servers[MAX_DNS_SERVERS] = {RESET_VALUE};
    UINT dns_count = RESET_VALUE;

    /* Wait until an IP address is acquired via DHCP */
    status = ip_address_resolved_wait();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("ip_address_resolved_wait failed");
        ERROR_TRAP(status);
        return false;
    }
    PRINT_INFO_STR("Acquired the IP address via DHCP successfully");

    /* Query the DHCP client for the DNS server addresses */
    status = dhcp_dns_server_list_get(dns_servers, MAX_DNS_SERVERS, &dns_count);
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("dhcp_dns_server_list_get failed");
        ERROR_TRAP(status);
        return false;
    }

    for (UINT index = RESET_VALUE; index < dns_count; index++)
    {
        /* Print the DNS server address */
        term_print_data(TERM_OP_MSG_DNS_SERVER_IP, sizeof(dns_servers[index]), &dns_servers[index]);

        /* Retrieve the DNS server address */
        *p_dns_server_address = dns_servers[index];
    }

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
 * @brief     This function resolves the SNTP server IP address and starts the SNTP client. In the retry mode, it stops
 *            the SNTP client first.
 * @param[in] mode                      SNTP client mode (init or retry).
 * @param[in] p_server_url              Pointer to the SNTP server URL.
 * @retval    true                      Operated successfully.
 * @retval    false                     Failed to operate.
 **********************************************************************************************************************/
static bool sntp_client_start(sntp_client_mode_t mode, UCHAR * p_server_url)
{
    UINT status = NX_SUCCESS;
    ULONG server_address = RESET_VALUE;
    uint32_t url_size = (uint32_t)(strlen((const char *)p_server_url) + 1U);

    if (RETRY_MODE == mode)
    {
        /* Stop the SNTP client before retrying */
        status = sntp_client_stop();
        if (NX_SUCCESS != status)
        {
            PRINT_ERR_STR("sntp_client_stop failed");
            ERROR_TRAP(status);
            return false;
        }
        PRINT_INFO_STR("Stopped SNTP client services");
        PRINT_INFO_STR("Re-checking for SNTP server IP address");
    }

    /* Print the message for getting the server IP address from the server URL */
    term_print_data(TERM_OP_MSG_SERVER_URL_GET, url_size, p_server_url);

    /* Get the IP address of the SNTP server */
    status = dns_host_by_name_get(p_server_url, &server_address);
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("dns_host_by_name_get failed");
        ERROR_TRAP(status);
        return false;
    }

    /* Print the message for the acquired server IP address and the IP address */
    term_print_data(TERM_OP_MSG_SERVER_URL_ACQUIRED, url_size, p_server_url);
    term_print_data(TERM_OP_MSG_SERVER_IP, sizeof(server_address), &server_address);

    /* Initialize the SNTP client for the configured mode */
    status = sntp_client_mode_init(server_address);
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("sntp_client_mode_init failed");
        ERROR_TRAP(status);
        return false;
    }

    /* Set the base local time for the SNTP client */
    status = sntp_client_base_time_set();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("sntp_client_base_time_set failed");
        ERROR_TRAP(status);
        return false;
    }

    /* Start the SNTP client service for the configured mode */
    status = sntp_client_run();
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("sntp_client_run failed");
        ERROR_TRAP(status);
        return false;
    }
    PRINT_INFO_STR("SNTP client initialized and running");

    return true;
}

/*******************************************************************************************************************//**
 * @brief     This function gets the current network time from the SNTP client and updates the RTC time with it.
 * @param[in] None.
 * @retval    true                      Operated successfully.
 * @retval    false                     Failed to operate.
 **********************************************************************************************************************/
static bool network_time_process(void)
{
    UINT status = NX_SUCCESS;
    UINT server_status = NX_FALSE;
    CHAR time_data[TIME_BUFFER_SIZE] = {NULL_CHAR};

    /* Check if the SNTP client is receiving updates from the server */
    status = sntp_server_status_check(&server_status);
    if (NX_SUCCESS != status)
    {
        PRINT_ERR_STR("sntp_server_status_check failed");
        ERROR_TRAP(status);
        return false;
    }

    /* Verify that the client is successfully communicating with the SNTP server */
    if (NX_TRUE == server_status)
    {
        /* Get the current network date and time */
        status = sntp_network_time_get(time_data, sizeof(time_data));
        if (NX_SUCCESS != status)
        {
            PRINT_ERR_STR("sntp_network_time_get failed");
            ERROR_TRAP(status);
            return false;
        }

        /* Update the RTC time with the network time */
        if (!rtc_time_update(time_data))
        {
            return false;
        }
    }

    return true;
}

/*******************************************************************************************************************//**
 * @brief         This function compares the network time with the current RTC time and updates the RTC time if they
 *                are different.
 * @param[in,out] p_time_data           Pointer to the network date and time string (the string is modified).
 * @retval        true                  Operated successfully.
 * @retval        false                 Failed to operate.
 **********************************************************************************************************************/
static bool rtc_time_update(char * p_time_data)
{
    fsp_err_t err = FSP_SUCCESS;
    UINT status = NX_SUCCESS;
    rtc_time_t network_time = {0};
    rtc_time_t current_rtc_time = {0};
    rtc_time_t updated_rtc_time = {0};

    /* Convert the network date and time to the user-readable time format */
    network_time_convert(p_time_data, &network_time);

    /* Print the current network date and time in a user-readable format */
    PRINT_INFO_STR("Acquired network date and time successfully. Current network info:");
    term_print_data(TERM_OP_MSG_DATE_TIME, sizeof(network_time), &network_time);

    /* Get the current RTC time */
    err = rtc_calendar_time_get(&current_rtc_time);
    if (FSP_SUCCESS != err)
    {
        status = (UINT)err;
        PRINT_ERR_STR("rtc_calendar_time_get failed");
        ERROR_TRAP(status);
        return false;
    }

    /* Adjust the month and year to a user-readable format */
    rtc_month_year_readability_update(&current_rtc_time);

    /* Compare the network time and the current RTC time */
    if (RESET_VALUE == memcmp(&current_rtc_time, &network_time, sizeof(rtc_time_t)))
    {
        PRINT_INFO_STR("No mismatch observed between network time and current RTC time. RTC update is not required");
    }
    else
    {
        PRINT_INFO_STR("Mismatch observed between network time and current RTC time. Updating RTC time...");

        /* Adjust the month and year to the RTC time format */
        rtc_month_year_time_format_update(&network_time);

        /* Set the network time to the RTC */
        err = rtc_calendar_time_set(&network_time);
        if (FSP_SUCCESS != err)
        {
            status = (UINT)err;
            PRINT_ERR_STR("rtc_calendar_time_set failed");
            ERROR_TRAP(status);
            return false;
        }

        /* Get the updated RTC time */
        err = rtc_calendar_time_get(&updated_rtc_time);
        if (FSP_SUCCESS != err)
        {
            status = (UINT)err;
            PRINT_ERR_STR("rtc_calendar_time_get failed");
            ERROR_TRAP(status);
            return false;
        }

        /* Adjust the month and year to a user-readable format */
        rtc_month_year_readability_update(&updated_rtc_time);

        /* Print the updated RTC date and time in a user-readable format */
        PRINT_INFO_STR("RTC updated with current network time. Updated RTC info:");
        term_print_data(TERM_OP_MSG_DATE_TIME, sizeof(updated_rtc_time), &updated_rtc_time);
    }

    return true;
}
