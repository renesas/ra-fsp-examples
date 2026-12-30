/***********************************************************************************************************************
 * File Name    : psfp_config.h
 * Description  : PSFP example tunables and frame-match tables used by psfp_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef PSFP_CONFIG_H_
#define PSFP_CONFIG_H_

#include <stdint.h>

/* ---- Layer3 table and port roles ---- */
#define PSFP_CONFIG_ENTRY_MAX_NUM                 (10)
#define PSFP_CONFIG_SOURCE_PORT                   (0)
#define PSFP_CONFIG_DESTINATION_PORT              (1)
#define PSFP_CONFIG_CPU_PORT                      (2)
#define PSFP_CONFIG_UDP_PORT                      (50000)

/* ---- Stream match: destination MAC and IPv4 addresses ---- */
#define PSFP_CONFIG_ENABLE_MAC_DESTINATION_BYTES  0x44, 0x44, 0x44, 0x00, 0x00, 0x0A
#define PSFP_CONFIG_DISABLE_MAC_DESTINATION_BYTES 0x44, 0x44, 0x44, 0x00, 0x00, 0x0B
#define PSFP_CONFIG_IPV4_SOURCE_BYTES             0xC0, 0xA8, 0x0A, 0x04    /* 192.168.10.4 */
#define PSFP_CONFIG_IPV4_DESTINATION_BYTES        0xC0, 0xA8, 0x0A, 0x01    /* 192.168.10.1 */

/* ---- PSFP identity ---- */
#define PSFP_CONFIG_FILTER_ID                     (0)

/*
 * The switch compares frame size without the 14-byte Ethernet header.
 * The user-visible MSDU limit counts the whole frame, excluding the FCS.
 */
#define PSFP_CONFIG_MSDU_LIMIT_FRAME_SIZE         (1000U)
#define PSFP_CONFIG_ETH_HEADER_SIZE               (14U)
#define PSFP_CONFIG_MSDU_MAX_FRAME_SIZE           (PSFP_CONFIG_MSDU_LIMIT_FRAME_SIZE - PSFP_CONFIG_ETH_HEADER_SIZE)

/* ---- Meter settings ---- */
#define PSFP_CONFIG_METER_CBS                     (10000)
#define PSFP_CONFIG_METER_EBS                     (10000)
#define PSFP_CONFIG_ESWCLK_MHZ                    (250)
#define PSFP_CONFIG_RATE_1MHZ                     (1000000)
#define PSFP_CONFIG_RATE_BITS_PER_BYTE            (8.0)
#define PSFP_CONFIG_RATE_SCALE                    (65536)

/* ---- Demonstration bandwidths (Mbps) ---- */
#define PSFP_CONFIG_BANDWIDTH_GREEN_MBPS          (20)
#define PSFP_CONFIG_BANDWIDTH_YELLOW_MBPS         (10)

/* ---- Use case 2: MCU-generated test frame ---- */
#define PSFP_CONFIG_UC2_SOURCE_MAC_BYTES          0x74, 0x90, 0x50, 0x6D, 0x82, 0x01    /* UC2 source MAC */
#define PSFP_CONFIG_UC2_PCP                       (0)                                  /* UC2 frame PCP */
#define PSFP_CONFIG_UC2_FRAME_SIZE                (1007)                               /* UC2 frame size in bytes */
#define PSFP_CONFIG_UC2_SEND_INTERVAL_US          (100)                                /* UC2 interval between frames in us */
#define PSFP_CONFIG_UC2_DESCRIPTOR_FMT            (0)                                  /* info1_tx.fmt 0 = Ethernet (L3 path) */

/* ---- Use case 2: unfiltered stream sent before the filtered stream ---- */
#define PSFP_CONFIG_UC2_UNFILTERED_DURATION_S       (10U)                                /* unfiltered phase length in s */

/* ---- Use case 2: single bucket adds one filtered phase after the unfiltered phase ---- */
#define PSFP_CONFIG_UC2_SINGLE_FILTERED_DURATION_S  (10U)                                /* single bucket filtered phase length in s */

/* ---- Use case 2: double bucket adds a PCP 0 filtered phase and a PCP 5 filtered phase ---- */
#define PSFP_CONFIG_UC2_DOUBLE_FILTERED_DURATION_S  (10U)                                /* PCP 0 filtered phase length in s */
#define PSFP_CONFIG_UC2_DOUBLE_PCP_DURATION_S       (10U)                                /* PCP 5 filtered phase length in s */
#define PSFP_CONFIG_UC2_DOUBLE_PCP_PHASE3           (5U)                                 /* PCP of the last double-bucket phase */

/* ---- Use case 2: MSDU filter stream, frame size chosen at run time ---- */
#define PSFP_CONFIG_UC2_MIN_FRAME_SIZE            (60U)                                /* smallest UC2 frame size in bytes */
#define PSFP_CONFIG_UC2_MAX_FRAME_SIZE            (1514U)                              /* largest UC2 frame size in bytes */
#define PSFP_CONFIG_UC2_MSDU_STREAM_DURATION_S    (10U)                                /* length of one MSDU stream run in s */

/* Public data declarations */
extern uint8_t g_psfp_enable_mac_destination[6];
extern uint8_t g_psfp_disable_mac_destination[6];
extern uint8_t g_psfp_ipv4_source[4];
extern uint8_t g_psfp_ipv4_destination[4];

#endif /* PSFP_CONFIG_H_ */
