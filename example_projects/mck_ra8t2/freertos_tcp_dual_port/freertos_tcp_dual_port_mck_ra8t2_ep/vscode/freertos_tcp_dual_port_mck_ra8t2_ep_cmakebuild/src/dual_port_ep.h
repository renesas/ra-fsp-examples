/***********************************************************************************************************************
 * File Name    : dual_port_ep.h
 * Description  : Contains macros, data structures, and functions used in dual_port_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef DUAL_PORT_EP_H_
#define DUAL_PORT_EP_H_

#include <stdbool.h>
#include <stdint.h>
#include "hal_data.h"
#include "FreeRTOS.h"
#include "task.h"
#include "FreeRTOS_IP.h"
#include "FreeRTOS_Sockets.h"
#include "FreeRTOS_Routing.h"

/* Macro for the null character */
#define NULL_CHAR                       ('\0')

/* Macro for the reset value */
#define RESET_VALUE                     (0U)

/* Macros for the TCP echo servers */
#define SERVER_PORT_ETH0                (5000U)
#define SERVER_PORT_ETH1                (5001U)
#define IP_ADDR_STR_SIZE                (16U)
#define RECV_BUF_SIZE                   (256U)
#define ACCEPT_TIMEOUT_MS               (5000U)
#define TCP_TASK_STACK_SIZE             (1024U)
#define TCP_ETH0_TASK_PRIORITY          (tskIDLE_PRIORITY + 1U)
#define TCP_ETH1_TASK_PRIORITY          (tskIDLE_PRIORITY + 2U)
#define TCP_SERVER_START_DELAY_MS       (1000U)

/* Macros for the DNS lookup and ping test */
#define PING_HOST_NAME                  "google.com"
#define PING_COUNT                      (20U)
#define PING_DATA_SIZE                  (32U)
#define PING_TIMEOUT_MS                 (1000U)
#define PING_INTERVAL_MS                (100U)

/* Macro for the interval to poll the network interface status */
#define NETWORK_POLL_INTERVAL_MS        (100U)

/* Macro to split an IPv4 address into 4 bytes, from the lowest byte, to print it as "%u.%u.%u.%u" */
#define IP_BYTES(x)                     (unsigned int)((x) & 0xFFU), (unsigned int)(((x) >> 8) & 0xFFU),\
                                        (unsigned int)(((x) >> 16) & 0xFFU), (unsigned int)(((x) >> 24) & 0xFFU)

/* Macros for the kit name, which is used as the DHCP host name */
#if defined (BOARD_RA6M3_EK) || defined (BOARD_RA6M3G_EK)
#define KIT_NAME                        "EK-RA6M3"
#elif defined (BOARD_RA6M4_EK)
#define KIT_NAME                        "EK-RA6M4"
#elif defined (BOARD_RA6M5_EK)
#define KIT_NAME                        "EK-RA6M5"
#elif defined (BOARD_RA8M1_EK)
#define KIT_NAME                        "EK-RA8M1"
#elif defined (BOARD_RA8D1_EK)
#define KIT_NAME                        "EK-RA8D1"
#elif defined (BOARD_RA8T1_MCK)
#define KIT_NAME                        "MCK-RA8T1"
#elif defined (BOARD_RA8P1_EK)
#define KIT_NAME                        "EK-RA8P1"
#elif defined (BOARD_RA8T2_MCK)
#define KIT_NAME                        "MCK-RA8T2"
#elif defined (BOARD_RA8M2_EK)
#define KIT_NAME                        "EK-RA8M2"
#elif defined (BOARD_RA8T2_EK)
#define KIT_NAME                        "EK-RA8T2"
#endif /* Specific board */

/* Structure for the parameters of a TCP echo server task */
typedef struct st_tcp_server_params
{
    char ip[IP_ADDR_STR_SIZE];
    uint16_t port;
} tcp_server_params_t;

/* External variables */
extern NetworkInterface_t g_freertos_plus_tcp0_xInterface;
extern NetworkInterface_t g_freertos_plus_tcp1_xInterface;

/* External variables - Defined in dual_port_ep.c */
extern NetworkEndPoint_t g_endpoint_eth0;
extern NetworkEndPoint_t g_endpoint_eth1;

/* Function declarations */
fsp_err_t network_init(void);
bool network_is_up(void);
fsp_err_t tcp_server_open(const tcp_server_params_t * p_params, Socket_t * p_socket);

#endif /* DUAL_PORT_EP_H_ */
