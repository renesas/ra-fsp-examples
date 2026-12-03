/***********************************************************************************************************************
 * File Name    : ftp_server_ep.c
 * Description  : Contains data structures and functions used in ftp_server_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "ftp_server_ep.h"

/* Global variables */
/* IP instance */
NX_IP g_ip0;

/* FileX Media Instance */
FX_MEDIA g_fx_media0;

uint8_t g_fx_media0_media_memory[G_FX_MEDIA0_MEDIA_MEMORY_SIZE] BSP_ALIGN_VARIABLE(8);

/* Stack memory for g_ip0 */
uint8_t g_ip0_stack_memory[G_IP0_TASK_STACK_SIZE] BSP_PLACE_IN_SECTION(".stack.g_ip0")\
                                                  BSP_ALIGN_VARIABLE(BSP_STACK_ALIGNMENT);

/* ARP cache memory for g_ip0 */
uint8_t g_ip0_arp_cache_memory[G_IP0_ARP_CACHE_SIZE] BSP_ALIGN_VARIABLE(4);

/* FTP Server instance */
NX_FTP_SERVER g_ftp_server0;

/* Stack memory for g_ftp_server0 */
uint8_t g_ftp_server0_stack_memory[G_FTP_SERVER0_STACK_SIZE] BSP_PLACE_IN_SECTION(".stack.g_ftp_server0")\
                                                             BSP_ALIGN_VARIABLE(BSP_STACK_ALIGNMENT);

/* Packet pool instance (If this is a TrustZone part, the memory must be placed in Non-secure memory) */
NX_PACKET_POOL g_packet_pool0;

/* Packet Pool Memory for g_packet_pool0 */
uint8_t g_packet_pool0_pool_memory[G_PACKET_POOL0_PACKET_NUM * (G_PACKET_POOL0_PACKET_SIZE + sizeof(NX_PACKET))]\
                                  BSP_ALIGN_VARIABLE(4);

/* Scratch memory used to check the media */
static UCHAR s_scratch_memory_region[SCRATCH_MEM_SIZE] BSP_ALIGN_VARIABLE(8) = {0};

/* Information of the FTP client that logged in or out last */
ftp_client_info_t g_client_info = {0};

/* Name of the directory entry found last */
static CHAR s_dir_entry_name[FX_MAX_LONG_NAME_LEN];

/* Flags to clean up the FTP Server and the media on error */
static bool s_b_ftp_server_created = false;
static bool s_b_ftp_server_started = false;
static bool s_b_media_opened = false;

/* Private functions */
static UINT fx_media0_setup(void);
static UINT ftp_server_login_handler(struct NX_FTP_SERVER_STRUCT * p_ftp_server, NXD_ADDRESS * p_client_ip_address,
                                     UINT client_port, CHAR * p_name, CHAR * p_password, CHAR * p_extra_info);
static UINT ftp_server_logout_handler(struct NX_FTP_SERVER_STRUCT * p_ftp_server, NXD_ADDRESS * p_client_ip_address,
                                      UINT client_port, CHAR * p_name, CHAR * p_password, CHAR * p_extra_info);

/*******************************************************************************************************************//**
 * @brief     This function initializes FileX services, sets up the media and checks that the storage is working.
 * @param[in] None.
 * @retval    FX_SUCCESS                   Initialized successfully.
 * @retval    Any other error codes        Failed to initialize.
 **********************************************************************************************************************/
UINT filex_init(void)
{
    UINT status = FX_SUCCESS;
    ULONG actual_bytes = 0;
    FX_FILE file = {0};
    uint8_t file_write_data[SAMPLE_DATA_SIZE] = SAMPLE_DATA_BYTES;
    uint8_t file_read_data[SAMPLE_DATA_SIZE] = {0};

    /* Initialize FileX */
    fx_system_initialize();

    /* Open the media driver */
    status = (UINT)RM_FILEX_BLOCK_MEDIA_Open(&g_rm_filex_block_media_0_ctrl, &g_rm_filex_block_media_0_cfg);
    if (FSP_SUCCESS != status)
    {
        return status;
    }

    /* Set up the media */
    status = fx_media0_setup();
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Check that the storage is working before it is used by the FTP Server, by doing one file operation */
    /* Create the file */
    status = fx_file_create(&g_fx_media0, "Epftp.txt");
    if ((FX_SUCCESS != status) && (FX_ALREADY_CREATED != status))
    {
        return status;
    }

    /* Open the file in write mode */
    status = fx_file_open(&g_fx_media0, &file, "Epftp.txt", FX_OPEN_FOR_WRITE);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Write the sample data */
    status = fx_file_write(&file, file_write_data, SAMPLE_DATA_SIZE);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Close the file */
    status = fx_file_close(&file);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Read back the file to verify the write */
    status = fx_file_open(&g_fx_media0, &file, "Epftp.txt", FX_OPEN_FOR_READ);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Read the data */
    status = fx_file_read(&file, file_read_data, SAMPLE_DATA_SIZE, &actual_bytes);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Close the file */
    status = fx_file_close(&file);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Compare the read data with the written data */
    if (0 != memcmp(file_write_data, file_read_data, SAMPLE_DATA_SIZE))
    {
        return FX_IO_ERROR;
    }

    return status;
}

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
    status = nx_ip_status_check(&g_ip0, NX_IP_LINK_ENABLED, &current_state, WAIT_OPTION_NETWORK_RETRY);
    if ((NX_SUCCESS == status) && (NX_IP_LINK_ENABLED != current_state))
    {
        status = NX_NOT_ENABLED;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function creates the FTP Server instance. g_ip0, g_packet_pool0 and g_fx_media0 must be set up
 *            before calling this function.
 * @param[in] None.
 * @retval    NX_SUCCESS                   Created successfully.
 * @retval    Any other error codes        Failed to create.
 **********************************************************************************************************************/
UINT ftp_server_init(void)
{
    UINT status = NX_SUCCESS;

    /* Create the FTP Server instance */
    status = nxd_ftp_server_create(&g_ftp_server0,
                                   "g_ftp_server0",
                                   &g_ip0,
                                   &g_fx_media0,
                                   g_ftp_server0_stack_memory,
                                   G_FTP_SERVER0_STACK_SIZE,
                                   &g_packet_pool0,
                                   ftp_server_login_handler,
                                   ftp_server_logout_handler);
    if (NX_SUCCESS == status)
    {
        s_b_ftp_server_created = true;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function starts the FTP Server.
 * @param[in] None.
 * @retval    NX_SUCCESS                   Started successfully.
 * @retval    Any other error codes        Failed to start.
 **********************************************************************************************************************/
UINT ftp_server_start(void)
{
    UINT status = NX_SUCCESS;

    status = nx_ftp_server_start(&g_ftp_server0);
    if (NX_SUCCESS == status)
    {
        s_b_ftp_server_started = true;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief      This function reads the first bytes of a file from the storage device.
 * @param[in]  p_file_name                  Name of the file.
 * @param[out] p_buf                        Buffer to store the null-terminated data of the file.
 * @param[in]  buf_size                     Size of the buffer in bytes, including the NULL char.
 * @retval     FX_SUCCESS                   Read successfully.
 * @retval     FX_NOT_FOUND                 The file does not exist.
 * @retval     Any other error codes        Failed to read.
 **********************************************************************************************************************/
UINT ftp_file_data_read(CHAR * const p_file_name, CHAR * const p_buf, ULONG buf_size)
{
    UINT status = FX_SUCCESS;
    UINT close_status = FX_SUCCESS;
    ULONG actual_bytes = 0;
    FX_FILE file = {0};

    /* Open the file in read mode */
    status = fx_file_open(&g_fx_media0, &file, p_file_name, FX_OPEN_FOR_READ);
    if (FX_SUCCESS != status)
    {
        return status;
    }

    /* Read the file, one byte is kept for the NULL char. An empty file has no data to read */
    status = fx_file_read(&file, p_buf, (buf_size - 1U), &actual_bytes);
    if ((FX_SUCCESS == status) || (FX_END_OF_FILE == status))
    {
        p_buf[actual_bytes] = '\0';
        status = FX_SUCCESS;
    }

    /* Close the file */
    close_status = fx_file_close(&file);
    if (FX_SUCCESS == status)
    {
        status = close_status;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief      This function gets the name of an entry of the root directory of the storage device.
 * @param[in]  b_first                      True to get the first entry, false to get the next entry.
 * @param[out] pp_name                      Pointer to store the address of the null-terminated name of the entry.
 * @retval     FX_SUCCESS                   Got the entry successfully.
 * @retval     FX_NO_MORE_ENTRIES           There are no more entries.
 * @retval     Any other error codes        Failed to get the entry.
 **********************************************************************************************************************/
UINT ftp_dir_entry_get(bool b_first, CHAR ** pp_name)
{
    UINT status = FX_SUCCESS;

    if (b_first)
    {
        status = fx_directory_first_entry_find(&g_fx_media0, s_dir_entry_name);
    }
    else
    {
        status = fx_directory_next_entry_find(&g_fx_media0, s_dir_entry_name);
    }

    if (FX_SUCCESS == status)
    {
        *pp_name = s_dir_entry_name;
    }

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function writes all the cached sectors and directory entries of the media to the flash, so that
 *            the files are kept after a restart.
 * @param[in] None.
 * @retval    FX_SUCCESS                   Flushed successfully.
 * @retval    Any other error codes        Failed to flush.
 **********************************************************************************************************************/
UINT filex_media_flush(void)
{
    return fx_media_flush(&g_fx_media0);
}

/*******************************************************************************************************************//**
 * @brief      This function gets the FTP client login and logout events.
 * @param[out] p_events                     Pointer to store the events: LOGIN_NOTIFY_FLAG, LOGOUT_NOTIFY_FLAG and
 *                                          LOGIN_EVENT_FLAG.
 * @retval     TX_SUCCESS                   Got the events successfully.
 * @retval     Any other error codes        Failed to get the events.
 **********************************************************************************************************************/
UINT ftp_client_event_get(ULONG * const p_events)
{
    UINT status = TX_SUCCESS;
    ULONG notify_flags = 0;
    ULONG login_flag = 0;

    /* Get and clear the notification flags */
    status = tx_event_flags_get(&client_event, (LOGIN_NOTIFY_FLAG | LOGOUT_NOTIFY_FLAG), TX_OR_CLEAR, &notify_flags,
                                TX_NO_WAIT);
    if ((TX_SUCCESS != status) && (TX_NO_EVENTS != status))
    {
        return status;
    }

    /* Check whether an FTP client is logged in */
    status = tx_event_flags_get(&client_event, LOGIN_EVENT_FLAG, TX_OR, &login_flag, TX_NO_WAIT);
    if ((TX_SUCCESS != status) && (TX_NO_EVENTS != status))
    {
        return status;
    }

    *p_events = (notify_flags | login_flag);

    return TX_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief     This function stops and deletes the FTP Server instance and closes the media.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void deinit_ftp_server(void)
{
    /* Stop the FTP Server only if it was started */
    if (s_b_ftp_server_started)
    {
        (void)nx_ftp_server_stop(&g_ftp_server0);
        s_b_ftp_server_started = false;
    }

    /* Delete the FTP Server instance only if it was created */
    if (s_b_ftp_server_created)
    {
        (void)nx_ftp_server_delete(&g_ftp_server0);
        s_b_ftp_server_created = false;
    }

    /* Close the media only if it was opened */
    if (s_b_media_opened)
    {
        (void)fx_media_close(&g_fx_media0);
        s_b_media_opened = false;
    }
}

/*******************************************************************************************************************//**
 * @brief     This function is the callback of the FileX block media.
 * @param[in] p_args                        Callback arguments.
 * @retval    None.
 **********************************************************************************************************************/
void g_rm_filex_block_media_0_callback(rm_filex_block_media_callback_args_t * p_args)
{
    /* This EP version uses on-board OSPI for storage.
     * This callback function will be used when a removable USB flash drive is used to check for its removal.
     * In the current EP, the FileX write and read operation is checked during the initialization of the FileX media
     * to check that the OSPI media storage is working. */
    FSP_PARAMETER_NOT_USED(p_args);
}

/*******************************************************************************************************************//**
 * @brief     This function opens the media, checks it and formats it if the check fails.
 * @param[in] None.
 * @retval    FX_SUCCESS                   Set up successfully.
 * @retval    Any other error codes        Failed to set up.
 **********************************************************************************************************************/
static UINT fx_media0_setup(void)
{
    UINT status = FX_SUCCESS;
    ULONG err_detection = 0;

    /* FSP does initialize the OSPI controller on the MCU side but does not initialize the OSPI flash device when it
     * is configured as FileX Block Media. Hence, the function is called here to initialize the flash device before
     * any FileX operation begins. */
    status = (UINT)ospi_b_init();
    if (FSP_SUCCESS != status)
    {
        return status;
    }

    /* Open the media */
    fx_media_open(&g_fx_media0,
                  "&g_fx_media0",
                  RM_FILEX_BLOCK_MEDIA_BlockDriver,
                  (void *)&g_rm_filex_block_media_0_instance,
                  g_fx_media0_media_memory,
                  G_FX_MEDIA0_MEDIA_MEMORY_SIZE);

    /* Check for FileX media device compatibility.
     * For example, if "FAT" is not created or any other file system errors are present, this API returns an error
     * and the media device will be formatted before further usage.
     * As per Azure documentation and function definition, the media must be opened before performing the media
     * check. */
    status = fx_media_check(&g_fx_media0, s_scratch_memory_region, SCRATCH_MEM_SIZE,
                            (FX_FAT_CHAIN_ERROR | FX_DIRECTORY_ERROR | FX_LOST_CLUSTER_ERROR | FX_FILE_SIZE_ERROR),
                            &err_detection);
    if (FX_SUCCESS != status)
    {
        /* As per Azure FileX documentation, "fx_media_format" service must be called prior to opening the media.
         * Hence, close the media and open it back after the format is successful */
        fx_media_close(&g_fx_media0);

        /* Format the media */
        status = fx_media_format(&g_fx_media0,                                /* Pointer to FileX media control block */
                                 RM_FILEX_BLOCK_MEDIA_BlockDriver,            /* Driver entry */
                                 (void *)&g_rm_filex_block_media_0_instance,  /* Pointer to Block Media Driver */
                                 g_fx_media0_media_memory,                    /* Media buffer pointer */
                                 G_FX_MEDIA0_MEDIA_MEMORY_SIZE,               /* Media buffer size */
                                 (char *)G_FX_MEDIA0_VOLUME_NAME,             /* Volume name */
                                 G_FX_MEDIA0_NUMBER_OF_FATS,                  /* Number of FATs */
                                 G_FX_MEDIA0_DIRECTORY_ENTRIES,               /* Directory entries */
                                 G_FX_MEDIA0_HIDDEN_SECTORS,                  /* Hidden sectors */
                                 G_FX_MEDIA0_TOTAL_SECTORS,                   /* Total sectors */
                                 G_FX_MEDIA0_BYTES_PER_SECTOR,                /* Sector size */
                                 G_FX_MEDIA0_SECTORS_PER_CLUSTER,             /* Sectors per cluster */
                                 1,                                           /* Heads (disk media) */
                                 1);                                          /* Sectors per track (disk media) */
        if (FX_SUCCESS != status)
        {
            return status;
        }

        /* Open the media */
        status = fx_media_open(&g_fx_media0,
                               "&g_fx_media0",
                               RM_FILEX_BLOCK_MEDIA_BlockDriver,
                               (void *)&g_rm_filex_block_media_0_instance,
                               g_fx_media0_media_memory,
                               G_FX_MEDIA0_MEDIA_MEMORY_SIZE);
    }

    /* The media is opened when the check passed or after the media is formatted and opened */
    s_b_media_opened = (FX_SUCCESS == status);

    return status;
}

/*******************************************************************************************************************//**
 * @brief     This function handles the FTP client login event.
 * @param[in] p_ftp_server                  Pointer to the FTP server instance.
 * @param[in] p_client_ip_address           Pointer to the structure containing the client's IP address.
 * @param[in] client_port                   Port number used by the client.
 * @param[in] p_name                        Pointer to the username (not used).
 * @param[in] p_password                    Pointer to the password (not used).
 * @param[in] p_extra_info                  Pointer to additional information (not used).
 * @retval    NX_SUCCESS                    Handled successfully.
 **********************************************************************************************************************/
static UINT ftp_server_login_handler(struct NX_FTP_SERVER_STRUCT * p_ftp_server, NXD_ADDRESS * p_client_ip_address,
                                     UINT client_port, CHAR * p_name, CHAR * p_password, CHAR * p_extra_info)
{
    FSP_PARAMETER_NOT_USED(p_ftp_server);
    FSP_PARAMETER_NOT_USED(p_name);
    FSP_PARAMETER_NOT_USED(p_password);
    FSP_PARAMETER_NOT_USED(p_extra_info);

    g_client_info.ip_address = p_client_ip_address->nxd_ip_address.v4;
    g_client_info.port = client_port;

    tx_event_flags_set(&client_event, (LOGIN_NOTIFY_FLAG | LOGIN_EVENT_FLAG), TX_OR);

    return NX_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief     This function handles the FTP client logout event.
 * @param[in] p_ftp_server                  Pointer to the FTP server instance.
 * @param[in] p_client_ip_address           Pointer to the structure containing the client's IP address.
 * @param[in] client_port                   Port number used by the client.
 * @param[in] p_name                        Pointer to the username (not used).
 * @param[in] p_password                    Pointer to the password (not used).
 * @param[in] p_extra_info                  Pointer to additional information (not used).
 * @retval    NX_SUCCESS                    Handled successfully.
 **********************************************************************************************************************/
static UINT ftp_server_logout_handler(struct NX_FTP_SERVER_STRUCT * p_ftp_server, NXD_ADDRESS * p_client_ip_address,
                                      UINT client_port, CHAR * p_name, CHAR * p_password, CHAR * p_extra_info)
{
    FSP_PARAMETER_NOT_USED(p_ftp_server);
    FSP_PARAMETER_NOT_USED(p_name);
    FSP_PARAMETER_NOT_USED(p_password);
    FSP_PARAMETER_NOT_USED(p_extra_info);

    g_client_info.ip_address = p_client_ip_address->nxd_ip_address.v4;
    g_client_info.port = client_port;

    /* Clear the event set during client log-in */
    tx_event_flags_set(&client_event, ~LOGIN_EVENT_FLAG, TX_AND);
    tx_event_flags_set(&client_event, LOGOUT_NOTIFY_FLAG, TX_OR);

    return NX_SUCCESS;
}
