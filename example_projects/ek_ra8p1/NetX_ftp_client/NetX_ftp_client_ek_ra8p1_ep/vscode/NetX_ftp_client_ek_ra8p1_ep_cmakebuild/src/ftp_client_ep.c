/***********************************************************************************************************************
 * File Name    : ftp_client_ep.c
 * Description  : Contains data structures and functions used in ftp_client_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "ftp_client_ep.h"

/* Global variables */
NX_IP g_ip0;

/* Stack memory for g_ip0 */
uint8_t g_ip0_stack_memory[G_IP0_TASK_STACK_SIZE] BSP_PLACE_IN_SECTION(".stack.g_ip0")\
                                                  BSP_ALIGN_VARIABLE(BSP_STACK_ALIGNMENT);

/* ARP cache memory for g_ip0 */
uint8_t g_ip0_arp_cache_memory[G_IP0_ARP_CACHE_SIZE] BSP_ALIGN_VARIABLE(4);

/* FTP Client instance */
NX_FTP_CLIENT g_ftp_client0;

/* Stack memory for g_ftp_client0 */
uint8_t g_ftp_client0_stack_memory[G_FTP_CLIENT0_WINDOW_SIZE] BSP_PLACE_IN_SECTION(".stack.g_ftp_client0")\
                                                              BSP_ALIGN_VARIABLE(BSP_STACK_ALIGNMENT);

/* Packet pool instance (If this is a TrustZone part, the memory must be placed in Non-secure memory) */
NX_PACKET_POOL g_packet_pool0;

/* Packet Pool Memory for g_packet_pool0 */
uint8_t g_packet_pool0_pool_memory[G_PACKET_POOL0_PACKET_NUM * (G_PACKET_POOL0_PACKET_SIZE + sizeof(NX_PACKET))]\
                                  BSP_ALIGN_VARIABLE(4);

/* Buffer for file data */
static UCHAR s_file_buffer[FILE_SIZE];

/* Flags to clean up the FTP Client on error */
static bool s_b_ftp_client_created = false;
static bool s_b_ftp_client_connected = false;
static bool s_b_ftp_file_opened = false;

/*******************************************************************************************************************//**
 * @brief     This function initializes the NetX system, creates the packet pool and the IP instance, and enables
 *            the ARP, TCP, ICMP and IP fragmentation.
 * @param[in] None.
 * @retval    NX_SUCCESS                   Initialized successfully.
 * @retval    Any other error codes        Failed to initialize.
 **********************************************************************************************************************/
UINT nx_common_init(void)
{
    UINT status = NX_SUCCESS;

    /* Initialize the NetX system */
    nx_system_initialize();

    /* Create the packet pool */
    status = nx_packet_pool_create(&g_packet_pool0,
                                   "g_packet_pool0 Packet Pool",
                                   G_PACKET_POOL0_PACKET_SIZE,
                                   &g_packet_pool0_pool_memory[0],
                                   G_PACKET_POOL0_PACKET_NUM * (G_PACKET_POOL0_PACKET_SIZE + sizeof(NX_PACKET)));
    if (NX_SUCCESS != status)
    {
        return status;
    }

    /* Create the IP instance */
    status = nx_ip_create(&g_ip0,
                          "g_ip0 IP Instance",
                          G_IP0_ADDRESS,
                          G_IP0_SUBNET_MASK,
                          &g_packet_pool0,
                          g_netxduo_ether_0,
                          &g_ip0_stack_memory[0],
                          G_IP0_TASK_STACK_SIZE,
                          G_IP0_TASK_PRIORITY);
    if (NX_SUCCESS != status)
    {
        return status;
    }

    /* Set the gateway address if it is configured */
    if (IP_ADDRESS(0, 0, 0, 0) != G_IP0_GATEWAY_ADDRESS)
    {
        status = nx_ip_gateway_address_set(&g_ip0, G_IP0_GATEWAY_ADDRESS);
        if (NX_SUCCESS != status)
        {
            return status;
        }
    }

    /* Enable the ARP */
    status = nx_arp_enable(&g_ip0, &g_ip0_arp_cache_memory[0], G_IP0_ARP_CACHE_SIZE);
    if (NX_SUCCESS != status)
    {
        return status;
    }

    /* Enable the TCP */
    status = nx_tcp_enable(&g_ip0);
    if (NX_SUCCESS != status)
    {
        return status;
    }

    /* Enable the ping using Internet Control Message Protocol */
    status = nx_icmp_enable(&g_ip0);
    if (NX_SUCCESS != status)
    {
        return status;
    }

    /* Enable the IP fragmentation */
    status = nx_ip_fragment_enable(&g_ip0);

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function waits for the Ethernet link to be enabled.
 * @param[in] None.
 * @retval    NX_SUCCESS                   Link is enabled.
 * @retval    Any other error codes        Link is not enabled.
 **********************************************************************************************************************/
UINT ip_link_check(void)
{
    UINT status = NX_SUCCESS;
    ULONG current_state = 0;

    /* Check the connection status */
    status = nx_ip_status_check(&g_ip0, NX_IP_LINK_ENABLED, &current_state, LINK_ENABLE_WAIT_TIME);
    if ((NX_SUCCESS == status) && (NX_IP_LINK_ENABLED != current_state))
    {
        status = NX_NOT_ENABLED;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function creates the FTP Client instance.
 * @param[in] None.
 * @retval    NX_SUCCESS                   Created successfully.
 * @retval    Any other error codes        Failed to create.
 **********************************************************************************************************************/
UINT ftp_client_init(void)
{
    UINT status = NX_SUCCESS;

    /* Create the FTP Client instance */
    status = nx_ftp_client_create(&g_ftp_client0, "g_ftp_client0", &g_ip0, G_FTP_CLIENT0_WINDOW_SIZE, &g_packet_pool0);
    if (NX_SUCCESS == status)
    {
        s_b_ftp_client_created = true;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function fills the file buffer with data to demonstrate transferring files to and from the server.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void fill_ftp_file_buffer(void)
{
    UCHAR counter = 0;

    /* Fill the file buffer to the file size */
    for (UINT size = 0; size < FILE_SIZE; size++)
    {
        s_file_buffer[size] = counter++;
    }
}

/*******************************************************************************************************************//**
 * @brief     This function connects to the NetX Duo FTP Server (IPv4) using the credentials in user_app.h.
 * @param[in] None.
 * @retval    NX_SUCCESS                   Connected successfully.
 * @retval    Any other error codes        Failed to connect.
 **********************************************************************************************************************/
UINT ftp_client_connect(void)
{
    UINT status = NX_SUCCESS;
    NXD_ADDRESS server_ip_address = {0};

    /* Set the NetX Duo FTP Server address, the IP address is in the NXD_ADDRESS.v4 field when using IPv4 */
    server_ip_address.nxd_ip_address.v4 = SERVER_ADDRESS;
    server_ip_address.nxd_ip_version = NX_IP_VERSION_V4;

    /* Seed RNG using hardware cycle counter to ensure different client port each time run */
    NX_SRAND(DWT->CYCCNT);

    /* Connect with the NetX Duo FTP Server */
    status = nxd_ftp_client_connect(&g_ftp_client0, &server_ip_address, USERNAME, PASSWORD, NX_WAIT_FOREVER);
    if (NX_SUCCESS == status)
    {
        s_b_ftp_client_connected = true;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function opens the FTP file on the server.
 * @param[in] open_type                    NX_FTP_OPEN_FOR_WRITE or NX_FTP_OPEN_FOR_READ.
 * @retval    NX_SUCCESS                   Opened successfully.
 * @retval    Any other error codes        Failed to open.
 **********************************************************************************************************************/
UINT ftp_file_open(UINT open_type)
{
    UINT status = NX_SUCCESS;

    status = nx_ftp_client_file_open(&g_ftp_client0, FILE_NAME, open_type, FTP_WAIT_TIME);
    if (NX_SUCCESS == status)
    {
        s_b_ftp_file_opened = true;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function writes the content of the file buffer to the opened FTP file.
 * @param[in] None.
 * @retval    NX_SUCCESS                   Written successfully.
 * @retval    Any other error codes        Failed to write.
 **********************************************************************************************************************/
UINT ftp_file_write(void)
{
    UINT status = NX_SUCCESS;
    NX_PACKET * p_ftp_packet = NULL;

    /* Allocate an FTP packet */
    status = nx_packet_allocate(&g_packet_pool0, &p_ftp_packet, NX_TCP_PACKET, FTP_WAIT_TIME);
    if (NX_SUCCESS != status)
    {
        return status;
    }

    /* Append the file buffer to the packet */
    status = nx_packet_data_append(p_ftp_packet, &s_file_buffer[0], FILE_SIZE, &g_packet_pool0,
                                   FTP_WAIT_TIME);
    if (NX_SUCCESS != status)
    {
        nx_packet_release(p_ftp_packet);
        return status;
    }

    /* Write the packet to the opened file */
    status = nx_ftp_client_file_write(&g_ftp_client0, p_ftp_packet, FTP_WAIT_TIME);
    if (NX_SUCCESS != status)
    {
        nx_packet_release(p_ftp_packet);
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function reads the opened FTP file until the end of the file.
 * @param[in] None.
 * @retval    NX_SUCCESS                   Read until the end of the file successfully.
 * @retval    Any other error codes        Failed to read.
 **********************************************************************************************************************/
UINT ftp_file_read(void)
{
    UINT status = NX_SUCCESS;
    NX_PACKET * p_ftp_packet = NULL;

    /* Read the file until the end of the file */
    do
    {
        status = nx_ftp_client_file_read(&g_ftp_client0, &p_ftp_packet, FTP_WAIT_TIME);
        if (NX_SUCCESS == status)
        {
            nx_packet_release(p_ftp_packet);
        }
    } while (NX_SUCCESS == status);

    /* Reaching the end of the file is the expected end of the loop */
    if (NX_FTP_END_OF_FILE == status)
    {
        status = NX_SUCCESS;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function closes the opened FTP file.
 * @param[in] None.
 * @retval    NX_SUCCESS                   Closed successfully.
 * @retval    Any other error codes        Failed to close.
 **********************************************************************************************************************/
UINT ftp_file_close(void)
{
    UINT status = NX_SUCCESS;

    status = nx_ftp_client_file_close(&g_ftp_client0, FTP_WAIT_TIME);
    if (NX_SUCCESS == status)
    {
        s_b_ftp_file_opened = false;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function disconnects from the FTP Server.
 * @param[in] None.
 * @retval    NX_SUCCESS                   Disconnected successfully.
 * @retval    Any other error codes        Failed to disconnect.
 **********************************************************************************************************************/
UINT ftp_client_disconnect(void)
{
    UINT status = NX_SUCCESS;

    status = nx_ftp_client_disconnect(&g_ftp_client0, FTP_WAIT_TIME);
    if (NX_SUCCESS == status)
    {
        s_b_ftp_client_connected = false;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function deletes the FTP Client instance.
 * @param[in] None.
 * @retval    NX_SUCCESS                   Deleted successfully.
 * @retval    Any other error codes        Failed to delete.
 **********************************************************************************************************************/
UINT ftp_client_delete(void)
{
    UINT status = NX_SUCCESS;

    status = nx_ftp_client_delete(&g_ftp_client0);
    if (NX_SUCCESS == status)
    {
        s_b_ftp_client_created = false;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function closes the open file, disconnects from the FTP Server, and deletes the FTP Client instance.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void deinit_ftp_client(void)
{
    /* Close the file only if it was opened, the FTP Client can be disconnected only when no file is open */
    if (s_b_ftp_file_opened)
    {
        (void)ftp_file_close();
    }

    /* Disconnect only if it was connected */
    if (s_b_ftp_client_connected)
    {
        (void)ftp_client_disconnect();
    }

    /* Delete the FTP Client instance only if it was created */
    if (s_b_ftp_client_created)
    {
        (void)ftp_client_delete();
    }
}
