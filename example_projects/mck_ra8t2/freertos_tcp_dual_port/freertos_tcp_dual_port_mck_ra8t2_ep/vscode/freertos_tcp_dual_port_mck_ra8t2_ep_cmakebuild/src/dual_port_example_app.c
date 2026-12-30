/***********************************************************************************************************************
 * File Name    : dual_port_example_app.c
 * Description  : Example application layer for the FreeRTOS+TCP dual port EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - dual_port_example_thread_entry.c calls a single function: dual_port_example_app_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdio.h>
#include <string.h>
#include "dual_port_example_app.h"
#include "console/uart_console.h"

/* Private variables */
static volatile uint8_t s_ping_received = RESET_VALUE;
static uint32_t s_last_ip_eth0 = RESET_VALUE;
static uint32_t s_last_ip_eth1 = RESET_VALUE;
static tcp_server_params_t s_server_params_eth0 = {"192.168.0.52", SERVER_PORT_ETH0};
static tcp_server_params_t s_server_params_eth1 = {"192.168.0.55", SERVER_PORT_ETH1};

/* Private functions */
static void dns_ping_test(void);
static void tcp_servers_start(void);
static void tcp_server_task(void * p_params);
static void handle_error(fsp_err_t err, const char * err_str);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the dual port example thread.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void dual_port_example_app_run(void)
{
    fsp_pack_version_t version = {RESET_VALUE};
    fsp_err_t err = FSP_SUCCESS;

    uint32_t status = uart_console_init();
    if (FSP_SUCCESS != status)
    {
        return;     /* UART failed to open - cannot print anything */
    }

    /* Get FSP version information */
    R_FSP_VersionGet(&version);

    /* Print the EP banner and information on the terminal */
    printf(BANNER_INFO, EP_VERSION, version.version_id_b.major, version.version_id_b.minor, version.version_id_b.patch);
    printf(EP_INFO);

    /* Configure the two network endpoints and start the IP stack */
    err = network_init();
    handle_error(err, "network_init failed");
    printf("\r\nMulti-endpoint network stack initialized successfully");

    /* Wait for both interfaces to come up */
    printf("\r\n\r\n[NET] Waiting for ETH0 and ETH1...");
    while (!network_is_up())
    {
        printf(".");
        vTaskDelay(pdMS_TO_TICKS(NETWORK_POLL_INTERVAL_MS));
    }

    /* Resolve the host name and ping it to verify the connectivity */
    printf("\r\n\r\n========================================");
    printf("\r\n       DNS Lookup and Ping Test         ");
    printf("\r\n========================================");
    dns_ping_test();

    /* Start the TCP echo servers */
    tcp_servers_start();

    while (true)
    {
        vTaskDelay(1);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function resolves the host name by DNS, then pings it and prints the statistics.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void dns_ping_test(void)
{
    uint32_t ip_address = RESET_VALUE;
    BaseType_t status = pdFAIL;
    uint8_t sent = RESET_VALUE;
    uint8_t lost = RESET_VALUE;
    float loss_percent = 0.0f;

    /* Resolve the host name */
    printf("\r\n\r\n[DNS] Resolving "PING_HOST_NAME"...");
    ip_address = FreeRTOS_gethostbyname(PING_HOST_NAME);
    if (RESET_VALUE == ip_address)
    {
        printf("FAILED");
        printf("\r\n[DNS] Could not resolve "PING_HOST_NAME);
        return;
    }

    printf("OK");
    printf("\r\n[DNS] "PING_HOST_NAME" -> %u.%u.%u.%u", IP_BYTES(ip_address));

    /* Print the ping information */
    s_ping_received = RESET_VALUE;
    printf("\r\n\r\n[PING] Target  : "PING_HOST_NAME" (%u.%u.%u.%u)", IP_BYTES(ip_address));
    printf("\r\n[PING] Count   : %u packets", PING_COUNT);
    printf("\r\n[PING] Timeout : %u ms", PING_TIMEOUT_MS);
    printf("\r\n\r\n[PING] Sending : ");

    /* Send the ping requests, the replies are counted in the ping reply hook */
    for (uint8_t count = RESET_VALUE; count < PING_COUNT; count++)
    {
        status = FreeRTOS_SendPingRequest(ip_address, PING_DATA_SIZE, pdMS_TO_TICKS(PING_TIMEOUT_MS));
        if (pdFAIL != status)
        {
            sent++;
        }

        vTaskDelay(pdMS_TO_TICKS(PING_INTERVAL_MS));
    }

    /* Calculate the packet loss */
    lost = (uint8_t)(sent - s_ping_received);
    if (RESET_VALUE < sent)
    {
        loss_percent = ((float)lost / sent) * 100.0f;
    }

    printf("\r\n\r\n[PING] ---- Statistics ----");
    printf("\r\n[PING] Sent     : %u", (unsigned int)sent);
    printf("\r\n[PING] Received : %u", (unsigned int)s_ping_received);
    printf("\r\n[PING] Lost     : %u (%.0f%% loss)", (unsigned int)lost, loss_percent);
}

/*******************************************************************************************************************//**
 * @brief     This function prints the TCP client usage, then creates the TCP echo server task of each interface.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
static void tcp_servers_start(void)
{
    BaseType_t status = pdFAIL;

    printf("\r\n\r\n========================================");
    printf("\r\n         TCP SERVER STARTING...         ");
    printf("\r\n========================================");
    printf("\r\n  Run TCP client on PC:");
    printf("\r\n    > python tcp_client.py %u.%u.%u.%u:%u",
           IP_BYTES(g_endpoint_eth0.ipv4_settings.ulIPAddress), SERVER_PORT_ETH0);
    printf("\r\n    > python tcp_client.py %u.%u.%u.%u:%u",
           IP_BYTES(g_endpoint_eth1.ipv4_settings.ulIPAddress), SERVER_PORT_ETH1);
    printf("\r\n========================================");

    /* Create the TCP echo server task of ETH0 */
    status = xTaskCreate(tcp_server_task, "TCP_ETH0", TCP_TASK_STACK_SIZE, (void *)&s_server_params_eth0,
                         TCP_ETH0_TASK_PRIORITY, NULL);
    if (pdPASS != status)
    {
        handle_error(FSP_ERR_OUT_OF_MEMORY, "xTaskCreate failed");
    }

    vTaskDelay(pdMS_TO_TICKS(TCP_SERVER_START_DELAY_MS));

    /* Create the TCP echo server task of ETH1 */
    status = xTaskCreate(tcp_server_task, "TCP_ETH1", TCP_TASK_STACK_SIZE, (void *)&s_server_params_eth1,
                         TCP_ETH1_TASK_PRIORITY, NULL);
    if (pdPASS != status)
    {
        handle_error(FSP_ERR_OUT_OF_MEMORY, "xTaskCreate failed");
    }
}

/*******************************************************************************************************************//**
 * @brief     This function is a TCP echo server task, which echoes the received data back to the client.
 * @param[in] p_params                  Pointer to the TCP server parameters (tcp_server_params_t).
 * @retval    None.
 **********************************************************************************************************************/
static void tcp_server_task(void * p_params)
{
    const tcp_server_params_t * p_server = (const tcp_server_params_t *)p_params;
    Socket_t listen_socket = FREERTOS_INVALID_SOCKET;
    Socket_t client_socket = FREERTOS_INVALID_SOCKET;
    struct freertos_sockaddr client_addr = {0};
    socklen_t client_addr_len = sizeof(client_addr);
    BaseType_t bytes_received = 0;
    BaseType_t bytes_sent = 0;
    char recv_buf[RECV_BUF_SIZE] = {NULL_CHAR};
    fsp_err_t err = FSP_SUCCESS;

    /* Create the listen socket, bind it to the local endpoint and start listening */
    err = tcp_server_open(p_server, &listen_socket);
    if (FSP_SUCCESS != err)
    {
        printf("\r\n[ERR] tcp_server_open failed");
        printf("\r\nReturned Error Code: 0x%x", (unsigned int)err);
        vTaskDelete(NULL);
        return;
    }

    printf("\r\n[TCP Server] Listening on %s:%u", p_server->ip, (unsigned int)p_server->port);

    /* Accept loop, one client at a time */
    while (true)
    {
        printf("\r\n[TCP Server] [%s:%u] Waiting for client...", p_server->ip, (unsigned int)p_server->port);

        client_socket = FreeRTOS_accept(listen_socket, &client_addr, &client_addr_len);
        if ((FREERTOS_INVALID_SOCKET == client_socket) || (NULL == client_socket))
        {
            /* Accept timed out, retry accepting a client */
            continue;
        }
        printf("\r\n[TCP Server] [%s:%u] Client connected", p_server->ip, (unsigned int)p_server->port);

        /* Receive loop, echo until the client disconnects */
        while (true)
        {
            memset(recv_buf, RESET_VALUE, sizeof(recv_buf));

            bytes_received = FreeRTOS_recv(client_socket, recv_buf, sizeof(recv_buf) - 1U, 0);
            if (0 < bytes_received)
            {
                recv_buf[bytes_received] = NULL_CHAR;
                printf("\r\n[TCP Server] [%s:%u] Rx %ld byte(s): \"%s\"", p_server->ip,
                       (unsigned int)p_server->port, (long)bytes_received, recv_buf);

                /* Echo the received data back */
                bytes_sent = FreeRTOS_send(client_socket, recv_buf, (size_t)bytes_received, 0);
                if (0 > bytes_sent)
                {
                    printf("\r\n[ERR] FreeRTOS_send failed");
                    break;
                }
            }
            else if (0 == bytes_received)
            {
                printf("\r\n[TCP Server] [%s:%u] Client disconnected", p_server->ip, (unsigned int)p_server->port);
                break;
            }
            else
            {
                break;
            }
        }

        /* Close the client socket, ready for the next connection */
        FreeRTOS_closesocket(client_socket);
        client_socket = FREERTOS_INVALID_SOCKET;
        printf("\r\n[TCP Server] [%s:%u] Ready for next connection", p_server->ip, (unsigned int)p_server->port);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function is a ping reply hook of the FreeRTOS+TCP stack, which is called on an ICMP reply.
 * @param[in] status                    Status of the ping reply.
 * @param[in] identifier                Identifier of the ping request.
 * @retval    None.
 **********************************************************************************************************************/
void vApplicationPingReplyHook(ePingReplyStatus_t status, uint16_t identifier)
{
    FSP_PARAMETER_NOT_USED(identifier);

    if (eSuccess == status)
    {
        s_ping_received++;
        printf("!");
    }
    else
    {
        printf(".");
    }
}

/*******************************************************************************************************************//**
 * @brief     This function is a network event hook of the FreeRTOS+TCP stack. It prints the network information when
 *            an interface comes up.
 * @param[in] network_event             Network event.
 * @param[in] p_endpoint                Pointer to the endpoint that the event belongs to.
 * @retval    None.
 **********************************************************************************************************************/
void vApplicationIPNetworkEventHook_Multi(eIPCallbackEvent_t network_event, struct xNetworkEndPoint * p_endpoint)
{
    const char * p_if_name = "UNKNOWN";

    /* Only handle the network up events with a valid endpoint */
    if ((eNetworkUp != network_event) || (NULL == p_endpoint))
    {
        return;
    }

    /* Identify the interface and deduplicate the log output */
    if (p_endpoint == &g_endpoint_eth0)
    {
        p_if_name = "ETH0";
        if (p_endpoint->ipv4_settings.ulIPAddress == s_last_ip_eth0)
        {
            return;
        }

        s_last_ip_eth0 = p_endpoint->ipv4_settings.ulIPAddress;
        FreeRTOS_inet_ntoa(p_endpoint->ipv4_settings.ulIPAddress, s_server_params_eth0.ip);
    }
    else if (p_endpoint == &g_endpoint_eth1)
    {
        p_if_name = "ETH1";
        if (p_endpoint->ipv4_settings.ulIPAddress == s_last_ip_eth1)
        {
            return;
        }

        s_last_ip_eth1 = p_endpoint->ipv4_settings.ulIPAddress;
        FreeRTOS_inet_ntoa(p_endpoint->ipv4_settings.ulIPAddress, s_server_params_eth1.ip);
    }
    else
    {
        /* Do nothing */
    }

    printf("\r\n\r\n[Network UP] %s", p_if_name);
    printf("\r\nIP      : %u.%u.%u.%u", IP_BYTES(p_endpoint->ipv4_settings.ulIPAddress));
    printf("\r\nNetmask : %u.%u.%u.%u", IP_BYTES(p_endpoint->ipv4_settings.ulNetMask));
    printf("\r\nGateway : %u.%u.%u.%u", IP_BYTES(p_endpoint->ipv4_settings.ulGatewayAddress));
    printf("\r\nDNS     : %u.%u.%u.%u\r\n", IP_BYTES(p_endpoint->ipv4_settings.ulDNSServerAddresses[0]));
}

/*******************************************************************************************************************//**
 * @brief     This function handles an error by printing error message and code and entering a trap state.
 * @param[in] err                       Error code.
 * @param[in] err_str                   Error message.
 * @retval    None.
 **********************************************************************************************************************/
static void handle_error(fsp_err_t err, const char * err_str)
{
    if (FSP_SUCCESS != err)
    {
        printf("\r\n[ERR] %s", err_str);
        printf("\r\nReturned Error Code: 0x%x", (unsigned int)err);
        uart_console_flush();
        __BKPT(0);
    }
}
