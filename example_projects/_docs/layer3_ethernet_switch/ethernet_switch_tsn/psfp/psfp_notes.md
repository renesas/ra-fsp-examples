# Per-Stream Filtering and Policing (PSFP) Example on RA Boards

## Table of Contents
1. [Introduction](#introduction)
    1. [Supported Boards](#supported-boards)
2. [Required Resources](#required-resources)
    1. [Hardware Requirements](#hardware-requirements)
        1. [Required Boards](#required-boards)
        2. [Additional Hardware](#additional-hardware)
        3. [Hardware Connections](#hardware-connections)
    2. [Hardware Configuration](#hardware-configuration)
    3. [Software Requirements](#software-requirements)
3. [Verifying Application](#verifying-application)
    1. [Setting Up the Python Environment for Use Case 1](#setting-up-the-python-environment-for-use-case-1)
4. [Wireshark Verification](#wireshark-verification)
5. [Project Notes](#project-notes)
    1. [System-Level Block Diagram](#system-level-block-diagram)
    2. [FSP Modules Used](#fsp-modules-used)
    3. [Module Configuration Notes](#module-configuration-notes)
    4. [API Usage](#api-usage)
    5. [Memory Usage](#memory-usage)
    6. [Clock Configuration](#clock-configuration)
    7. [Application Execution Flow](#application-execution-flow)
    8. [Troubleshooting Tips](#troubleshooting-tips)
    9. [Known Limitations](#known-limitations)
6. [Special Topics](#special-topics)
7. [Conclusion and Next Steps](#conclusion-and-next-steps)
8. [References](#references)
9. [Notice](#notice)

## Introduction

This single-board example demonstrates IEEE 802.1Qci Per-Stream Filtering and Policing (PSFP) on the Ethernet switch. PSFP filters matching traffic streams by frame size and polices their rates.

**A stream** is a flow of Ethernet frames that match a layer-3 table entry. The switch applies the entry's PSFP configuration to matching frames. The **MSDU (MAC Service Data Unit) filter** compares the frame-data length stored by the switch with a configured maximum; the PC sender prompts for frame size directly, so no payload-size conversion is needed. A **single-bucket meter** limits traffic to a committed information rate (CIR) and committed burst size (CBS). A **double-bucket meter** also uses an excess information rate (EIR) and excess burst size (EBS). Frames may be classified green, yellow, or red by the meter and then passed or dropped according to its configuration.

The UART menu selects a traffic source and PSFP option. In **Use Case 1 — port-to-port**, `psfp_example_win.py` sends frames into Port 0. In **Use Case 2 — MCU-generated**, the microcontroller (MCU) sends frames through the internal CPU/GWCA Port 2. Both use cases send accepted frames out Port 1. The menu selects an MSDU filter, a single-bucket meter, or a double-bucket meter. The MSDU filter and single-bucket meter offer Normal and Throttle modes; Throttle mode also blocks frames while the reject status for the selected MSDU filter or meter remains set. The double-bucket meter uses Normal mode.

### Supported Boards

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| # | Board | MCU | Board-Specific Guide |
|---|-------|-----|----------------------|
| 1 | MCK-RA8T2 | R7KA8T2LFECAC | [MCK-RA8T2 Guide](psfp_board_specific_notes.md#ra8t2-mck) |
| 2 | EK-RA8T2 | R7KA8T2LFECAC | [EK-RA8T2 Guide](psfp_board_specific_notes.md#ek-ra8t2) |

</div><br>

## Required Resources

### Hardware Requirements

#### Required Boards
* 1 × Supported RA board (see [Supported Boards](#supported-boards)).

#### Additional Hardware
* 1 × USB cable for programming and debugging.
* 1 × Ethernet cable from Port 1 to a powered link partner or capture PC, for both use cases.
* Use Case 1 also needs 1 × Ethernet cable from Port 0 to the PC running the sender. If that PC also captures Port 1 traffic, it needs a second Ethernet interface.
* Use Case 1 requires a PC with [Npcap](https://npcap.com/) to run the supplied Python frame sender.

#### Hardware Connections

* Connect the RA board's USB debug port to the PC using the USB cable.
* Connect Port 1 to a powered Ethernet interface. This is the output/capture side for both use cases.
* For Use Case 1, connect Port 0 to the PC Ethernet interface that runs `psfp_example_win.py`. Keep the Port 0 sender interface separate from the Port 1 capture interface.

### Hardware Configuration
* See [Switch Settings](psfp_board_specific_notes.md) in the board guide.

### Software Requirements
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e² studio: Version 2026-10.1
* LLVM Embedded Toolchain for ARM: Version 22.1.0
* Terminal Console Application: Tera Term or a similar application
* Wireshark: Version 4.4.6
* When Use Case 1 is selected: Python 3.x, [Scapy](https://scapy.net/), and [Npcap](https://npcap.com/)

* See the [FSP version requirements](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/version_info_table.md)
  for the appropriate [FSP release](https://github.com/renesas/fsp/releases).

## Verifying Application

1. Import, generate, and build the example project once; the same image supports both use cases.
2. Connect the hardware as described in [Hardware Connections](#hardware-connections).
3. Flash the example project to the RA board using the USB debug port.
4. Open a serial terminal application (e.g. Tera Term) on the host PC and connect to the COM port provided by the board's UART console. The configuration parameters of the serial port are as follows:

   * Baud rate: 115200 bit/s
   * Data: 8 bit
   * Parity: none
   * Stop bits: 1 bit
   * Flow control: none

   Then reset the board. The terminal displays the EP banner and Main menu.
5. Enter `1` for port-to-port traffic or `2` for CPU-generated traffic, then press Enter. Use Case 2 waits for the Port 1 link before showing the PSFP option menu.
6. Select a PSFP option and, where prompted, its mode:

   ```text
   Main menu
   ├─ 1. Use case 1: PC sends test frames via Port 0
   │  └─ PSFP option menu
   │     ├─ 1. MSDU filter
   │     │  └─ Mode menu: 1. Normal | 2. Throttle
   │     ├─ 2. Single-bucket meter
   │     │  └─ Mode menu: 1. Normal | 2. Throttle
   │     └─ 3. Double-bucket meter (Normal mode only)
   └─ 2. Use case 2: MCU injects test frames via CPU/GWCA Port 2
      └─ PSFP option menu
         ├─ 1. MSDU filter
         │  └─ Mode menu: 1. Normal | 2. Throttle
         ├─ 2. Single-bucket meter
         │  └─ Mode menu: 1. Normal | 2. Throttle
         └─ 3. Double-bucket meter (Normal mode only)
   ```

   In Throttle mode, follow the clear-status prompts; Use Case 2 clears the MSDU status automatically. For Use Case 2 single-bucket and double-bucket meter tests, enter `1` at the clear prompt between frames.
7. Start the sender for Use Case 1 or follow the board prompts for Use Case 2. Capture and check Port 1 traffic as described in [Wireshark Verification](#wireshark-verification). After a test, enter `b` at the return prompt to close the switch and return to the Main menu.

### Setting Up the Python Environment for Use Case 1

* The sender offers each test at 50 Mbps. Meter tests expect 20 Mbps for the single-bucket test,
  10 Mbps for double-bucket PCP=0, and 30 Mbps for double-bucket PCP=5.
* Raw frame injection on Windows requires [Npcap](https://npcap.com/).

1. Install Python from https://www.python.org/downloads/

2. Install [Npcap](https://npcap.com/) (select WinPcap API-compatible mode during installation).

3. Open a terminal in the folder containing `psfp_example_win.py`.

4. Rename `run_psfp.txt` to `run_psfp.bat`.

5. Run `run_psfp.bat`; it creates a virtual environment, installs Scapy and starts the sender.

6. Select the PC network interface connected to Port 0. Enter the displayed interface number and
   press Enter.

7. Choose a test by entering a main-menu number, then a sub-menu number. For MSDU Filter tests,
   enter a frame size at `Frame size (0=exit):` from 74 through 1514 bytes, excluding the FCS;
   enter `0` to return to the sub-menu. Meter tests use 1006-byte frames without a frame-size prompt.
   Each test runs for 10 seconds and prints its statistics. At a sub-menu prompt, enter `b` to
   return to the main menu; at the main menu, enter `q` to exit.

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Main menu | Sub-menu input | Offered rate |
|---|---|---|
| `1` MSDU Filter | `1` Unfiltered | 50 Mbps |
| `1` MSDU Filter | `2` Filtered | 50 Mbps |
| `2: Single-bucket meter` | `1: UNFILTERED (MAC ...0B)` | 50 Mbps |
| `2: Single-bucket meter` | `2: METERED (green) -> 20 Mbps` | 50 Mbps |
| `3: Double-bucket meter` | `1: UNFILTERED (MAC ...0B)` | 50 Mbps |
| `3: Double-bucket meter` | `2: METERED PCP=0 -> 10 Mbps` | 50 Mbps |
| `3: Double-bucket meter` | `3: METERED PCP=5 -> 30 Mbps` | 50 Mbps |

</div><br>

* `Input` or `Send rate` is the achieved rate sent by the PC. `Expected` is the configured stream
  rate at the switch, not a program verdict.

## Wireshark Verification

A capture on Port 1 shows the frames forwarded after PSFP processing. A capture on Port 0 shows what the
PC sent, not what the switch forwarded.

**Pick the right interface.** Sending and capturing are two different Ethernet interfaces:

* The **sender** interface (Use Case 1 only) is the one selected when `psfp_example_win.py` prompts
  for it. It must be connected to the board's Port 0.
* The **capture** interface, selected inside Wireshark, must be connected to the board's **Port 1**.

1. In Wireshark, start a capture on the Ethernet interface connected to the board's Port 1.
2. Apply a display filter to show the filtered stream:

    `eth.dst == 44:44:44:00:00:0a`

    `eth.dst == 44:44:44:00:00:0b`

    For Use Case 2 frames only, use:
    `eth.src == 74:90:50:6d:82:01 && eth.dst == 44:44:44:00:00:0a`.
    
    `eth.src == 74:90:50:6d:82:01 && eth.dst == 44:44:44:00:00:0b`.

3. Open **Statistics → I/O Graph**, set the Y Axis to **Bits**, and compare the filtered stream's rate
   with the configured limit in the table immediately above the relevant image.
4. **PASS criterion:** a case is PASS when the measured rate is approximately equal to the expected rate
   (a small offset of a few percent is normal); an exact match is not required. A dropped stream must measure 0 Mbps.

#### Use Case 1, MSDU filter

**MSDU frame-size limit:** 1000 bytes, excluding the FCS. Frames 1000 bytes or less are forwarded; frames 1001 bytes or more are filtered (dropped).

| Case | Console keys | PSFP Test Program | Expected | Measured | Result (PASS/FAIL) |
|---|---|---|---|---|---|
| Unfiltered frame size 1106 | `1 → Enter → 1 → Enter → 1 → Enter` | `1 → Enter → 1 → Enter → 1106 → Enter` | Forwarded; about 50 Mbps | 48.28 Mbps | PASS |
| Filtered frame size 1000 | `1 → Enter → 1 → Enter → 1 → Enter` | `1 → Enter → 2 → Enter → 1000 → Enter` | Forwarded; about 50 Mbps | 48.49 Mbps | PASS |
| Filtered frame size 1001 | `1 → Enter → 1 → Enter → 1 → Enter` | `1 → Enter → 2 → Enter → 1001 → Enter` | Dropped; 0 Mbps | 0.00 Mbps | PASS |

**Note:** In the sender program, select the Ethernet interface connected to board Port 0.

<img src="images/psfp_uc1_msdu.png" alt="Use Case 1, MSDU filter" title="Use Case 1, MSDU filter" width="1080">

#### Use Case 1, single-bucket meter, green

| Case | Console keys | PSFP Test Program | Expected | Measured | Result (PASS/FAIL) |
|---|---|---|---|---|---|
| Unfiltered | `1 → Enter → 2 → Enter → 1 → Enter` | `2 → Enter → 1 → Enter` | Forwarded without a meter limit; 50 Mbps offered | 49.65 Mbps | PASS |
| Metered, green | `1 → Enter → 2 → Enter → 1 → Enter` | `2 → Enter → 2 → Enter` | 20 Mbps | 20.10 Mbps | PASS |

**Note:** In the sender program, select the Ethernet interface connected to board Port 0.

<img src="images/psfp_uc1_single.png" alt="Use Case 1, single-bucket meter, green" title="Use Case 1, single-bucket meter, green" width="1080">

#### Use Case 1, double-bucket meter, PCP 0 (yellow)

| Case | Console keys | PSFP Test Program | Expected | Measured | Result (PASS/FAIL) |
|---|---|---|---|---|---|
| Unfiltered | `1 → Enter → 3 → Enter` | `3 → Enter → 1 → Enter` | Forwarded without a meter limit; 50 Mbps offered | 49.95 Mbps | PASS |
| Metered, PCP 0 (yellow) | `1 → Enter → 3 → Enter` | `3 → Enter → 2 → Enter` | 10 Mbps | 10.12 Mbps | PASS |

**Note:** In the sender program, select the Ethernet interface connected to board Port 0.

<img src="images/psfp_uc1_double_pcp0.png" alt="Use Case 1, double-bucket meter, PCP 0" title="Use Case 1, double-bucket meter, PCP 0" width="1080">

#### Use Case 1, double-bucket meter, PCP 5

| Case | Console keys | PSFP Test Program | Expected | Measured | Result (PASS/FAIL) |
|---|---|---|---|---|---|
| Unfiltered | `1 → Enter → 3 → Enter` | `3 → Enter → 1 → Enter` | Forwarded without a meter limit; 50 Mbps offered | 49.92 Mbps | PASS |
| Metered, PCP 5 (green and yellow) | `1 → Enter → 3 → Enter` | `3 → Enter → 3 → Enter` | 30 Mbps | 30.30 Mbps | PASS |

**Note:** In the sender program, select the Ethernet interface connected to board Port 0.

<img src="images/psfp_uc1_double_pcp5.png" alt="Use Case 1, double-bucket meter, PCP 5" title="Use Case 1, double-bucket meter, PCP 5" width="1080">

#### Use Case 2, MSDU filter

| Case | Console keys | PSFP Test Program | Expected | Measured | Result (PASS/FAIL) |
|---|---|---|---|---|---|
| Unfiltered frame 1106 | `2 → Enter → 1 → Enter → 1 → Enter → 1 → Enter → 1106 → Enter` | No sender; board generates traffic | Forwarded without an MSDU limit | 85.39 Mbps | PASS |
| Filtered frame 1000 | `2 → Enter → 1 → Enter → 1 → Enter → 2 → Enter → 1000 → Enter` | No sender; board generates traffic | Forwarded; about 77 Mbps | 77.33 Mbps | PASS |
| Filtered frame 1001 | `2 → Enter → 1 → Enter → 1 → Enter → 2 → Enter → 1001 → Enter` | No sender; board generates traffic | Dropped by the 1000-byte MSDU limit | 0.00 Mbps | PASS |

**Note:** No sender program is used; the board generates the traffic.

<img src="images/psfp_uc2_msdu.png" alt="Use Case 2, MSDU filter" title="Use Case 2, MSDU filter" width="1080">

#### Use Case 2, single-bucket meter, green

| Case | Console keys | PSFP Test Program | Expected | Measured | Result (PASS/FAIL) |
|---|---|---|---|---|---|
| Unfiltered reference | `2` → Enter → `2` → Enter → `1` → Enter | No sender program; the board generates the traffic | Forwarded without a meter limit | 77.78 Mbps | PASS |
| Metered, green | `2` → Enter → `2` → Enter → `1` → Enter | No sender program; the board generates the traffic | 20 Mbps | 20.27 Mbps | PASS |

**Note:** No sender program is used; the board generates the traffic.

<img src="images/psfp_uc2_single.png" alt="Use Case 2, single-bucket meter, green" title="Use Case 2, single-bucket meter, green" width="1080">

#### Use Case 2, double-bucket meter, PCP 0 and PCP 5

| Case | Console keys | PSFP Test Program | Expected | Measured | Result (PASS/FAIL) |
|---|---|---|---|---|---|
| Unfiltered reference | `2` → Enter → `3` → Enter | No sender program; the board generates the traffic | Forwarded without a meter limit | 77.66 Mbps | PASS |
| Metered, PCP 0 (yellow) | `2` → Enter → `3` → Enter | No sender program; the board generates the traffic | 10 Mbps | 10.12 Mbps | PASS |
| Metered, PCP 5 (green and yellow) | `2` → Enter → `3` → Enter | No sender program; the board generates the traffic | 30 Mbps | 30.39 Mbps | PASS |

**Note:** No sender program is used; the board generates the traffic.

<img src="images/psfp_uc2_double.png" alt="Use Case 2, double-bucket meter" title="Use Case 2, double-bucket meter" width="1080">

## Project Notes

### System-Level Block Diagram

* Use Case 1 sends PC Sender frames through Port 0; Use Case 2 generates CPU / GWCA (Port 2) frames. The Layer-3 Switch Driver configures the Ethernet Switch (ESWM) table and PSFP settings. Matching frames pass through PSFP processing; oversized and red (over-rate) frames are dropped, and passed frames return to the switch and egress through the RMAC PHY on Port 1 to the Port 1 Link Partner. The Host PC selects the use case and PSFP option through the Console / UART.

<img src="images/psfp_high_level_design.png" alt="PSFP system-level block diagram" title="PSFP system-level block diagram" width="1080">

### FSP Modules Used

* See the FSP User Manual for module details.

<div style="margin-left:2em; max-height:300px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Name | Usage | Searchable Keyword |
|-------------|-------|--------------------|
| Ethernet Switch (Layer3 Switch) | Opens and closes the switch; configures layer-3 entries and PSFP settings; clears PSFP error status; creates the CPU/GWCA transmit queue for Use Case 2; checks the Port 1 link. | `r_layer3_switch` |
| Ethernet PHY (RMAC PHY) | Checks the Port 0 PHY link before Use Case 1 shows the PSFP option menu; the HLD depicts the Port 1 physical link. | `r_rmac_phy` |
| SCI_B UART | Receives menu input and sends the banner, menus, start messages, and errors to the console. | `r_sci_b_uart` |
| I/O Port | Applies board pin configuration at warm start. | `r_ioport` |
| Board Support Package | Provides link-polling, descriptor-retry, and send-interval delays. | `r_bsp` |

</div><br>

### Module Configuration Notes

- PSFP application settings are compile-time macros in `src/psfp_config.h`.

**Configuration Properties for the PSFP application** `src/psfp_config.h`

<div style="margin-left:2em; max-height:300px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Macro | Used Value | Description |
|---|---|---|
| `PSFP_CONFIG_ENTRY_MAX_NUM` | `10` | Maximum number of unsecure layer-3 table entries (`unsecure_entry_maximum_num`). |
| `PSFP_CONFIG_SOURCE_PORT` | `0` | Source port of the layer-3 entries (Use Case 1 ingress). |
| `PSFP_CONFIG_DESTINATION_PORT` | `1` | Destination port of the layer-3 entries. |
| `PSFP_CONFIG_CPU_PORT` | `2` | Source port of the layer-3 entries for Use Case 2 (CPU/GWCA). |
| `PSFP_CONFIG_UDP_PORT` | `50000` | UDP source and destination port matched by the entries and used in the frames. |
| `PSFP_CONFIG_ENABLE_MAC_DESTINATION_BYTES` | `44:44:44:00:00:0A` | Destination MAC of the PSFP-enabled stream. |
| `PSFP_CONFIG_DISABLE_MAC_DESTINATION_BYTES` | `44:44:44:00:00:0B` | Destination MAC of the entry with PSFP disabled. |
| `PSFP_CONFIG_IPV4_SOURCE_BYTES` | `192.168.10.4` | IPv4 source address matched by the entries and used in the frames. |
| `PSFP_CONFIG_IPV4_DESTINATION_BYTES` | `192.168.10.1` | IPv4 destination address matched by the entries and used in the frames. |
| `PSFP_CONFIG_FILTER_ID` | `0` | PSFP ID used for the MSDU filter, meter, and error-status clear. |
| `PSFP_CONFIG_MSDU_LIMIT_FRAME_SIZE` | `1000` | User-visible whole-frame limit in bytes, excluding FCS; frames 1001 bytes or larger are dropped. |
| `PSFP_CONFIG_MSDU_MAX_FRAME_SIZE` | Derived | Switch maximum frame-size threshold, derived in source from the user-visible limit. |
| `PSFP_CONFIG_METER_CBS` | `10000` | Committed burst size (`cbs`) of the meter, in bytes. Used by both the single-bucket and double-bucket meters. |
| `PSFP_CONFIG_METER_EBS` | `10000` | Excess burst size (`ebs`) of the double-bucket meter, in bytes. |
| `PSFP_CONFIG_ESWCLK_MHZ` | `250` | ESWM clock used to convert Mbps to the rate register value. |
| `PSFP_CONFIG_RATE_1MHZ` | `1000000` | Hz per MHz, used in the Mbps-to-rate conversion. |
| `PSFP_CONFIG_RATE_BITS_PER_BYTE` | `8.0` | Bits per byte, used in the Mbps-to-rate conversion. |
| `PSFP_CONFIG_RATE_SCALE` | `65536` | Fixed-point scale of the rate register value. |
| `PSFP_CONFIG_BANDWIDTH_GREEN_MBPS` | `20` | Green (CIR) rate of the demonstration meters. |
| `PSFP_CONFIG_BANDWIDTH_YELLOW_MBPS` | `10` | Yellow (EIR) rate of the double-bucket meter. |
| `PSFP_CONFIG_UC2_SOURCE_MAC_BYTES` | `74:90:50:6D:82:01` | Source MAC of the Use Case 2 frames. |
| `PSFP_CONFIG_UC2_PCP` | `0` | PCP of the Use Case 2 frames in the MSDU and single-bucket runs, and in the double-bucket PCP 0 phase. The PCP 5 phase uses `PSFP_CONFIG_UC2_DOUBLE_PCP_PHASE3`. |
| `PSFP_CONFIG_UC2_FRAME_SIZE` | `1007` | Default size in bytes of Use Case 2 meter-test frames; MSDU runs use the whole frame size entered at run time. |
| `PSFP_CONFIG_UC2_MIN_FRAME_SIZE` | `60` | Smallest frame size accepted at the Use Case 2 MSDU frame size prompt. |
| `PSFP_CONFIG_UC2_MAX_FRAME_SIZE` | `1514` | Largest frame size accepted at the Use Case 2 MSDU frame size prompt. |
| `PSFP_CONFIG_UC2_MSDU_STREAM_DURATION_S` | `10` | Duration in seconds of each Use Case 2 MSDU run. |
| `PSFP_CONFIG_UC2_SEND_INTERVAL_US` | `100` | Delay between Use Case 2 frames, in microseconds. |
| `PSFP_CONFIG_UC2_DESCRIPTOR_FMT` | `0` | Descriptor format of the Use Case 2 frame (`info1_tx.fmt`). The example sets `0`, which its configuration comment describes as the Ethernet descriptor on the layer-3 forwarding path. |
| `PSFP_CONFIG_UC2_UNFILTERED_DURATION_S` | `10` | Duration in seconds of the unfiltered stream (`44:44:44:00:00:0B`) at the start of Use Case 2. |
| `PSFP_CONFIG_UC2_SINGLE_FILTERED_DURATION_S` | `10` | Duration in seconds of the single-bucket metered phase in Use Case 2. |
| `PSFP_CONFIG_UC2_DOUBLE_FILTERED_DURATION_S` | `10` | Duration in seconds of the PCP 0 metered phase of the double-bucket meter in Use Case 2. |
| `PSFP_CONFIG_UC2_DOUBLE_PCP_DURATION_S` | `10` | Duration in seconds of the PCP 5 phase of the double-bucket meter in Use Case 2. |
| `PSFP_CONFIG_UC2_DOUBLE_PCP_PHASE3` | `5` | PCP of the last double-bucket phase in Use Case 2, which runs for `PSFP_CONFIG_UC2_DOUBLE_PCP_DURATION_S` seconds. |

</div><br>

**Configuration Properties for "g_layer3_switch0 Ethernet Switch (r_layer3_switch)" instance**
`configuration.xml > Stacks > g_layer3_switch0 Ethernet Switch (r_layer3_switch) > Properties > Settings > Property > Module g_layer3_switch0 Ethernet Switch (r_layer3_switch)`

<div style="margin-left:2em; max-height:300px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Property Path and Identifier | Default Value | Used Value | Description |
|---|---|---|---|
| Port 0 > MAC Address | `00:11:22:33:44:55` | `70:B3:D5:34:00:00` | Port 0 MAC address. |
| Port 1 > MAC Address | `00:11:22:33:44:55` | `70:B3:D5:34:00:01` | Port 1 MAC address. |
| L3 Filter List Length | `10` | 10 | Length of the layer-3 filter list (`l3_filter_list_length`). |
| IPV Queue Depth List | `64` per queue | 64 for each of 8 queues, on Port 0 and Port 1 | Queue depth of each IPV queue. |
</div><br>

**Configuration Properties for "g_rmac_phy0 Ethernet (r_rmac_phy)" and "g_rmac_phy1 Ethernet (r_rmac_phy)" instances**
`configuration.xml > Stacks > g_rmac_phy0 or g_rmac_phy1 Ethernet (r_rmac_phy) > Properties > Settings > Property > Module Ethernet (r_rmac_phy)`

The table shows properties for the two PHY stacks, one per Layer 3 switch port.

<div style="margin-left:2em; max-height:250px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Property Path and Identifier | Default Value | Used Value | Description |
|---|---|---|---|
| General > Channel | `0` | 0 | PHY channel, both instances. |
| PHY LSI address | `g_rmac_phy0`: 0, `g_rmac_phy1`: 1 | `g_rmac_phy0`: 1 and 2, `g_rmac_phy1`: 1 and 2 | Address for each PHY device. |
| Select MII type | RMII | MII | External Ethernet interface mode, both instances. |
| General > MDC Clock Rate | 2500000 Hz (2.5 MHz) | 2500000 Hz (2.5 MHz) | MDIO management clock, both instances. |
</div><br>

### API Usage

* The FSP API sequence is shown in [Application Execution Flow](#application-execution-flow).

* [Ethernet Switch (Layer3 Switch) APIs on FSP User Manual on GitHub](https://renesas.github.io/fsp/group___l_a_y_e_r3___s_w_i_t_c_h.html)
* [Ethernet PHY (RMAC PHY) APIs on FSP User Manual on GitHub](https://renesas.github.io/fsp/group___r_m_a_c.html)
* [SCI_B UART Module APIs on FSP User Manual on GitHub](https://renesas.github.io/fsp/group___s_c_i___b___u_a_r_t.html)
* [I/O Port APIs on FSP User Manual on GitHub](https://renesas.github.io/fsp/group___i_o_p_o_r_t.html)

### Memory Usage

Memory usage varies depending on the target board, compiler, and build configuration.

**Reference Measurements:**

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Compiler | Flash Usage | RAM Usage (Static) |
|:--------:|:-----------:|:-------------------:|
| LLVM 22.1.0 | 33,358 bytes (~32.6 KB) | 21,348 bytes (~20.8 KB) |

</div><br>

**Note:**
* Flash usage is `text + data`; static RAM usage is `data + bss`.
* Static RAM excludes the stack and the heap.
* Debug `llvm-size`: text 33,182 bytes, data 176 bytes, bss 21,172 bytes; hex file 93,954 bytes (HEX).
* Build result: 0 errors, 0 warnings.
* For a full breakdown open the project's `.map` file in `Debug/`, or use the **Memory Usage** view in e² studio.

### Clock Configuration

None.

### Application Execution Flow

<img src="images/psfp_sequence_diagram.png" alt="PSFP application sequence diagram" title="PSFP application execution flow" width="1080">

### Troubleshooting Tips

**Problem: Port 1 link is down.**
- **Cause:** The example waits for the Port 1 link before starting Use Case 2.
- **Fix:** Connect Port 1 to a powered Ethernet interface. If the link does not come up, reset the board.

**Problem: The PC sender cannot start.**
- **Cause:** Scapy or Npcap is missing, or the sender is using the wrong Ethernet interface.
- **Fix:** Install Npcap in WinPcap API-compatible mode, run `run_psfp.bat` to install Scapy, and select the interface connected to Port 0 correctly.

**Problem: Filter reject status remains set.**
- **Cause:** Throttle mode continues to block traffic while the reject status remains set.
- **Fix:** Enter `1` at the clear prompt. Use Case 2 clears the MSDU status automatically.

### Known Limitations

None.

## Special Topics

* Both use cases use the same layer-3 entries and PSFP settings; select the traffic source from the Main menu without rebuilding.
* The MSDU filter limits frame size. The single-bucket and double-bucket meters police rates; see [Introduction](#introduction) for the terms used.
* Use Throttle mode to clear the reject status for the selected MSDU filter or meter. The double-bucket meter uses Normal mode only.

## Conclusion and Next Steps

**Conclusion:**
* The example demonstrates MSDU frame-size filtering and single- and double-bucket rate policing on Port 1.
* Capture Port 1 traffic with Wireshark to compare forwarded traffic with the selected PSFP option.

**Next Steps:**
* In `src/psfp_config.h`, change `PSFP_CONFIG_MSDU_LIMIT_FRAME_SIZE` to move the MSDU limit, rebuild, and send frames just below and just above the new limit to confirm the cut-off.
* In `src/psfp_config.h`, change `PSFP_CONFIG_BANDWIDTH_GREEN_MBPS` and `PSFP_CONFIG_BANDWIDTH_YELLOW_MBPS` to set the single-bucket and double-bucket rates, rebuild, and compare the new Port 1 rates with the settings.
* In `src/psfp_config.h`, change `PSFP_CONFIG_METER_CBS` and `PSFP_CONFIG_METER_EBS` to change the burst allowance of the meters, then compare how bursts of different lengths are forwarded.
* Use Throttle mode and clear the reject status to see how the MSDU filter and the single-bucket meter recover after traffic exceeds the limit.
* Change `PSFP_CONFIG_UC2_DOUBLE_PCP_PHASE3` to send the last double-bucket phase with another PCP and see how the VLAN priority selects the bucket.

## References
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
* [Renesas RA Flexible Software Package](https://www.renesas.com/en/software-tool/ra-flexible-software-package-fsp)
* [Documentation & Downloads Search](https://www.renesas.com/en/support/document-search?page=0)
* [IEEE 802.1Q](https://standards.ieee.org/ieee/802.1Q/6844/) — Bridges and Bridged Networks, including Per-Stream Filtering and Policing (802.1Qci).

## Notice

1. Descriptions of circuits, software and other related information in this document are provided only to illustrate the operation of semiconductor products and application examples. You are fully responsible for the incorporation or any other use of the circuits, software, and information in the design of your product or system. Renesas Electronics disclaims any and all liability for any losses and damages incurred by you or third parties arising from the use of these circuits, software, or information.

2. Renesas Electronics hereby expressly disclaims any warranties against and liability for infringement or any other claims involving patents, copyrights, or other intellectual property rights of third parties, by or arising from the use of Renesas Electronics products or technical information described in this document, including but not limited to, the product data, drawings, charts, programs, algorithms, and application examples.

3. No license, express, implied or otherwise, is granted hereby under any patents, copyrights or other intellectual property rights of Renesas Electronics or others.

4. You shall be responsible for determining what licenses are required from any third parties, and obtaining such licenses for the lawful import, export, manufacture, sales, utilization, distribution or other disposal of any products incorporating Renesas Electronics products, if required.

5. You shall not alter, modify, copy, or reverse engineer any Renesas Electronics product, whether in whole or in part. Renesas Electronics disclaims any and all liability for any losses or damages incurred by you or third parties arising from such alteration, modification, copying or reverse engineering.

6. Renesas Electronics products are classified according to the following two quality grades: "Standard" and "High Quality". The intended applications for each Renesas Electronics product depends on the product's quality grade, as indicated below. "Standard": Computers; office equipment; communications equipment; test and measurement equipment; audio and visual equipment; home electronic appliances; machine tools; personal electronic equipment; industrial robots; etc. "High Quality": Transportation equipment (automobiles, trains, ships, etc.); traffic control (traffic lights); large-scale communication equipment; key financial terminal systems; safety control equipment; etc. Unless expressly designated as a high reliability product or a product for harsh environments in a Renesas Electronics data sheet or other Renesas Electronics document, Renesas Electronics products are not intended or authorized for use in products or systems that may pose a direct threat to human life or bodily injury (artificial life support devices or systems; surgical implantations; etc.), or may cause serious property damage (space system; undersea repeaters; nuclear power control systems; aircraft control systems; key plant systems; military equipment; etc.). Renesas Electronics disclaims any and all liability for any damages or losses incurred by you or any third parties arising from the use of any Renesas Electronics product that is inconsistent with any Renesas Electronics data sheet, user's manual or other Renesas Electronics document.

7. No semiconductor product is absolutely secure. Notwithstanding any security measures or features that may be implemented in Renesas Electronics hardware or software products, Renesas Electronics shall have absolutely no liability arising out of any vulnerability or security breach, including but not limited to any unauthorized access to or use of a Renesas Electronics product or a system that uses a Renesas Electronics product. RENESAS ELECTRONICS DOES NOT WARRANT OR GUARANTEE THAT RENESAS ELECTRONICS PRODUCTS, OR ANY SYSTEMS CREATED USING RENESAS ELECTRONICS PRODUCTS WILL BE INVULNERABLE OR FREE FROM CORRUPTION, ATTACK, VIRUSES, INTERFERENCE, HACKING, DATA LOSS OR THEFT, OR OTHER SECURITY INTRUSION ("Vulnerability Issues"). RENESAS ELECTRONICS DISCLAIMS ANY AND ALL RESPONSIBILITY OR LIABILITY ARISING FROM OR RELATED TO ANY VULNERABILITY ISSUES. FURTHERMORE, TO THE EXTENT PERMITTED BY APPLICABLE LAW, RENESAS ELECTRONICS DISCLAIMS ANY AND ALL WARRANTIES, EXPRESS OR IMPLIED, WITH RESPECT TO THIS DOCUMENT AND ANY RELATED OR ACCOMPANYING SOFTWARE OR HARDWARE, INCLUDING BUT NOT LIMITED TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.

8. When using Renesas Electronics products, refer to the latest product information (data sheets, user's manuals, application notes, "General Notes for Handling and Using Semiconductor Devices" in the reliability handbook, etc.), and ensure that usage conditions are within the ranges specified by Renesas Electronics with respect to maximum ratings, operating power supply voltage range, heat dissipation characteristics, installation, etc. Renesas Electronics disclaims any and all liability for any malfunctions, failure or accident arising out of the use of Renesas Electronics products outside of such specified ranges.

9. Although Renesas Electronics endeavors to improve the quality and reliability of Renesas Electronics products, semiconductor products have specific characteristics, such as the occurrence of failure at a certain rate and malfunctions under certain use conditions. Unless designated as a high reliability product or a product for harsh environments in a Renesas Electronics data sheet or other Renesas Electronics document, Renesas Electronics products are not subject to radiation resistance design. You are responsible for implementing safety measures to guard against the possibility of bodily injury, injury or damage caused by fire, and/or danger to the public in the event of a failure or malfunction of Renesas Electronics products, such as safety design for hardware and software, including but not limited to redundancy, fire control and malfunction prevention, appropriate treatment for aging degradation or any other appropriate measures. Because the evaluation of microcomputer software alone is very difficult and impractical, you are responsible for evaluating the safety of the final products or systems manufactured by you.

10. Please contact a Renesas Electronics sales office for details as to environmental matters such as the environmental compatibility of each Renesas Electronics product. You are responsible for carefully and sufficiently investigating applicable laws and regulations that regulate the inclusion or use of controlled substances, including without limitation, the EU RoHS Directive, and using Renesas Electronics products in compliance with all these applicable laws and regulations. Renesas Electronics disclaims any and all liability for damages or losses occurring as a result of your noncompliance with applicable laws and regulations.

11. Renesas Electronics products and technologies shall not be used for or incorporated into any products or systems whose manufacture, use, or sale is prohibited under any applicable domestic or foreign laws or regulations. You shall comply with any applicable export control laws and regulations promulgated and administered by the governments of any countries asserting jurisdiction over the parties or transactions.

12. It is the responsibility of the buyer or distributor of Renesas Electronics products, or any other party who distributes, disposes of, or otherwise sells or transfers the product to a third party, to notify such third party in advance of the contents and conditions set forth in this document.

13. This document shall not be reprinted, reproduced or duplicated in any form, in whole or in part, without prior written consent of Renesas Electronics.

14. Please contact a Renesas Electronics sales office if you have any questions regarding the information contained in this document or Renesas Electronics products. (Note1) "Renesas Electronics" as used in this document means Renesas Electronics Corporation and also includes its directly or indirectly controlled subsidiaries. (Note2) "Renesas Electronics product(s)" means any product developed or manufactured by or for Renesas Electronics.

(Rev.5.0-1 October 2020)

## Corporate Headquarters

Contact information TOYOSU FORESIA, 3-2-24

Toyosu, Koto-ku, Tokyo 135-0061, Japan

www.renesas.com

## Contact information

For further information on a product, technology, the most up-to-date version of a document, or your nearest sales office, please visit: www.renesas.com/contact/.

## Trademarks

Renesas and the Renesas logo are trademarks of Renesas Electronics Corporation. All trademarks and registered trademarks are the property of their respective owners.

© 2026 Renesas Electronics Corporation. All rights reserved
