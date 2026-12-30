/***********************************************************************************************************************
 * File Name    : board_mac.c
 * Description  : Derive a per-board unique MAC address from the RA8T2's factory UID.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2023 - 2026 Renesas Electronics Corporation and/or its affiliates
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/
#include "board_mac.h"
#include "bsp_api.h"

void board_mac_derive(uint8_t p_mac_out[6], uint8_t port_index)
{
    bsp_unique_id_t const * p_uid = R_BSP_UniqueIdGet();

    /* Byte 0: locally-administered (bit1=1) + unicast (bit0=0) -- 0x02 is the
     * standard marker for "this MAC was made up locally, not IEEE-assigned".
     * Bytes 1-5: last 5 bytes of the 16-byte factory UID -- effectively
     * guaranteed unique per chip, so every board gets a different MAC without
     * anyone having to type one in. port_index is XORed into byte[1] so
     * g_ether0 (port_index=0) and g_ether1 (port_index=1) on the SAME board
     * don't end up with the identical MAC too. */
    p_mac_out[0] = 0x02;
    p_mac_out[1] = (uint8_t) (p_uid->unique_id_bytes[11] ^ port_index);
    p_mac_out[2] = p_uid->unique_id_bytes[12];
    p_mac_out[3] = p_uid->unique_id_bytes[13];
    p_mac_out[4] = p_uid->unique_id_bytes[14];
    p_mac_out[5] = p_uid->unique_id_bytes[15];
}
