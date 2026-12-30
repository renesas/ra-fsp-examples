/***********************************************************************************************************************
 * File Name    : psfp_config.c
 * Description  : PSFP example MAC and IPv4 match tables used by psfp_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "psfp_config.h"

uint8_t g_psfp_enable_mac_destination[6]  = {PSFP_CONFIG_ENABLE_MAC_DESTINATION_BYTES};
uint8_t g_psfp_disable_mac_destination[6] = {PSFP_CONFIG_DISABLE_MAC_DESTINATION_BYTES};
uint8_t g_psfp_ipv4_source[4]             = {PSFP_CONFIG_IPV4_SOURCE_BYTES};
uint8_t g_psfp_ipv4_destination[4]        = {PSFP_CONFIG_IPV4_DESTINATION_BYTES};
