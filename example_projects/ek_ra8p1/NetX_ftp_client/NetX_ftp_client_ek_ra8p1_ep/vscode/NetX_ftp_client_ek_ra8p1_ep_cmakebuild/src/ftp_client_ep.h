/***********************************************************************************************************************
 * File Name    : ftp_client_ep.h
 * Description  : Contains macros, data structures and functions used in ftp_client_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef FTP_CLIENT_EP_H_
#define FTP_CLIENT_EP_H_

#include "ftp_client_thread.h"
#include "terminal.h"
#include "user_app.h"

/* Macro for the timeout to wait for the Ethernet link to be enabled */
#define LINK_ENABLE_WAIT_TIME       (30U * TX_TIMER_TICKS_PER_SECOND)

/* Macro for the timeout of the FTP operations, in ThreadX ticks */
#define FTP_WAIT_TIME               (5U * TX_TIMER_TICKS_PER_SECOND)

/* Function declarations */
UINT nx_common_init(void);
UINT ip_link_check(void);
UINT ftp_client_init(void);
void fill_ftp_file_buffer(void);
UINT ftp_client_connect(void);
UINT ftp_file_open(UINT open_type);
UINT ftp_file_write(void);
UINT ftp_file_read(void);
UINT ftp_file_close(void);
UINT ftp_client_disconnect(void);
UINT ftp_client_delete(void);
void deinit_ftp_client(void);

#endif /* FTP_CLIENT_EP_H_ */
