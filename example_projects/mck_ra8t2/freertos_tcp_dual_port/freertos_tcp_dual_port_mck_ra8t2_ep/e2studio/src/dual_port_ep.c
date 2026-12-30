/***********************************************************************************************************************
 * File Name    : dual_port_ep.c
 * Description  : Contains data structures and functions used in dual_port_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <string.h>
#include "dual_port_ep.h"

/* Global variables */
NetworkEndPoint_t g_endpoint_eth0;
NetworkEndPoint_t g_endpoint_eth1;

/* Private variables */
/* MAC addresses */
static const uint8_t s_mac_address_eth0[ipMAC_ADDRESS_LENGTH_BYTES] = {0x74, 0x90, 0x50, 0x6D, 0x82, 0x74};
static const uint8_t s_mac_address_eth1[ipMAC_ADDRESS_LENGTH_BYTES] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x66};

/* ETH0 - IPv4 configuration */
static const uint8_t s_ip_address_eth0[ipIP_ADDRESS_LENGTH_BYTES] = {192, 168, 0, 101};
static const uint8_t s_net_mask_eth0[ipIP_ADDRESS_LENGTH_BYTES] = {255, 255, 255, 0};
static const uint8_t s_gateway_eth0[ipIP_ADDRESS_LENGTH_BYTES] = {192, 168, 0, 1};
static const uint8_t s_dns_server_eth0[ipIP_ADDRESS_LENGTH_BYTES] = {192, 168, 0, 1};

/* ETH1 - IPv4 configuration */
static const uint8_t s_ip_address_eth1[ipIP_ADDRESS_LENGTH_BYTES] = {192, 168, 1, 102};
static const uint8_t s_net_mask_eth1[ipIP_ADDRESS_LENGTH_BYTES] = {255, 255, 255, 0};
static const uint8_t s_gateway_eth1[ipIP_ADDRESS_LENGTH_BYTES] = {192, 168, 1, 1};
static const uint8_t s_dns_server_eth1[ipIP_ADDRESS_LENGTH_BYTES] = {192, 168, 1, 1};

/*******************************************************************************************************************//**
 * @brief     This function configures the two network endpoints and starts the FreeRTOS+TCP stack.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Initialized successfully.
 * @retval    Any other error codes     Failed to initialize.
 **********************************************************************************************************************/
fsp_err_t network_init(void)
{
    BaseType_t status = pdFAIL;

    /* Clear the endpoint structures */
    memset(&g_endpoint_eth0, RESET_VALUE, sizeof(g_endpoint_eth0));
    memset(&g_endpoint_eth1, RESET_VALUE, sizeof(g_endpoint_eth1));

    /* Configure the endpoint of the first Ethernet interface */
    pxFSP_Eth_FillInterfaceDescriptor(0, &g_freertos_plus_tcp0_xInterface);
    FreeRTOS_FillEndPoint(&g_freertos_plus_tcp0_xInterface, &g_endpoint_eth0, s_ip_address_eth0, s_net_mask_eth0,
                          s_gateway_eth0, s_dns_server_eth0, s_mac_address_eth0);

    /* Configure the endpoint of the second Ethernet interface */
    pxFSP_Eth_FillInterfaceDescriptor(1, &g_freertos_plus_tcp1_xInterface);
    FreeRTOS_FillEndPoint(&g_freertos_plus_tcp1_xInterface, &g_endpoint_eth1, s_ip_address_eth1, s_net_mask_eth1,
                          s_gateway_eth1, s_dns_server_eth1, s_mac_address_eth1);

#if (ipconfigUSE_DHCP != 0)
    /* Obtain the network configuration of both interfaces via DHCP */
    g_endpoint_eth0.bits.bWantDHCP = pdTRUE;
    g_endpoint_eth1.bits.bWantDHCP = pdTRUE;
#endif /* ipconfigUSE_DHCP */

    /* Start the IP stack */
    status = FreeRTOS_IPInit_Multi();
    if (pdPASS != status)
    {
        return FSP_ERR_NOT_INITIALIZED;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief     This function checks whether both network endpoints are up.
 * @param[in] None.
 * @retval    true                      Both ETH0 and ETH1 are up.
 * @retval    false                     At least one of them is not up yet.
 **********************************************************************************************************************/
bool network_is_up(void)
{
    return ((pdFALSE != g_endpoint_eth0.bits.bEndPointUp) && (pdFALSE != g_endpoint_eth1.bits.bEndPointUp));
}

/*******************************************************************************************************************//**
 * @brief      This function creates a TCP socket, binds it to the given IP address and port, then starts listening.
 * @param[in]  p_params                 Pointer to the TCP server parameters.
 * @param[out] p_socket                 Pointer to the listening socket.
 * @retval     FSP_SUCCESS              Opened successfully.
 * @retval     Any other error codes    Failed to open.
 **********************************************************************************************************************/
fsp_err_t tcp_server_open(const tcp_server_params_t * p_params, Socket_t * p_socket)
{
    BaseType_t status = RESET_VALUE;
    struct freertos_sockaddr bind_addr = {0};
    TickType_t accept_timeout = pdMS_TO_TICKS(ACCEPT_TIMEOUT_MS);

    /* Create the TCP listen socket */
    *p_socket = FreeRTOS_socket(FREERTOS_AF_INET, FREERTOS_SOCK_STREAM, FREERTOS_IPPROTO_TCP);
    if (FREERTOS_INVALID_SOCKET == *p_socket)
    {
        return FSP_ERR_OUT_OF_MEMORY;
    }

    /* Set the accept timeout to avoid an additional delay in the accept loop */
    status = FreeRTOS_setsockopt(*p_socket, 0, FREERTOS_SO_RCVTIMEO, &accept_timeout, sizeof(accept_timeout));
    if (RESET_VALUE != status)
    {
        FreeRTOS_closesocket(*p_socket);
        return FSP_ERR_ABORTED;
    }

    /* Bind the socket to the local endpoint */
    bind_addr.sin_family            = FREERTOS_AF_INET4;
    bind_addr.sin_address.ulIP_IPv4 = FreeRTOS_inet_addr(p_params->ip);
    bind_addr.sin_port              = FreeRTOS_htons(p_params->port);

    status = FreeRTOS_bind(*p_socket, &bind_addr, sizeof(bind_addr));
    if (RESET_VALUE != status)
    {
        FreeRTOS_closesocket(*p_socket);
        return FSP_ERR_ABORTED;
    }

    /* Start listening for one client at a time */
    status = FreeRTOS_listen(*p_socket, 1);
    if (RESET_VALUE != status)
    {
        FreeRTOS_closesocket(*p_socket);
        return FSP_ERR_ABORTED;
    }

    return FSP_SUCCESS;
}

#if (ipconfigDHCP_REGISTER_HOSTNAME == 1)
/*******************************************************************************************************************//**
 * @brief     This function is a hook of the DHCP client to populate the user defined host name of the kit.
 * @param[in] None.
 * @retval    KIT_NAME                  Pointer to the host name.
 **********************************************************************************************************************/
const char * pcApplicationHostnameHook(void)
{
    return KIT_NAME;
}
#endif /* ipconfigDHCP_REGISTER_HOSTNAME */
