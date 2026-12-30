/***********************************************************************************************************************
 * File Name    : frer_example.c
 * Description  : Contains data structures and functions for the FRER example application (sender and receiver).
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#include "hal_data.h"
#include "frer.h"
#include "frer_example.h"
#include "console/uart_console.h"
#include "stdio.h"
#include "string.h"

#define FRER_EXAMPLE_SEND_PERIOD_MS         (100)
#define FRER_EXAMPLE_LOOP_PERIOD_MS         (1)
#define FRER_EXAMPLE_STATISTICS_PERIOD_MS   (1000)
#define FRER_EXAMPLE_MARKER_SEARCH_FIRST    (40U)
#define FRER_EXAMPLE_MARKER_SEARCH_LAST     (72U)

/* The receiver reports a result only after this number of frames were delivered to the CPU */
#define FRER_EXAMPLE_VERDICT_MIN_FRAMES     (10U)

/* Statistics of the frames delivered to the CPU (after the elimination of the duplicates by the L3 Switch) */
typedef struct st_frer_example_statistics
{
    uint32_t received;        /* Frames delivered to the CPU                                         */
    uint32_t via_port[2];     /* ... of which delivered through Port 0 / Port 1                      */
    uint32_t gap;             /* Sequence numbers that arrived on neither port (lost)                */
    uint32_t dup_passed;      /* Repeated or older sequence numbers that reached the CPU             */
    uint32_t path_switch;     /* Number of times the delivering port changed                         */
    uint32_t eliminated;      /* Duplicates discarded by the L3 Switch (FRER discarded packet count) */
} frer_example_statistics_t;

static frer_example_statistics_t g_statistics;
static bool                      g_have_last_sequence = false;
static uint16_t                  g_last_sequence      = 0;
static int32_t                   g_last_port          = -1;
static int32_t                   g_marker_offset      = -1;
static uint32_t                  g_previous_received  = 0;      /* Frames delivered up to the previous statistics line */
static bool                      g_frame_log          = false;  /* true: print one line for every frame (key 'p')    */

static rmac_phy_instance_ctrl_t * const gp_rmac_phy_ctrl[FRER_EXAMPLE_ETHERNET_PORT_NUM] =
{
    &g_rmac_phy0_ctrl,
    &g_rmac_phy1_ctrl,
};

/*******************************************************************************************************************//**
 * @brief      Reads one character from the console without blocking. Enter (CR / LF) is ignored.
 * @param[in]  None.
 * @retval     The character, or -1 if no character is available.
 **********************************************************************************************************************/
static int frer_example_getchar_nonblocking(void)
{
    while (uart_console_has_char())
    {
        int key = getchar();

        if (('\r' != key) && ('\n' != key))
        {
            return key;
        }
    }

    return -1;
}

/*******************************************************************************************************************//**
 * @brief      Checks the console for the 'p' key, which shows or hides the log line of every frame.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
static void frer_example_frame_log_key_check(void)
{
    int key = frer_example_getchar_nonblocking();

    if (('p' == key) || ('P' == key))
    {
        g_frame_log = !g_frame_log;
        printf("[LOG] Log of every frame: %s (press p to change)\n\n", g_frame_log ? "ON" : "OFF");
    }
}

/*******************************************************************************************************************//**
 * @brief      Reads the Ethernet link state of both ports.
 * @param[out] link_up    Link state of Port 0 and Port 1 (true: link up).
 * @retval     None.
 **********************************************************************************************************************/
static void frer_example_link_get(bool link_up[FRER_EXAMPLE_ETHERNET_PORT_NUM])
{
    for (uint8_t port = 0; port < FRER_EXAMPLE_ETHERNET_PORT_NUM; port++)
    {
        link_up[port] = (FSP_SUCCESS == R_RMAC_PHY_LinkStatusGet(gp_rmac_phy_ctrl[port]));
    }
}

/*******************************************************************************************************************//**
 * @brief      Asks the user to select the role of this board and waits for the answer. The question is printed once;
 *             press ENTER or any other key to print it again (for example after opening the terminal late).
 * @param[in]  None.
 * @retval     The selected role.
 **********************************************************************************************************************/
static frer_example_role_t frer_example_role_select(void)
{
    bool show_menu = true;

    while (1)
    {
        if (show_menu)
        {
            show_menu = false;
            printf("Select the role of this board:\n");
            printf("  [s] Sender   : number each frame (R-TAG) and replicate it to Port 0 and Port 1\n");
            printf("  [r] Receiver : eliminate the duplicates and pass one copy to the CPU\n");
            printf("Type s or r (ENTER shows this menu again): \n");
        }

        int key = frer_example_getchar_nonblocking();

        if (('s' == key) || ('S' == key))
        {
            return FRER_EXAMPLE_ROLE_SENDER;
        }

        if (('r' == key) || ('R' == key))
        {
            return FRER_EXAMPLE_ROLE_RECEIVER;
        }

        if (-1 != key)
        {
            show_menu = true;
        }

        /* ENTER is not returned by frer_example_getchar_nonblocking(): detect it as a complete line */
        if (uart_console_has_line())
        {
            uart_console_read(NULL, 0);
            show_menu = true;
        }

        R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);
    }
}

/*******************************************************************************************************************//**
 * @brief      Waits until the Ethernet link of at least one port is up and prints the state of both ports.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
static void frer_example_wait_link(void)
{
    bool link_up[FRER_EXAMPLE_ETHERNET_PORT_NUM] = {false, false};

    printf("Waiting for the Ethernet link...\n");

    while (!(link_up[0] || link_up[1]))
    {
        frer_example_link_get(link_up);

        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
    }

    printf("Link: Port 0 %s, Port 1 %s\n", link_up[0] ? "up" : "down", link_up[1] ? "up" : "down");
}

/*******************************************************************************************************************//**
 * @brief      Prints the status line of the sender (once per second) with the result of the check.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
static void frer_example_sender_print_status(void)
{
    bool        link_up[FRER_EXAMPLE_ETHERNET_PORT_NUM];
    const char * p_result;

    frer_example_link_get(link_up);

    if (!(link_up[0] || link_up[1]))
    {
        p_result = "FAIL (no link)";
    }
    else if (0U != g_tx_skip_count)
    {
        p_result = "FAIL (frames skipped)";
    }
    else if (!(link_up[0] && link_up[1]))
    {
        p_result = "OK, ONE PATH ONLY (a link is down)";
    }
    else
    {
        p_result = "OK";
    }

    printf("[TX] RESULT: %s | sent=%u skipped=%u | link: Port0 %s, Port1 %s\n", p_result,
           (unsigned int) g_tx_frame_count, (unsigned int) g_tx_skip_count, link_up[0] ? "up" : "down",
           link_up[1] ? "up" : "down");
}

/*******************************************************************************************************************//**
 * @brief      Sender main loop. Opens the TX descriptor queue, waits for link up, adds the forwarding rule that
 *             replicates the frames to both Ethernet ports, then sends one numbered frame every 100 ms. A status line
 *             with the result is printed once per second. The user can press ENTER at runtime to pause or resume the
 *             transmission, and 'p' to show or hide the log line of every frame.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
static void frer_example_sender_run(void)
{
    g_tx_queue_index = frer_example_transmit_descriptor_initialize();

    frer_example_wait_link();

    frer_example_sender_table_configure();

    printf("Start SENDER project (FRER replication enabled)\n");
    printf("Press ENTER to pause or resume the transmission, p to show or hide every frame\n\n");

    bool     paused     = false;
    uint32_t elapsed_ms = 0;

    while(1)
    {
        frer_example_frame_log_key_check();

        /* Non-blocking check: pause or resume the transmission when Enter is pressed */
        if (uart_console_has_line())
        {
            char tmp[8];
            uart_console_read(tmp, sizeof(tmp));
            paused = !paused;

            printf("[%s] sent=%u skipped=%u\n\n", paused ? "PAUSED" : "RESUMED", (unsigned int) g_tx_frame_count,
                   (unsigned int) g_tx_skip_count);
        }

        if (!paused)
        {
            uint32_t frame_number = g_tx_frame_count;

            if (frer_example_transmit_update())
            {
                if (g_frame_log)
                {
                    printf("TX #%u -> Port 0, Port 1\n", (unsigned int) frame_number);
                }
            }
            else if (g_frame_log)
            {
                printf("TX skipped (previous frame is still being sent)\n");
            }
        }

        R_BSP_SoftwareDelay(FRER_EXAMPLE_SEND_PERIOD_MS, BSP_DELAY_UNITS_MILLISECONDS);
        elapsed_ms += FRER_EXAMPLE_SEND_PERIOD_MS;

        if (FRER_EXAMPLE_STATISTICS_PERIOD_MS <= elapsed_ms)
        {
            elapsed_ms = 0;

            if (!paused)
            {
                frer_example_sender_print_status();
            }
        }
    }
}

/*******************************************************************************************************************//**
 * @brief      Processes one frame delivered to the CPU. Reads the R-TAG sequence number and the application frame
 *             counter, updates the statistics (lost frames, duplicates that reached the CPU, delivering port) and
 *             prints the frame if the log of every frame is enabled.
 * @param[in]  port        Port through which the frame was delivered.
 * @param[in]  p_frame     Pointer to the received frame.
 * @param[in]  length      Length of the received frame, in bytes.
 * @retval     None.
 **********************************************************************************************************************/
static void frer_example_process_frame(uint8_t port, const uint8_t * p_frame, uint32_t length)
{
    uint16_t sequence = (uint16_t) (((uint16_t) p_frame[FRER_EXAMPLE_RTAG_SEQUENCE_NUM_OFFSET] << 8) |
                                    (uint16_t) p_frame[FRER_EXAMPLE_RTAG_SEQUENCE_NUM_OFFSET + 1U]);

    /* Locate the application marker "FRER" once. Offset 48 means one R-TAG on the wire, 54 means two R-TAGs. */
    if (g_marker_offset < 0)
    {
        for (uint32_t offset = FRER_EXAMPLE_MARKER_SEARCH_FIRST;
             (offset <= FRER_EXAMPLE_MARKER_SEARCH_LAST) && ((offset + FRER_EXAMPLE_APP_COUNTER_LENGTH) <= length);
             offset++)
        {
            if (('F' == p_frame[offset]) && ('R' == p_frame[offset + 1U]) &&
                ('E' == p_frame[offset + 2U]) && ('R' == p_frame[offset + 3U]))
            {
                g_marker_offset = (int32_t) offset;
                printf("Application marker found at frame offset %d (48 = one R-TAG)\n", (int) g_marker_offset);
                break;
            }
        }
    }

    uint32_t app_counter = 0;
    bool     have_app    = false;

    if ((g_marker_offset >= 0) && (((uint32_t) g_marker_offset + FRER_EXAMPLE_APP_COUNTER_LENGTH) <= length))
    {
        const uint8_t * p = &p_frame[g_marker_offset + 4];

        app_counter = ((uint32_t) p[0] << 24) | ((uint32_t) p[1] << 16) | ((uint32_t) p[2] << 8) | (uint32_t) p[3];
        have_app    = true;
    }

    /* Sequence check (16 bit, wrap-around safe) */
    if (!g_have_last_sequence)
    {
        g_have_last_sequence = true;
        g_last_sequence      = sequence;
    }
    else
    {
        int16_t delta = (int16_t) (sequence - g_last_sequence);

        if (1 == delta)
        {
            g_last_sequence = sequence;
        }
        else if (delta > 1)
        {
            g_statistics.gap += (uint32_t) (delta - 1);
            g_last_sequence   = sequence;
        }
        else
        {
            /* delta <= 0: the same or an older sequence number reached the CPU */
            g_statistics.dup_passed++;
        }
    }

    g_statistics.received++;
    g_statistics.via_port[port & 1U]++;

    if ((-1 != g_last_port) && (g_last_port != (int32_t) port))
    {
        g_statistics.path_switch++;
    }
    g_last_port = (int32_t) port;

    if (!g_frame_log)
    {
        return;
    }

    if (have_app)
    {
        printf("RX seq=%u app=%u via Port %u | %u bytes\n", (unsigned int) sequence, (unsigned int) app_counter,
               (unsigned int) port, (unsigned int) length);
    }
    else
    {
        printf("RX seq=%u app=- via Port %u | %u bytes\n", (unsigned int) sequence, (unsigned int) port,
               (unsigned int) length);
    }
}

/*******************************************************************************************************************//**
 * @brief      Prints the statistics line (once per second) with the result of the check.
 *             FAIL  : a frame was lost (gap) or a duplicate reached the CPU (dup).
 *             OK    : frames are delivered once and one copy of every frame is eliminated (both paths work).
 *             OK, ONE PATH ONLY : frames are delivered once, but no redundant copy arrives (a link or cable is down).
 *             WAIT  : fewer than 10 frames received. IDLE: no new frame during the last second.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
static void frer_example_print_statistics(void)
{
    bool         link_up[FRER_EXAMPLE_ETHERNET_PORT_NUM];
    const char * p_result;
    uint32_t     new_eliminated = frer_example_discard_count_get();
    uint32_t     new_received   = g_statistics.received - g_previous_received;

    g_statistics.eliminated += new_eliminated;
    g_previous_received      = g_statistics.received;

    frer_example_link_get(link_up);

    if ((0U != g_statistics.gap) || (0U != g_statistics.dup_passed))
    {
        p_result = "FAIL (frame lost or duplicate delivered, ENTER clears)";
    }
    else if (g_statistics.received < FRER_EXAMPLE_VERDICT_MIN_FRAMES)
    {
        p_result = "WAIT (collecting frames)";
    }
    else if (0U == new_received)
    {
        p_result = "IDLE (no new frame)";
    }
    else if (link_up[0] && link_up[1] && (0U != new_eliminated))
    {
        p_result = "OK";
    }
    else
    {
        p_result = "OK, ONE PATH ONLY (no redundant copy)";
    }

    printf("[STAT] RESULT: %s | rx=%u gap=%u dup=%u elim=%u | Port0=%u Port1=%u switch=%u"
           " | link: Port0 %s, Port1 %s\n",
           p_result,(unsigned int) g_statistics.received, (unsigned int) g_statistics.gap,
           (unsigned int) g_statistics.dup_passed, (unsigned int) g_statistics.eliminated,
           (unsigned int) g_statistics.via_port[0], (unsigned int) g_statistics.via_port[1],
           (unsigned int) g_statistics.path_switch, link_up[0] ? "up" : "down", link_up[1] ? "up" : "down");
}

/*******************************************************************************************************************//**
 * @brief      Receiver main loop. Creates one RX descriptor queue per port, waits for link up, adds the forwarding
 *             rules with FRER elimination, then polls both queues. A statistics line with the result of the check is
 *             printed once per second; the log line of every frame is printed only if it is enabled with the 'p' key.
 *             The user can press ENTER at runtime to clear the statistics.
 * @param[in]  sequence_history_length    Sequence history length of the FRER sequence recovery.
 * @retval     None.
 **********************************************************************************************************************/
static void frer_example_receiver_run(uint32_t sequence_history_length)
{
    for (uint8_t port = 0; port < FRER_EXAMPLE_ETHERNET_PORT_NUM; port++)
    {
        g_rx_queue_index_port[port] = frer_example_reception_descriptor_initialize(port);
    }

    frer_example_wait_link();

    frer_example_receiver_table_configure(sequence_history_length);

    printf("Start RECEIVER project (FRER elimination enabled, %s recovery)\n",
           (FRER_EXAMPLE_HISTORY_LENGTH_MATCH == sequence_history_length) ? "match" : "vector");
    printf("Press ENTER to clear the statistics, p to show or hide every frame\n\n");

    /* Static, so the 1514-byte frame buffer does not use the main stack */
    static uint8_t p_recv_buffer[FRER_EXAMPLE_ETHERNET_FRAME_SIZE];
    uint32_t       recv_length = 0;
    uint32_t elapsed_ms  = 0;

    while(1)
    {
        /* Poll both ports. The frame is delivered through the port that received it first. */
        for (uint8_t port = 0; port < FRER_EXAMPLE_ETHERNET_PORT_NUM; port++)
        {
            recv_length = frer_example_reception_update(port, p_recv_buffer, sizeof(p_recv_buffer));

            if (0 < recv_length)
            {
                frer_example_process_frame(port, p_recv_buffer, recv_length);
            }
        }

        frer_example_frame_log_key_check();

        /* Non-blocking check: clear the statistics when Enter is pressed */
        if (uart_console_has_line())
        {
            char tmp[8];
            uart_console_read(tmp, sizeof(tmp));

            memset(&g_statistics, 0, sizeof(g_statistics));
            g_have_last_sequence = false;
            g_last_port          = -1;
            g_previous_received  = 0;

            printf("[STAT] cleared\n\n");
        }

        R_BSP_SoftwareDelay(FRER_EXAMPLE_LOOP_PERIOD_MS, BSP_DELAY_UNITS_MILLISECONDS);
        elapsed_ms += FRER_EXAMPLE_LOOP_PERIOD_MS;

        if (FRER_EXAMPLE_STATISTICS_PERIOD_MS <= elapsed_ms)
        {
            elapsed_ms = 0;
            frer_example_print_statistics();
        }
    }
}

/*******************************************************************************************************************//**
 * @brief      Entry point for the FRER example. Initializes the console, prints the banner, asks the user for the
 *             role of the board (Sender or Receiver), opens the Layer 3 switch with the port MAC addresses of that
 *             role, and runs the sender or the receiver main loop.
 * @param[in]  None.
 * @retval     None.
 **********************************************************************************************************************/
void frer_example_entry(void)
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

    frer_example_role_t role = frer_example_role_select();

    /* The receiver uses the match algorithm of the FRER sequence recovery. The vector algorithm
     * (FRER_EXAMPLE_HISTORY_LENGTH_VECTOR) is also supported by frer_example_receiver_table_configure(). */
    uint32_t sequence_history_length = FRER_EXAMPLE_HISTORY_LENGTH_MATCH;

    /* Each role has its own port MAC addresses (set before the Layer 3 switch is opened) */
    frer_example_mac_address_set(role);

    err = R_LAYER3_SWITCH_Open(&g_layer3_switch0_ctrl, &g_layer3_switch0_cfg);
    frer_handle_error(err, "layer3 switch open");
    if (FSP_SUCCESS != err)
    {
        return;
    }

    if (FRER_EXAMPLE_ROLE_SENDER == role)
    {
        frer_example_sender_run();
    }
    else
    {
        frer_example_receiver_run(sequence_history_length);
    }
}
