/***********************************************************************************************************************
 * File Name    : forwarding_example.c
 * Description  : Contains data structures and functions for the Forwarding example application.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#include "hal_data.h"
#include "forwarding.h"
#include "forwarding_example.h"
#include "console/uart_console.h"
#include "stdio.h"
#include "string.h"

#define FORWARDING_EXAMPLE_SEND_PERIOD_MS       (100)
#define FORWARDING_EXAMPLE_WATCH_PERIOD_MS      (5000)

/* The sender prints the statistics line after this number of cycles (about 3 seconds) */
#define FORWARDING_EXAMPLE_STATISTICS_CYCLES    (8U)

/* The Watch mode prints each kind of frame once: frames with the same port, length, and first header bytes */
#define FORWARDING_EXAMPLE_WATCH_KIND_NUM       (16U)
#define FORWARDING_EXAMPLE_WATCH_HEADER_LENGTH  (38U)  /* Ethernet header, VLAN tag, IPv4 header */

/* Number of frames that each port transmits in one cycle: frame A and D leave Port 0, frame B and D leave Port 1. */
#define FORWARDING_EXAMPLE_PORT_FRAMES_PER_CYCLE    (2U)

/* Fields of the received frames */
#define FORWARDING_EXAMPLE_ETHERNET_HEADER_LENGTH   (14U)
#define FORWARDING_EXAMPLE_VLAN_TAG_LENGTH          (4U)
#define FORWARDING_EXAMPLE_FRAME_TYPE_VLAN          (0x8100U)
#define FORWARDING_EXAMPLE_FRAME_TYPE_IPV4          (0x0800U)
#define FORWARDING_EXAMPLE_IPV4_HEADER_SIZE         (20U)
#define FORWARDING_EXAMPLE_IPV4_TTL_OFFSET          (8U)
#define FORWARDING_EXAMPLE_IPV4_SOURCE_OFFSET       (12U)
#define FORWARDING_EXAMPLE_IPV4_DESTINATION_OFFSET  (16U)

/* Key actions of the console */
typedef enum e_forwarding_example_key_action
{
    FORWARDING_EXAMPLE_KEY_NONE,
    FORWARDING_EXAMPLE_KEY_PAUSE,
    FORWARDING_EXAMPLE_KEY_MAC,
    FORWARDING_EXAMPLE_KEY_VLAN,
    FORWARDING_EXAMPLE_KEY_LAYER3,
    FORWARDING_EXAMPLE_KEY_ROUTING,
    FORWARDING_EXAMPLE_KEY_WATCH,
    FORWARDING_EXAMPLE_KEY_LOG
} forwarding_example_key_action_t;

/* Frames received in the Watch mode */
typedef struct st_forwarding_example_watch_counter
{
    uint32_t frames;                   /* Frames received by the port                                        */
    uint32_t routed;                   /* Frames with the TTL decremented by the L3 Switch (TTL = 64 - 1)    */
} forwarding_example_watch_counter_t;

/* Kind of frame already printed in the Watch mode */
typedef struct st_forwarding_example_watch_kind
{
    bool     used;                                              /* The entry holds a kind of frame        */
    bool     seen;                                              /* Received during the current period     */
    uint8_t  port;                                              /* Receiving port                         */
    uint32_t length;                                            /* Frame length in bytes                  */
    uint8_t  header[FORWARDING_EXAMPLE_WATCH_HEADER_LENGTH];    /* First bytes of the frame               */
} forwarding_example_watch_kind_t;

static rmac_phy_instance_ctrl_t * const gp_rmac_phy_ctrl[FORWARDING_EXAMPLE_ETHERNET_PORT_NUM] =
{
    &g_rmac_phy0_ctrl,
    &g_rmac_phy1_ctrl,
};

static const char * const gp_table_name[FORWARDING_EXAMPLE_TABLE_NUM] =
{
    "MAC table",
    "VLAN table",
    "Layer 3 table",
    "Layer 3 routing table",
};

static const char * const gp_frame_name[FORWARDING_EXAMPLE_FRAME_NUM] =
{
    "A", "B", "C", "D"
};

/* Key field of every frame in the selected table */
static const char * const gp_frame_key[FORWARDING_EXAMPLE_TABLE_NUM][FORWARDING_EXAMPLE_FRAME_NUM] =
{
    {"DA 44:44:44:00:00:0A", "DA 44:44:44:00:00:0B", "DA 44:44:44:00:00:0C", "DA FF:FF:FF:FF:FF:FF"},
    {"VLAN ID 10",           "VLAN ID 20",           "VLAN ID 30",           "VLAN ID 40"},
    {"IP 192.168.10.1",      "IP 192.168.10.2",      "IP 192.168.10.3",      "IP 255.255.255.255"},
    {"IP 192.168.10.1",      "IP 192.168.20.1",      "IP 192.168.30.1",      "IP 255.255.255.255"},
};

/* Forwarding result of every frame */
static const char * const gp_frame_result[FORWARDING_EXAMPLE_TABLE_NUM][FORWARDING_EXAMPLE_FRAME_NUM] =
{
    {"Port 0", "Port 1", "rejected", "Port 0 and Port 1"},
    {"Port 0", "Port 1", "rejected", "Port 0 and Port 1"},
    {"Port 0", "Port 1", "rejected", "Port 0 and Port 1"},
    {"Port 0 (routed)", "Port 1 (routed, VLAN ID 20)", "rejected", "Port 0 and Port 1 (not routed)"},
};

/* Key value of the three forwarding rules of every table (the other values go to Port 0 and Port 1) */
static const char * const gp_rule_key[FORWARDING_EXAMPLE_TABLE_NUM][3] =
{
    {"44:44:44:00:00:0A", "44:44:44:00:00:0B", "44:44:44:00:00:0C"},
    {"10",                "20",                "30"},
    {"192.168.10.1",      "192.168.10.2",      "192.168.10.3"},
    {"192.168.10.1",      "192.168.20.1",      "192.168.30.1"},
};

static const char * const gp_rule_field[FORWARDING_EXAMPLE_TABLE_NUM] =
{
    "Destination MAC address",
    "VLAN ID",
    "Destination IPv4 address (UDP)",
    "Destination IPv4 address (UDP) with the L2/L3 update",
};

static uint32_t g_cycle_count = 0;

static forwarding_example_watch_counter_t gp_watch_counter[FORWARDING_EXAMPLE_ETHERNET_PORT_NUM];
static forwarding_example_watch_kind_t    gp_watch_kind[FORWARDING_EXAMPLE_WATCH_KIND_NUM];

static bool g_frame_log = false;       /* true: print one line for every frame (key 'p') */

/*******************************************************************************************************************//**
 * @brief      Reads one key of the console without blocking and converts it into an action. m / v / l / r select the
 *             MAC / VLAN / Layer 3 / Layer 3 routing table, and w selects the Watch mode. ENTER pauses or resumes the
 *             transmission, and p shows or hides the log of every frame. The console library
 *             does not store the CR / LF of ENTER, it only sets the "line received" flag, so ENTER is detected with uart_console_has_line().
 * @param[in]  None.
 * @retval     The action of the key, or FORWARDING_EXAMPLE_KEY_NONE if no key is available.
 **********************************************************************************************************************/
static forwarding_example_key_action_t forwarding_example_key_get(void)
{
    if (uart_console_has_char())
    {
        int key = getchar();

        switch (key)
        {
            case 'm':
            case 'M':
            {
                return FORWARDING_EXAMPLE_KEY_MAC;
            }

            case 'v':
            case 'V':
            {
                return FORWARDING_EXAMPLE_KEY_VLAN;
            }

            case 'l':
            case 'L':
            {
                return FORWARDING_EXAMPLE_KEY_LAYER3;
            }

            case 'r':
            case 'R':
            {
                return FORWARDING_EXAMPLE_KEY_ROUTING;
            }

            case 'w':
            case 'W':
            {
                return FORWARDING_EXAMPLE_KEY_WATCH;
            }

            case 'p':
            case 'P':
            {
                return FORWARDING_EXAMPLE_KEY_LOG;
            }

            default:
            {
                return FORWARDING_EXAMPLE_KEY_NONE;
            }
        }
    }

    if (uart_console_has_line())
    {
        /* ENTER: clear the "line received" flag. */
        uart_console_read(NULL, 0U);

        return FORWARDING_EXAMPLE_KEY_PAUSE;
    }

    return FORWARDING_EXAMPLE_KEY_NONE;
}

/*******************************************************************************************************************//**
 * @brief      Converts the key action of a table (m / v / l / r) into the forwarding table.
 * @param[in]  action     Key action.
 * @param[out] p_table    Receives the forwarding table if the key selects one.
 * @retval     true if the key selects a forwarding table, false otherwise.
 **********************************************************************************************************************/
static bool forwarding_example_table_get(forwarding_example_key_action_t action, forwarding_example_table_t * p_table)
{
    switch (action)
    {
        case FORWARDING_EXAMPLE_KEY_MAC:
        {
            *p_table = FORWARDING_EXAMPLE_TABLE_MAC;
            return true;
        }

        case FORWARDING_EXAMPLE_KEY_VLAN:
        {
            *p_table = FORWARDING_EXAMPLE_TABLE_VLAN;
            return true;
        }

        case FORWARDING_EXAMPLE_KEY_LAYER3:
        {
            *p_table = FORWARDING_EXAMPLE_TABLE_LAYER3;
            return true;
        }

        case FORWARDING_EXAMPLE_KEY_ROUTING:
        {
            *p_table = FORWARDING_EXAMPLE_TABLE_ROUTING;
            return true;
        }

        default:
        {
            return false;
        }
    }
}

/*******************************************************************************************************************//**
 * @brief      Discards the keys that are still waiting in the console, for example the ENTER that follows the
 *             selection of the table.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
static void forwarding_example_key_flush(void)
{
    while (FORWARDING_EXAMPLE_KEY_NONE != forwarding_example_key_get())
    {
        ;
    }
}

/*******************************************************************************************************************//**
 * @brief      Asks the user to select the forwarding table (or the Watch mode) and waits for the answer. The question
 *             is printed once; press ENTER to print it again (for example after opening the terminal late).
 * @param[out] p_table    Receives the selected forwarding table (not changed if the Watch mode is selected).
 * @retval     true if the Watch mode is selected, false if a forwarding table is selected.
 **********************************************************************************************************************/
static bool forwarding_example_mode_select(forwarding_example_table_t * p_table)
{
    bool show_menu = true;

    while (1)
    {
        if (show_menu)
        {
            show_menu = false;
            printf("Select the forwarding table, or the Watch mode on the board that receives the frames:\n");
            printf("  [m] MAC table    : forward by destination MAC address\n");
            printf("  [v] VLAN table   : forward by VLAN ID\n");
            printf("  [l] Layer 3 table: forward by destination IPv4 address (UDP)\n");
            printf("  [r] Layer 3 routing: forward by destination IPv4 address and "
                   "update TTL, MAC addresses, VLAN ID\n");
            printf("  [w] Watch        : receive the frames of both ports and print their headers\n");
            printf("Type m, v, l, r or w (ENTER shows this menu again): \n");
        }

        forwarding_example_key_action_t action = forwarding_example_key_get();

        if (forwarding_example_table_get(action, p_table))
        {
            return false;
        }

        if (FORWARDING_EXAMPLE_KEY_WATCH == action)
        {
            return true;
        }

        /* ENTER: print the question again */
        if (FORWARDING_EXAMPLE_KEY_PAUSE == action)
        {
            show_menu = true;
        }

        R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);
    }
}

/*******************************************************************************************************************//**
 * @brief      Shows or hides the log line of every frame.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
static void forwarding_example_frame_log_toggle(void)
{
    g_frame_log = !g_frame_log;

    printf("[LOG] Log of every frame: %s (press p to change)\n", g_frame_log ? "ON" : "OFF");
}

/*******************************************************************************************************************//**
 * @brief      Reads the link state of both Ethernet ports.
 * @param[out] p_link_up    Receives the link state of Port 0 and Port 1 (true = link up).
 * @retval     None.
 **********************************************************************************************************************/
static void forwarding_example_link_get(bool * p_link_up)
{
    for (uint8_t port = 0; port < FORWARDING_EXAMPLE_ETHERNET_PORT_NUM; port++)
    {
        p_link_up[port] = (FSP_SUCCESS == R_RMAC_PHY_LinkStatusGet(gp_rmac_phy_ctrl[port]));
    }
}

/*******************************************************************************************************************//**
 * @brief      Waits until the Ethernet link of both ports is up, and prints the state of both ports.
 *             If only one port gets a link, the wait ends FORWARDING_EXAMPLE_LINK_WAIT_MS after that link is up,
 *             so that the example also runs with a single cable.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
static void forwarding_example_wait_link(void)
{
    bool     link_up[FORWARDING_EXAMPLE_ETHERNET_PORT_NUM] = {false, false};
    uint32_t wait_ms = 0;

    printf("Waiting for the Ethernet link...\n");

    forwarding_example_link_get(link_up);

    while (!(link_up[0] && link_up[1]))
    {
        if ((link_up[0] || link_up[1]))
        {
            /* One port is up: give the other port some time, then continue. */
            if (wait_ms >= FORWARDING_EXAMPLE_LINK_WAIT_MS)
            {
                break;
            }

            wait_ms++;
        }

        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
        forwarding_example_link_get(link_up);
    }

    printf("Link: Port 0 %s, Port 1 %s\n", link_up[0] ? "up" : "down", link_up[1] ? "up" : "down");
}

/*******************************************************************************************************************//**
 * @brief      Prints the forwarding rules of the selected table.
 * @param[in]  table    Selected forwarding table.
 * @retval     None.
 **********************************************************************************************************************/
static void forwarding_example_rules_print(forwarding_example_table_t table)
{
    printf("\n%s: %s\n", gp_table_name[table], gp_rule_field[table]);

    if (FORWARDING_EXAMPLE_TABLE_ROUTING == table)
    {
        printf("  %-14s -> Port 0: TTL - 1, DA 02:00:00:00:10:01, SA = MAC address of Port 0\n", gp_rule_key[table][0]);
        printf("  %-14s -> Port 1: TTL - 1, DA 02:00:00:00:20:01, SA = MAC address of Port 1, VLAN ID 10 -> 20\n",
               gp_rule_key[table][1]);
        printf("  %-14s -> rejected (not forwarded)\n", gp_rule_key[table][2]);
        printf("  %-14s -> Port 0 and Port 1 (frame not changed)\n\n", "others");
    }
    else
    {
        printf("  %-30s -> Port 0\n", gp_rule_key[table][0]);
        printf("  %-30s -> Port 1\n", gp_rule_key[table][1]);
        printf("  %-30s -> rejected (not forwarded)\n", gp_rule_key[table][2]);
        printf("  %-30s -> Port 0 and Port 1\n\n", "others");
    }
}

/*******************************************************************************************************************//**
 * @brief      Clears the frame counters of the Ethernet ports and restarts the cycle count.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
static void forwarding_example_statistics_clear(void)
{
    forwarding_example_port_counter_clear();

    g_cycle_count = 0;
}

/*******************************************************************************************************************//**
 * @brief      Prints the statistics line: the frames that each port transmitted and received since the statistics
 *             were cleared, compared with the number expected for the completed cycles.
 * @param[in]  verdict    true to print OK / NG for each port (only valid between two cycles), false to print the
 *                        counters only.
 * @retval     None.
 **********************************************************************************************************************/
static void forwarding_example_statistics_print(bool verdict)
{
    forwarding_example_port_counter_t counter[FORWARDING_EXAMPLE_ETHERNET_PORT_NUM];
    bool                              link_up[FORWARDING_EXAMPLE_ETHERNET_PORT_NUM];
    uint32_t                          expected = g_cycle_count * FORWARDING_EXAMPLE_PORT_FRAMES_PER_CYCLE;

    forwarding_example_link_get(link_up);

    printf("[STAT] cycles=%u (expected per port: tx=%u)", (unsigned int) g_cycle_count, (unsigned int) expected);

    for (uint8_t port = 0; port < FORWARDING_EXAMPLE_ETHERNET_PORT_NUM; port++)
    {
        forwarding_example_port_counter_get(port, &counter[port]);

        uint32_t tx = counter[port].tx;
        uint32_t rx = counter[port].rx;

        const char * p_result = "";

        if (!link_up[port])
        {
            p_result = "(link down)";
        }
        else if (verdict)
        {
            p_result = (tx == expected) ? "OK" : "NG";
        }
        else
        {
            /* The verdict is not valid while a cycle is in progress */
        }

        printf(" | Port %u tx=%u rx=%u %s", (unsigned int) port, (unsigned int) tx, (unsigned int) rx, p_result);
    }

    printf("\n");
}

/*******************************************************************************************************************//**
 * @brief      Prints the table change and applies it: the forwarding table of the L3 Switch is reconfigured and the
 *             frames are rebuilt for the new table.
 * @param[in]  table    Forwarding table to apply.
 * @retval     FSP_SUCCESS    The table is applied.
 * @retval     Other          Error code returned by the Layer 3 Switch driver.
 **********************************************************************************************************************/
static fsp_err_t forwarding_example_table_apply(forwarding_example_table_t table)
{
    fsp_err_t err = forwarding_example_table_configure(table);

    if (FSP_SUCCESS == err)
    {
        forwarding_example_send_data_set(table);
        forwarding_example_rules_print(table);
        forwarding_example_statistics_clear();
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief      Starts the Watch mode: configures the L3 Switch, creates the RX queue the first time, discards the old
 *             frames, and clears the counters.
 * @param[in]  None.
 * @retval     FSP_SUCCESS    The Watch mode is started.
 * @retval     Other          Error code returned by the Layer 3 Switch driver.
 **********************************************************************************************************************/
static fsp_err_t forwarding_example_watch_start(void)
{
    fsp_err_t err = forwarding_example_watch_configure();

    if (FSP_SUCCESS != err)
    {
        return err;
    }

    forwarding_example_reception_descriptor_initialize();
    forwarding_example_reception_flush();

    memset(gp_watch_counter, 0, sizeof(gp_watch_counter));
    memset(gp_watch_kind, 0, sizeof(gp_watch_kind));

    printf("\nWatch mode: each new kind of frame received by Port 0 and Port 1 is printed once "
           "(this board does not send)\n");
    printf("Type m, v, l or r to send frames again with a forwarding table, p to show or hide every frame\n\n");

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief      Prints the header of a received frame: the MAC addresses, the VLAN ID, the IPv4 addresses, the Time To
 *             Live, and the result of the IPv4 header checksum. A TTL smaller than the TTL of the sent frames shows that
 *             the L3 Switch routed the frame (L3 update).
 * @param[in]  port_num      Port that received the frame.
 * @param[in]  p_frame       Received frame.
 * @param[in]  length        Length of the received frame in bytes.
 * @param[in]  print         true to print the line, false to only count the routed frames.
 * @retval     None.
 **********************************************************************************************************************/
static void forwarding_example_frame_print(uint8_t port_num, const uint8_t * p_frame, uint32_t length, bool print)
{
    uint32_t offset = FORWARDING_EXAMPLE_ETHERNET_HEADER_LENGTH;
    uint32_t type;
    int32_t  vlan_id = -1;

    if (FORWARDING_EXAMPLE_ETHERNET_HEADER_LENGTH > length)
    {
        if (print)
        {
            printf("RX Port %u: short frame (%u bytes)\n", (unsigned int) port_num, (unsigned int) length);
        }

        return;
    }

    type = ((uint32_t) p_frame[12] << 8) | p_frame[13];

    if ((FORWARDING_EXAMPLE_FRAME_TYPE_VLAN == type) &&
        ((FORWARDING_EXAMPLE_ETHERNET_HEADER_LENGTH + FORWARDING_EXAMPLE_VLAN_TAG_LENGTH) <= length))
    {
        vlan_id = (int32_t) ((((uint32_t) p_frame[14] << 8) | p_frame[15]) & 0x0FFFU);
        type    = ((uint32_t) p_frame[16] << 8) | p_frame[17];
        offset += FORWARDING_EXAMPLE_VLAN_TAG_LENGTH;
    }

    if (print)
    {
        printf("RX Port %u: DA %02X:%02X:%02X:%02X:%02X:%02X SA %02X:%02X:%02X:%02X:%02X:%02X",
               (unsigned int) port_num,
               p_frame[0], p_frame[1], p_frame[2], p_frame[3], p_frame[4], p_frame[5],
               p_frame[6], p_frame[7], p_frame[8], p_frame[9], p_frame[10], p_frame[11]);

        if (0 <= vlan_id)
        {
            printf(" VLAN %d", (int) vlan_id);
        }
        else
        {
            printf(" no VLAN");
        }
    }

    if ((FORWARDING_EXAMPLE_FRAME_TYPE_IPV4 == type) && ((offset + FORWARDING_EXAMPLE_IPV4_HEADER_SIZE) <= length))
    {
        const uint8_t * p_ip      = &p_frame[offset];
        uint8_t         ttl       = p_ip[FORWARDING_EXAMPLE_IPV4_TTL_OFFSET];
        bool            routed    = (ttl == (FORWARDING_EXAMPLE_IPV4_TTL - 1));
        bool            checksum  = (0U == forwarding_example_ipv4_checksum(p_ip, FORWARDING_EXAMPLE_IPV4_HEADER_SIZE));

        if (print)
        {
            printf(" | IPv4 %u.%u.%u.%u -> %u.%u.%u.%u TTL %u%s checksum %s\n",
                   p_ip[FORWARDING_EXAMPLE_IPV4_SOURCE_OFFSET], p_ip[FORWARDING_EXAMPLE_IPV4_SOURCE_OFFSET + 1U],
                   p_ip[FORWARDING_EXAMPLE_IPV4_SOURCE_OFFSET + 2U], p_ip[FORWARDING_EXAMPLE_IPV4_SOURCE_OFFSET + 3U],
                   p_ip[FORWARDING_EXAMPLE_IPV4_DESTINATION_OFFSET],
                   p_ip[FORWARDING_EXAMPLE_IPV4_DESTINATION_OFFSET + 1U],
                   p_ip[FORWARDING_EXAMPLE_IPV4_DESTINATION_OFFSET + 2U],
                   p_ip[FORWARDING_EXAMPLE_IPV4_DESTINATION_OFFSET + 3U],
                   (unsigned int) ttl, routed ? " (routed: TTL - 1)" : "", checksum ? "OK" : "NG");
        }

        if (routed && (port_num < FORWARDING_EXAMPLE_ETHERNET_PORT_NUM))
        {
            gp_watch_counter[port_num].routed++;
        }
    }
    else if (print)
    {
        printf(" | type 0x%04X, %u bytes\n", (unsigned int) type, (unsigned int) length);
    }
    else
    {
        /* Nothing to print */
    }
}

/*******************************************************************************************************************//**
 * @brief      Records the kind of a received frame and tells if it is a new one. A kind is forgotten when no frame of
 *             this kind is received during a whole period, so it is printed again when it comes back.
 * @param[in]  port_num      Port that received the frame.
 * @param[in]  p_frame       Received frame.
 * @param[in]  length        Length of the received frame in bytes.
 * @retval     true if this kind of frame was not recorded yet, false otherwise.
 **********************************************************************************************************************/
static bool forwarding_example_watch_kind_is_new(uint8_t port_num, const uint8_t * p_frame, uint32_t length)
{
    uint32_t header_length = (length < FORWARDING_EXAMPLE_WATCH_HEADER_LENGTH) ?
                             length : FORWARDING_EXAMPLE_WATCH_HEADER_LENGTH;
    forwarding_example_watch_kind_t * p_free = NULL;

    for (uint32_t i = 0; i < FORWARDING_EXAMPLE_WATCH_KIND_NUM; i++)
    {
        forwarding_example_watch_kind_t * p_kind = &gp_watch_kind[i];

        if (!p_kind->used)
        {
            p_free = p_kind;
        }
        else if ((p_kind->port == port_num) && (p_kind->length == length) &&
                 (0 == memcmp(p_kind->header, p_frame, header_length)))
        {
            p_kind->seen = true;

            return false;
        }
        else
        {
            /* Another kind of frame */
        }
    }

    if (NULL != p_free)
    {
        p_free->used   = true;
        p_free->seen   = true;
        p_free->port   = port_num;
        p_free->length = length;
        memcpy(p_free->header, p_frame, header_length);
    }

    return true;
}

/*******************************************************************************************************************//**
 * @brief      Forgets the kinds of frame that were not received during the period that ends now.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
static void forwarding_example_watch_kind_expire(void)
{
    for (uint32_t i = 0; i < FORWARDING_EXAMPLE_WATCH_KIND_NUM; i++)
    {
        gp_watch_kind[i].used = gp_watch_kind[i].used && gp_watch_kind[i].seen;
        gp_watch_kind[i].seen = false;
    }
}

/*******************************************************************************************************************//**
 * @brief      Prints the number of frames that each port received in the Watch mode.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
static void forwarding_example_watch_statistics_print(void)
{
    printf("[RX] Port 0 frames=%u routed=%u | Port 1 frames=%u routed=%u\n",
           (unsigned int) gp_watch_counter[0].frames, (unsigned int) gp_watch_counter[0].routed,
           (unsigned int) gp_watch_counter[1].frames, (unsigned int) gp_watch_counter[1].routed);
}

/*******************************************************************************************************************//**
 * @brief      Watch mode: prints the header of each new kind of frame received by Port 0 and Port 1 (of every frame
 *             if the log of every frame is enabled with 'p') until a key selects a forwarding table. This board does not
 *             send frames in this mode.
 * @param[in,out] p_table      Selected forwarding table, updated when a table is selected.
 * @param[in,out] p_watching   Watch mode state, cleared when a table is selected.
 * @retval        FSP_SUCCESS  Normal operation.
 * @retval        Other        Error code returned by the Layer 3 Switch driver when the table is changed.
 **********************************************************************************************************************/
static fsp_err_t forwarding_example_watch_run(forwarding_example_table_t * p_table, bool * p_watching)
{
    uint8_t  buffer[FORWARDING_EXAMPLE_RX_BUFFER_SIZE];
    uint8_t  port_num   = 0;
    uint32_t elapsed_ms = 0;

    while (1)
    {
        forwarding_example_key_action_t action = forwarding_example_key_get();

        if (forwarding_example_table_get(action, p_table))
        {
            *p_watching = false;

            return forwarding_example_table_apply(*p_table);
        }

        if (FORWARDING_EXAMPLE_KEY_LOG == action)
        {
            forwarding_example_frame_log_toggle();
        }

        uint32_t length = forwarding_example_reception_update(&port_num, buffer, sizeof(buffer));

        if (0U != length)
        {
            if (port_num < FORWARDING_EXAMPLE_ETHERNET_PORT_NUM)
            {
                gp_watch_counter[port_num].frames++;
            }

            bool is_new = forwarding_example_watch_kind_is_new(port_num, buffer, length);

            forwarding_example_frame_print(port_num, buffer, length, is_new || g_frame_log);

            continue;
        }

        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
        elapsed_ms++;

        if (FORWARDING_EXAMPLE_WATCH_PERIOD_MS <= elapsed_ms)
        {
            elapsed_ms = 0;
            forwarding_example_watch_statistics_print();
            forwarding_example_watch_kind_expire();
        }
    }
}

/*******************************************************************************************************************//**
 * @brief      Sends frame A, B, C, D one after the other (100 ms apart) and prints the statistics every 8 cycles. If
 *             the log of every frame is enabled with 'p', the expected forwarding result of each frame and the
 *             statistics of every cycle are printed. The keys are checked before every frame.
 * @param[in,out] p_table      Selected forwarding table, updated if the user selects another table.
 * @param[in,out] p_paused     Pause state, toggled by ENTER.
 * @param[in,out] p_watching   Watch mode state, set if the user selects the Watch mode.
 * @retval        FSP_SUCCESS  Normal operation.
 * @retval        Other        Error code returned by the Layer 3 Switch driver when the table is changed.
 **********************************************************************************************************************/
static fsp_err_t forwarding_example_cycle_run(forwarding_example_table_t * p_table, bool * p_paused, bool * p_watching)
{
    fsp_err_t err   = FSP_SUCCESS;
    uint32_t  frame = 0;

    while (FORWARDING_EXAMPLE_FRAME_NUM > frame)
    {
        forwarding_example_key_action_t action = forwarding_example_key_get();

        if (FORWARDING_EXAMPLE_KEY_PAUSE == action)
        {
            *p_paused = !(*p_paused);

            printf("[%s] sent=%u skipped=%u\n", *p_paused ? "PAUSED" : "RESUMED", (unsigned int) g_tx_frame_count,
                   (unsigned int) g_tx_skip_count);
            forwarding_example_statistics_print(false);
        }
        else if (FORWARDING_EXAMPLE_KEY_LOG == action)
        {
            forwarding_example_frame_log_toggle();
        }
        else if (FORWARDING_EXAMPLE_KEY_WATCH == action)
        {
            *p_watching = true;

            return forwarding_example_watch_start();
        }
        else if (forwarding_example_table_get(action, p_table))
        {
            err = forwarding_example_table_apply(*p_table);

            /* The next cycle starts with frame A of the new table. */
            return err;
        }
        else
        {
            /* No key was pressed. */
        }

        if (*p_paused)
        {
            R_BSP_SoftwareDelay(FORWARDING_EXAMPLE_SEND_PERIOD_MS, BSP_DELAY_UNITS_MILLISECONDS);
            continue;
        }

        if (!forwarding_example_transmit_update((forwarding_example_frame_t) frame))
        {
            printf("TX %s skipped (previous frame is still being sent)\n", gp_frame_name[frame]);
        }
        else if (g_frame_log)
        {
            printf("TX %s [%-20s] -> %s\n", gp_frame_name[frame], gp_frame_key[*p_table][frame],
                   gp_frame_result[*p_table][frame]);
        }
        else
        {
            /* Sent, the line of every frame is hidden */
        }

        R_BSP_SoftwareDelay(FORWARDING_EXAMPLE_SEND_PERIOD_MS, BSP_DELAY_UNITS_MILLISECONDS);
        frame++;
    }

    g_cycle_count++;

    if (g_frame_log || (0U == (g_cycle_count % FORWARDING_EXAMPLE_STATISTICS_CYCLES)))
    {
        forwarding_example_statistics_print(true);
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief      Entry point for the Forwarding example. Initializes the console, prints the banner, asks the user for
 *             the forwarding table (or the Watch mode), opens the Layer 3 switch, and either configures the table with
 *             its three rules and sends frame A, B, C, D repeatedly, or prints the frames received by both ports. At
 *             runtime, ENTER pauses or resumes the transmission, m / v / l / r change the forwarding table, and w
 *             starts the Watch mode.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
void forwarding_example_entry(void)
{
    fsp_err_t err = FSP_SUCCESS;

    uint32_t status = uart_console_init();
    if (FSP_SUCCESS != status)
    {
        return;
    }

    fsp_pack_version_t version = {0};

    /* Version get API for FLEX pack information */
    R_FSP_VersionGet(&version);

    /* Print the EP banner on the console */
    printf(BANNER_INFO, EP_VERSION, version.version_id_b.major, version.version_id_b.minor,
           version.version_id_b.patch);

    printf(EP_INFO);

    forwarding_example_table_t table    = FORWARDING_EXAMPLE_TABLE_MAC;
    bool                       watching = forwarding_example_mode_select(&table);

    err = R_LAYER3_SWITCH_Open(&g_layer3_switch0_ctrl, &g_layer3_switch0_cfg);
    forwarding_handle_error(err, "layer3 switch open");
    if (FSP_SUCCESS != err)
    {
        return;
    }

    g_tx_queue_index = forwarding_example_transmit_descriptor_initialize();

    forwarding_example_wait_link();

    if (watching)
    {
        err = forwarding_example_watch_start();
        if (FSP_SUCCESS != err)
        {
            return;
        }
    }
    else
    {
        err = forwarding_example_table_apply(table);
        if (FSP_SUCCESS != err)
        {
            return;
        }

        printf("Start Forwarding project (%s)\n", gp_table_name[table]);
        printf("Press ENTER to pause or resume the transmission, m / v / l / r to change the table, w to watch, "
               "or p to show or hide every frame\n\n");
    }

    /* Discard the keys typed before this point, for example the ENTER that follows the selection of the table. */
    forwarding_example_key_flush();

    bool paused = false;

    while (1)
    {
        if (watching)
        {
            err = forwarding_example_watch_run(&table, &watching);

            if (FSP_SUCCESS == err)
            {
                printf("Start Forwarding project (%s)\n\n", gp_table_name[table]);
                paused = false;
            }
        }
        else
        {
            err = forwarding_example_cycle_run(&table, &paused, &watching);
        }

        if (FSP_SUCCESS != err)
        {
            return;
        }
    }
}
