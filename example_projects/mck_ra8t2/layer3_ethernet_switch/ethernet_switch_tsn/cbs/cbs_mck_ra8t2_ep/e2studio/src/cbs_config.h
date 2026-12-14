/***********************************************************************************************************************
 * File Name    : cbs_config.h
 * Description  : User-editable Credit-Based Shaper traffic-class and runtime profile configuration.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef CBS_CONFIG_H_
#define CBS_CONFIG_H_

#include <stdint.h>

/* Applies configured CBS bandwidth when shaping is enabled. */
#define CBS_SHAPING_ENABLE                        (1)

/* Switch topology. */
#define CBS_EXTERNAL_SOURCE_PORT                  (0U)
#define CBS_DESTINATION_PORT                      (1U)
#define CBS_CPU_PORT                              (2U)

#if ((0 != CBS_SHAPING_ENABLE) && (1 != CBS_SHAPING_ENABLE))
 #error "CBS_SHAPING_ENABLE must be 0 or 1"
#endif

/* Traffic classes. */
#define CBS_CLASS_COUNT                           (2U)
#define CBS_IPV0                                  (0U)
#define CBS_IPV1                                  (1U)
#define CBS_IPV_QUEUE_DEPTH                       (5U)
#define CBS_IPV0_BANDWIDTH_PERCENT                (10U)
#define CBS_IPV1_BANDWIDTH_PERCENT                (30U)
#define CBS_SHAPING_DISABLED_BANDWIDTH_PERCENT    (100U)
#define CBS_IPV0_DESTINATION_MAC                  {0x44U, 0x44U, 0x44U, 0x00U, 0x00U, 0x0AU}
#define CBS_IPV1_DESTINATION_MAC                  {0x44U, 0x44U, 0x44U, 0x00U, 0x00U, 0x0BU}

/* CPU-generated traffic settings for use case 2. */
#define CBS_TX_DESCRIPTOR_COUNT                   (1U)
#define CBS_TX_FRAME_SIZE                         (1514U)
#define CBS_TX_SOURCE_MAC                         {0x70U, 0xB3U, 0xD5U, 0x34U, 0x00U, 0x01U}
#define CBS_TX_ETHERTYPE                          (0x88B5U)
#define CBS_TX_RETRY_DELAY_US                     (1U)

/* Link polling and idle delays. */
#define CBS_LINK_POLL_DELAY_MS                    (1U)
#define CBS_IDLE_DELAY_MS                         (1U)

#if ((64U > CBS_TX_FRAME_SIZE) || (1514U < CBS_TX_FRAME_SIZE))
 #error "CBS_TX_FRAME_SIZE must be between 64 and 1514 bytes"
#endif

typedef struct st_cbs_class_cfg
{
    uint8_t ipv_queue;
    uint8_t shaped_bandwidth_percent;
    uint8_t destination_mac[6];
} cbs_class_cfg_t;

/* The application selects one immutable profile through UART after reset, before CBS setup. */
typedef enum e_cbs_use_case
{
    CBS_USE_CASE_EXTERNAL_TRAFFIC = 1U,
    CBS_USE_CASE_CPU_GENERATED    = 2U,
} cbs_use_case_t;

typedef struct st_cbs_profile
{
    cbs_use_case_t use_case;
    uint8_t        source_port;
} cbs_profile_t;

/* Public data declarations */
extern const cbs_class_cfg_t g_cbs_classes[CBS_CLASS_COUNT];

/* Public functions declarations */
cbs_profile_t const * cbs_config_get_profile(cbs_use_case_t use_case);

#endif /* CBS_CONFIG_H_ */
