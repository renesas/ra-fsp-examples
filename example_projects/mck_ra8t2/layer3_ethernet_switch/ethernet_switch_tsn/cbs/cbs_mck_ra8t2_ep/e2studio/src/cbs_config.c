/***********************************************************************************************************************
 * File Name    : cbs_config.c
 * Description  : Credit-Based Shaper traffic-class configuration data.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "cbs_config.h"
#include <stddef.h>

const cbs_class_cfg_t g_cbs_classes[CBS_CLASS_COUNT] =
{
    {
        .ipv_queue                   = CBS_IPV0,
        .shaped_bandwidth_percent    = CBS_IPV0_BANDWIDTH_PERCENT,
        .destination_mac             = CBS_IPV0_DESTINATION_MAC,
    },
    {
        .ipv_queue                   = CBS_IPV1,
        .shaped_bandwidth_percent    = CBS_IPV1_BANDWIDTH_PERCENT,
        .destination_mac             = CBS_IPV1_DESTINATION_MAC,
    },
};

static const cbs_profile_t s_external_traffic_profile =
{
    .use_case    = CBS_USE_CASE_EXTERNAL_TRAFFIC,
    .source_port = CBS_EXTERNAL_SOURCE_PORT,
};

static const cbs_profile_t s_cpu_generated_profile =
{
    .use_case    = CBS_USE_CASE_CPU_GENERATED,
    .source_port = CBS_CPU_PORT,
};

/***********************************************************************************************************************
 *  Function Name: cbs_config_get_profile
 *  Description  : Returns the CBS traffic-source profile selected at runtime.
 *  Arguments    : use_case      Use case selected by the application layer.
 *  Return Value : Pointer to the matching immutable profile, or NULL if use_case is invalid.
 **********************************************************************************************************************/
cbs_profile_t const * cbs_config_get_profile(cbs_use_case_t use_case)
{
    switch (use_case)
    {
        case CBS_USE_CASE_EXTERNAL_TRAFFIC:
            return &s_external_traffic_profile;

        case CBS_USE_CASE_CPU_GENERATED:
            return &s_cpu_generated_profile;

        default:
            return NULL;
    }
}
/***********************************************************************************************************************
* End of function cbs_config_get_profile.
***********************************************************************************************************************/
