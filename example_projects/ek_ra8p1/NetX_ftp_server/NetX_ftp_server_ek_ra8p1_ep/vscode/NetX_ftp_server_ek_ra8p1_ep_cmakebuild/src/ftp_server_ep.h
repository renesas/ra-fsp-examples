/***********************************************************************************************************************
 * File Name    : ftp_server_ep.h
 * Description  : Contains macros, data structures and functions used in the ftp_server_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef FTP_SERVER_EP_H_
#define FTP_SERVER_EP_H_

#include "ftp_server_thread.h"
#include "terminal.h"
#include "board_ospi.h"

/* Event flags set by the FTP client login and logout handlers */
#define LOGIN_NOTIFY_FLAG           ((ULONG)(1U << 0))
#define LOGOUT_NOTIFY_FLAG          ((ULONG)(1U << 1))
#define LOGIN_EVENT_FLAG            ((ULONG)(1U << 2))

/* Minimum length of the file name, the length must be greater than this value */
#define MIN_FILE_NAME_LENGTH        (2U)

/* Number of bytes of the file read and displayed, and the size of the buffer holding them including the NULL char */
#define DEFAULT_SIZE                ((ULONG)40U)
#define FILE_DATA_BUF_SIZE          (DEFAULT_SIZE + 1U)

/* Sample data written to and read back from the media to check that the storage is working */
#define SAMPLE_DATA_BYTES           {82, 101, 110, 101, 115, 97, 115, 95, 102, 116, 112, 95, 115, 101, 114, 118,\
                                     101, 114, 69, 112}
#define SAMPLE_DATA_SIZE            (20U)

/* Timeout option to wait for the Ethernet link to be enabled */
#define WAIT_OPTION_NETWORK_RETRY   (30U * TX_TIMER_TICKS_PER_SECOND)

/* Size of the buffer used to print an IPv4 address in dotted decimal format, including the NULL char */
#define IPV4_STR_SIZE               (16U)

/* ***************** Azure FileX API documentation ********************
 * fx_media_format API requires memory region long enough to
 * hold several directory entries, a data structure to stack the current
 * directory entry position before entering into sub directories
 * and finally the logical FAT bit map. The scratch memory should be at
 * least 512-1024 bytes plus memory for the logical FAT bit map, which requires
 * as many bits as there are clusters in the media. For example,
 * a device with 8000 clusters would require 1000 bytes to represent and thus
 * require a total scratch area on the order of 2048 bytes.
 **************************************************************************
 * In current case number of cluster is 8192
 * number of cluster = (number of sectors/ number of sector per cluster)
 * number of sectors is 8192 and number of sector per cluster is 1
 * On following above logic 8192 cluster accounts for
 * 2100 bytes of memory
 * (2048/8000)*8192 = 2097.15 rounded to 2100 */
#define SCRATCH_MEM_SIZE            (2100U)

/* Used to split an IPv4 address into its four bytes */
union IP
{
    ULONG ip_address;
    struct
    {
        UCHAR ip_d;
        UCHAR ip_c;
        UCHAR ip_b;
        UCHAR ip_a;
    } IP_t;
};

/* Structure for the information of the FTP client that logged in or out last */
typedef struct st_ftp_client_info
{
    ULONG ip_address;
    UINT port;
} ftp_client_info_t;

/* External variables - Defined in ftp_server_ep.c */
extern NX_FTP_SERVER g_ftp_server0;
extern ftp_client_info_t g_client_info;

/* Function declarations */
UINT nx_common_init(void);
UINT filex_init(void);
UINT ip_link_check(void);
UINT filex_media_flush(void);
UINT ftp_server_init(void);
UINT ftp_server_start(void);
UINT ftp_file_data_read(CHAR * const p_file_name, CHAR * const p_buf, ULONG buf_size);
UINT ftp_dir_entry_get(bool b_first, CHAR ** pp_name);
UINT ftp_client_event_get(ULONG * const p_events);
void deinit_ftp_server(void);

#endif /* FTP_SERVER_EP_H_ */
