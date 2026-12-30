# FRER Example on RA Boards

## Table of Contents
1. [Introduction](#introduction)
    1. [Supported Boards](#supported-boards)
2. [Required Resources](#required-resources)
    1. [Hardware Requirements](#hardware-requirements)
        1. [Common Hardware](#common-hardware)
        2. [Additional Hardware](#additional-hardware)
        3. [Hardware Connections](#hardware-connections)
    2. [Software Requirements](#software-requirements)
3. [Execution Application](#execution-application)
4. [Project Notes](#project-notes)
    1. [System-Level Block Diagram](#system-level-block-diagram)
    2. [FSP Modules Used](#fsp-modules-used)
    3. [Module Configuration Notes](#module-configuration-notes)
    4. [API Usage](#api-usage)
    5. [Memory Usage](#memory-usage)
    6. [Clock Configuration](#clock-configuration)
    7. [Application Execution Flow](#application-execution-flow)
    8. [Troubleshooting Tips](#troubleshooting-tips)
    9. [Known Limitations](#known-limitations)
5. [Special Topics](#special-topics)
6. [Conclusion and Next Steps](#conclusion-and-next-steps)
7. [References](#references)
8. [Notice](#notice)

## Introduction
This example demonstrates IEEE 802.1CB **Frame Replication and Elimination for Reliability (FRER)** on the RA MCU using the internal Layer 3 Switch (L3 Switch). One project runs on two RA boards that are connected back-to-back with **two** Ethernet cables. After reset, the role of each board is selected on the serial console:

* **Sender** (type `s`): Sends one Ethernet frame every 100 ms from the CPU to the L3 Switch. A single forwarding rule makes the switch replicate every frame to Port 0 and Port 1. For each copy, the switch hardware adds an R-TAG that carries the same sequence number, so the two copies travel over two independent paths.

* **Receiver** (type `r`): Receives the frames on Port 0 and Port 1. One forwarding rule per ingress port uses FRER individual recovery, and both rules refer to one shared FRER sequence recovery entry. The copy that arrives first is delivered to the CPU, and the copy that arrives second is discarded by the L3 Switch. The Receiver prints a statistics line once per second, with a result (`OK`, `OK, ONE PATH ONLY`, or `FAIL`). The statistics show that no frame is lost (`gap`) and no duplicate reaches the CPU (`dup`), even if one of the two cables is disconnected.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects.

### Supported Boards

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| #  | Board | MCU | J-Link OB VCOM | SEGGER_RTT Address | Board-Specific Guide |
|----|-------|-----|----------------|--------------------|----------------------|
| 1  | RA8T2-MCK | R7KA8T2LFECAC | ✅ | N/A | [RA8T2-MCK Guide](frer_board_specific_notes.md#ra8t2-mck) |
| 2  | EK-RA8T2 | R7KA8T2LFECAC | ✅ | N/A | [EK-RA8T2 Guide](frer_board_specific_notes.md#ek-ra8t2) |

</div><br>

**Notes:**
- Boards with a checkmark under **J-Link OB VCOM** support serial communication via J-Link Virtual COM Port. Use a serial terminal (e.g., Tera Term) to interact.
- **SEGGER RTT Viewer** is an alternative for boards without J-Link OB VCOM support. The **SEGGER_RTT Address** may be required to locate the RTT buffer in memory.
- The same project and the same binary are used for the Sender and the Receiver; two physical boards are required to run the example.

## Required Resources

### Hardware Requirements

#### Common Hardware
* 2 x RA boards (one for the Sender role, one for the Receiver role).
* 2 x USB cables for programming and debugging (USB cable type varies by board model).
* 2 x Ethernet cables to connect the Sender board to the Receiver board.

#### Additional Hardware
* Detailed **Additional Hardware** for the supported board is described in the [Board-Specific Guide](#supported-boards).

#### Hardware Connections
* Detailed **Specific Connections** for the supported board are described in the [Board-Specific Guide](#supported-boards).
* Common Connections (after completing board-specific hardware setup):
    * Connect the USB debug port of each board to the host PC using a USB cable.

### Software Requirements
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e2 studio: Version 2026-10.1 (26.10.1)
* LLVM Embedded Toolchain for ARM: Version 22.1.0
* Terminal Console Application: Tera Term or a similar application

**Note:** Refer to the [FSP version requirements](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/version_info_table.md) table per IDE to correctly download the needed [FSP release](https://github.com/renesas/fsp/releases).

## Execution Application
1. Import, generate, and build the example project.
2. Before running, make sure all [hardware connections](#hardware-connections) are completed.
3. Download the **same** project to both RA boards using the USB debug port.
4. Open two terminal windows on the host PC — one per board — and connect using the J-Link OB VCOM:
    - COM port: Provided by the J-Link on-board debugger
    - Baud rate: 115200 bps
    - Data length: 8 bits
    - Parity: None
    - Stop bit: 1 bit
    - Flow control: None
5. Reset both boards. Each terminal prints the role menu once (press **ENTER** to print it again). Type `r` on the terminal of the first board (Receiver) and `s` on the terminal of the second board (Sender). Select the Receiver first, so no frame is missed.
6. Wait about 10 seconds. The Receiver prints `[STAT] RESULT: OK` once per second (see [Case 1](#case-1-both-cables-connected)).
7. Disconnect one of the two Ethernet cables. The Receiver keeps receiving every frame through the remaining cable: `gap` stays 0 and the result changes to `OK, ONE PATH ONLY` (see [Case 2](#case-2-port-0-cable-disconnected)). Connect the cable again and the result returns to `OK`. Do the same with the other cable. To check the failover itself, disconnect the cable of the port that currently delivers the frames (the `Port0` / `Port1` counter that is increasing).
8. On the Sender terminal, press **ENTER** at any time to pause or resume the transmission. On the Receiver terminal, press **ENTER** to clear the statistics. On both terminals, press `p` to show or hide one log line for every frame.

### Execution Output

*Note:* Execution results may vary depending on the supported features and hardware capabilities of each board.

Both consoles print one status line per second. The Sender (left terminal in the screenshots) prints a `[TX]` line and the Receiver (right terminal) prints a `[STAT]` line. Each line starts with a result, followed by the counters it is based on. The log line of every frame is hidden by default; press `p` to show it.

#### Case 1: Both cables connected

![FRER console output, both cables connected](images/FRER_Console_Output_Both_Cables.png "Sender (left) and Receiver (right), both cables connected")

* At startup, each board prints `Link: Port 0 up, Port 1 down` (or the reverse). This is normal: the second link comes up a few seconds later, and from the first status line on both links are `up`.
* Receiver: `Application marker found at frame offset 48 (48 = one R-TAG)`. The number 48 is the byte position of the application payload in the received frame: DA (6) + SA (6) + R-TAG (6) + EtherType (2) + IPv4 header (20) + UDP header (8). It shows that the frame carries exactly one R-TAG; with two R-TAGs the position would be 54. The sequence number in this R-TAG is written by the Sender's L3 Switch.
* Sender: `[TX] RESULT: OK | sent=10 skipped=0 | link: Port0 up, Port1 up`. One frame is sent every 100 ms, no frame is skipped, and both links are up, so every frame is replicated to both cables.
* Receiver: `[STAT] RESULT: OK | rx=10 gap=0 dup=0 elim=10 | ...`. Every frame is delivered to the CPU once (`rx` follows `sent`), no sequence number is missing (`gap=0`), no duplicate reaches the CPU (`dup=0`), and the L3 Switch discards the second copy of every frame (`elim` equals `rx`).
* `Port0=0 Port1=10 switch=0` means that the copy received on Port 1 always arrives first in this setup, so the CPU gets every frame through Port 1 and the copy from Port 0 is the one that is discarded. Which port wins depends on the cables and PHYs; both values are correct.

#### Case 2: Port 0 cable disconnected

![FRER console output, Port 0 cable disconnected](images/FRER_Console_Output_Port0_Disconnected.png "Sender (left) and Receiver (right), Port 0 cable disconnected after about 3 seconds")

The Port 0 cable is disconnected after about 3 seconds, while the Sender keeps sending.

* Sender: from `sent=40` on, the result is `OK, ONE PATH ONLY (a link is down)` and the link state is `Port0 down, Port1 up`. Every frame is still sent, but only one copy goes out (through Port 1).
* Receiver: the result changes to `OK, ONE PATH ONLY (no redundant copy)` and the link state to `Port0 down, Port1 up`.
* `rx` keeps increasing by 10 per second (`rx=40` to `rx=100`) together with `sent`, and `gap` stays 0. No frame is lost when one path fails.
* `elim` stops at 35. Only one copy of each frame arrives, so the L3 Switch has nothing to discard. (Before the link went down, 35 second copies had been discarded.)
* After the cable is connected again, both links return to `up`, `elim` increases again, and the result returns to `OK`.

**Note:** In this capture, the frames are delivered through Port 1, so the disconnected Port 0 carried only the redundant copy. When the cable of the delivering port (Port 1 here) is disconnected instead, the delivery moves to the other port: its counter (`Port0`) starts to increase, `switch` increases, and `gap` must stay 0.

#### Result values

| Console | Result | Meaning |
|---------|--------|---------|
| Sender `[TX]` | `OK` | Frames are sent, none is skipped, and both links are up. |
| Sender `[TX]` | `OK, ONE PATH ONLY (a link is down)` | Frames are sent through one port only. |
| Sender `[TX]` | `FAIL (frames skipped)` / `FAIL (no link)` | A frame could not be handed to the L3 Switch, or no link is up. |
| Receiver `[STAT]` | `WAIT (collecting frames)` | Fewer than 10 frames received since the start or since ENTER. |
| Receiver `[STAT]` | `OK` | `gap=0`, `dup=0`, both links up, and `elim` increased during the last second (FRER replication and elimination work on both paths). |
| Receiver `[STAT]` | `OK, ONE PATH ONLY (no redundant copy)` | `gap=0` and `dup=0`, but no second copy arrives (a cable or link is down). Frames are still delivered through the other path. |
| Receiver `[STAT]` | `IDLE (no new frame)` | No frame was received during the last second (Sender paused, or both cables disconnected). |
| Receiver `[STAT]` | `FAIL (frame lost or duplicate delivered, ENTER clears)` | `gap` or `dup` is not 0. The result stays `FAIL` until ENTER clears the statistics. |

**Note:** If both cables are disconnected at the same time, the frames sent in the meantime are lost. When a cable is connected again, `gap` increases by their number and the result is `FAIL`.

The fields of the `[TX]` line are:

| Field | Description |
|-------|-------------|
| `sent` | Number of frames handed to the L3 Switch. |
| `skipped` | Number of frames skipped because the previous frame was still being sent. It must stay 0. |
| `link` | Link state of both ports. |

The fields of the `[STAT]` line are:

| Field | Description |
|-------|-------------|
| `rx` | Number of frames delivered to the CPU. |
| `gap` | Number of sequence numbers that arrived on neither port (frames lost). |
| `dup` | Number of repeated or older sequence numbers that reached the CPU. It must stay 0. |
| `elim` | Number of duplicates discarded by the L3 Switch (sum of the FRER discarded packet counters). |
| `Port0`, `Port1` | Number of frames delivered through Port 0 and Port 1. |
| `switch` | Number of times the delivering port changed. |
| `link` | Link state of both ports. |

## Project Notes

### System-Level Block Diagram
![FRER block diagram](images/FRER_Block_Diagram.svg "High Level Block Diagram")


### FSP Modules Used

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Name | Usage | Searchable Keyword |
|-------------|-------|---------------------|
| Layer 3 Switch (r_layer3_switch) | Sender: replicates the frame from the CPU port to Port 0 and Port 1, generates the sequence number, and adds the R-TAG. Receiver: forwards the frames of both ports to the CPU port with FRER individual and sequence recovery. Both roles create the TX (Sender) or RX (Receiver) descriptor queues. | r_layer3_switch |
| Ethernet PHY (r_rmac_phy) | Configures and manages the two external Ethernet PHYs (one per port). | r_rmac_phy |
| SCI UART (r_sci_b_uart) | Drives the serial console (`g_uart_console`) used for printf-based status/log output and for the keyboard input (role selection, ENTER). | r_sci_b_uart |

</div><br>

### Module Configuration Notes
This section describes FSP Configurator properties which are important or different from those selected by default.

---

**Configuration Properties for BSP** `configuration.xml > BSP > Properties > Settings > Property`

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Configuration | Default Value | Used Value | Description |
|---|---|---|---|
| RA Common > Main stack size (bytes) | 0x400 | 0x1000 | Main stack size. The receiver loop and the console `printf` need more than the default. |
| RA Common > Heap size (bytes) | 0x0 | 0 | Heap size |

</div><br>

---

**Configuration Properties for Layer 3 Switch (g_layer3_switch0, r_layer3_switch)** `configuration.xml > Stacks > g_layer3_switch0 Layer 3 Switch (r_layer3_switch) > Properties > Settings > Property`

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Configuration | Default Value | Used Value | Description |
|---|---|---|---|
| Port 0 > MAC address | 00:11:22:33:44:55 | 70:B3:D5:34:00:00 | Default MAC address of Port 0. The application overwrites it before `R_LAYER3_SWITCH_Open` (70:B3:D5:34:00:10 for the Sender) so the two boards do not use the same MAC address. |
| Port 1 > MAC address | 00:11:22:33:44:55 | 70:B3:D5:34:00:01 | Default MAC address of Port 1. The application overwrites it before `R_LAYER3_SWITCH_Open` (70:B3:D5:34:00:11 for the Sender). |
| Number of Layer 3 routing entries | 10 | 10 | The Receiver uses 2 entries (one per ingress port) and the Sender uses 1 entry. |

</div><br>

---

**Configuration Properties for Ethernet PHY (g_rmac_phy0 and g_rmac_phy1, r_rmac_phy)** `configuration.xml > Stacks > g_rmac_phy0 Ethernet PHY (r_rmac_phy) > Properties > Settings > Property`

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Configuration | Default Value | Used Value | Description |
|---|---|---|---|
| MII Type | RMII | MII | Selects the MII electrical interface between MAC and PHY (both PHY instances). |
| g_rmac_phy1 > Default PHY-LSI port | 0 | 1 | `g_rmac_phy1` is used for Port 1. |
| g_rmac_phy_lsi0 / g_rmac_phy_lsi2 > PHY-LSI address | 0 | 1 | MDIO address of the PHY connected to Port 0. |
| g_rmac_phy_lsi1 / g_rmac_phy_lsi3 > PHY-LSI address | 0 | 2 | MDIO address of the PHY connected to Port 1. |

</div><br>

---

**Configuration Properties for SCI UART (g_uart_console, r_sci_b_uart)** `configuration.xml > Stacks > g_uart_console UART (r_sci_b_uart) > Properties > Settings > Property`

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Configuration | Default Value | Used Value | Description |
|---|---|---|---|
| Name | g_uart0 | g_uart_console | Instance name used by the console library. |
| Channel | 0 | 9 | SCI channel connected to the J-Link OB VCOM. |
| Baud Rate | 115200 | 115200 | Baud rate of the serial console. |
| Callback | NULL | uart_console_callback | Callback of the console library. |

</div><br>

### API Usage
* [Layer 3 Switch (r_layer3_switch) APIs on FSP User Manual on GitHub](https://renesas.github.io/fsp/group___l_a_y_e_r3___s_w_i_t_c_h.html)
* [Ethernet PHY (r_rmac_phy) APIs on FSP User Manual on GitHub](https://renesas.github.io/fsp/group___r_m_a_c.html)

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| API | Usage |
|-----|-------|
| `R_LAYER3_SWITCH_Open` | Opens and initializes the L3 Switch driver |
| `R_LAYER3_SWITCH_ConfigureTable` | Configures the Layer 3 table (ports, filter fields, FRER global settings) |
| `R_LAYER3_SWITCH_AddTableEntry` | Adds the forwarding rule: replication and sequence number generation (Sender), or FRER individual and sequence recovery (Receiver) |
| `R_LAYER3_SWITCH_CreateDescriptorQueue` | Creates the TX queue (Sender) or one RX queue per port (Receiver) |
| `R_LAYER3_SWITCH_SetDescriptor` | Writes a descriptor into the queue — buffer pointer and size |
| `R_LAYER3_SWITCH_StartDescriptorQueue` | Starts the queue after a descriptor is written. It also resets the queue indexes. |
| `R_LAYER3_SWITCH_GetDescriptor` | Reads the next descriptor from the RX queue to retrieve a received frame (Receiver) |
| `R_RMAC_PHY_LinkStatusGet` | Polls the link status of each port |
| `R_FSP_VersionGet` | Reads the FSP version printed in the banner |
| `R_BSP_SoftwareDelay` | Blocking delay used for the Sender's 100 ms send period and the Receiver's 1 ms poll interval |

</div><br>

### Memory Usage
Memory usage varies depending on the target board, compiler, and build configuration.

**Reference Measurements (RA8T2-MCK):**

| Project | Compiler | Flash Usage | RAM Usage (Static) |
|:---:|:---:|:---:|:---:|
| frer_mck_ra8t2_ep | LLVM (RA8T2-MCK) | 32 KB | 23 KB |

**Notes:**
* RAM usage reflects static allocation only. Additional memory is required for stack and heap.
* The values above are provided for reference purposes. Actual memory usage may differ based on project configuration and optimization settings.

**Memory Analysis:** refer to the build output (e.g., .map file) or use the Memory Usage view in e²studio (Renesas Views -> C/C++ -> Memory Usage).

### Clock Configuration
| Clock | Default Value | Source Clock | Divider | Description |
|---|---|---|---|---|
| SCICLK | Disabled | PLL2R | Div/4 | Clock source for the SCI UART console peripheral |
| ESWCLK | Disabled | PLL1P | Div/4 | Clock source for the Ethernet Switch (L3 Switch) core |
| ESWPHYCLK | Disabled | PLL1P | Div/2 | Clock source for the Ethernet PHY interface of the switch. The MII mode used here does not depend on it. |
| ETHPHYCLK | Disabled | PLL2Q | Div/32 | Clock source for the external Ethernet PHY reference clock (800 MHz / 32 = 25 MHz). |

### Application Execution Flow

#### Common Flow
1. Initialize the UART console for serial terminal output (`uart_console_init`).
2. Read the FSP pack version (`R_FSP_VersionGet`) and print the startup banner and EP description to the serial terminal.
3. Ask for the role of the board (`frer_example_role_select`): `s` for Sender, `r` for Receiver. The menu is printed once; ENTER or any other key prints it again.
4. Set the MAC addresses of the two ports for the selected role (`frer_example_mac_address_set`).
5. Open the L3 Switch driver (`R_LAYER3_SWITCH_Open`).

#### Sender Flow
1. Create a TX descriptor queue (`frer_example_transmit_descriptor_initialize` -> `R_LAYER3_SWITCH_CreateDescriptorQueue`).
2. Poll `R_RMAC_PHY_LinkStatusGet` until the Ethernet link of at least one port is established.
3. Configure the L3 table and add the forwarding rule (`frer_example_sender_table_configure`): frames from the CPU port go to Port 0 and Port 1, and a Layer 2/3 update rule for each destination port enables the sequence number generation and adds the R-TAG.
4. Print the startup message and the key instructions.
5. Enter the main loop:
    * Check for the `p` key (show or hide the log line of every frame).
    * Check for a completed line via non-blocking UART read (`uart_console_has_line`); if ENTER was pressed, pause or resume the transmission and print the number of frames sent.
    * Build the next frame (template, application marker `FRER`, and 32-bit frame counter), program the TX descriptor, and start the queue (`frer_example_transmit_update`). The frame is skipped if the previous one is still being sent.
    * If the frame log is enabled, print `TX #n -> Port 0, Port 1`.
    * Wait 100 ms (`R_BSP_SoftwareDelay`). Once per second, print the `[TX]` line with the result (`frer_example_sender_print_status`).

#### Receiver Flow
1. Create one RX descriptor queue per port (`frer_example_reception_descriptor_initialize` -> `R_LAYER3_SWITCH_CreateDescriptorQueue`), pre-loading all but one descriptor as empty RX buffers.
2. Poll `R_RMAC_PHY_LinkStatusGet` until the Ethernet link of at least one port is established.
3. Configure the L3 table and add one forwarding rule per ingress port (`frer_example_receiver_table_configure`). Each rule forwards the frames to the CPU port and has its own FRER individual recovery entry; both entries refer to the same FRER sequence recovery entry.
4. Print the startup message and the key instructions.
5. Enter the main loop:
    * Call `frer_example_reception_update` for each port to poll `R_LAYER3_SWITCH_GetDescriptor` for a completed RX descriptor.
    * For each received frame, read the R-TAG sequence number and the application frame counter and update the statistics (lost frames, duplicates that reached the CPU, delivering port). If the frame log is enabled, print the `RX` line.
    * Check for the `p` key, and for ENTER via non-blocking UART read; if ENTER was pressed, clear the statistics.
    * Wait 1 ms (`R_BSP_SoftwareDelay`). Once per second, add the FRER discarded packet counters to `elim` (`frer_example_discard_count_get`), compute the result, and print the `[STAT]` line with the link state of both ports.
    * Once all pre-loaded RX descriptors have been consumed, the descriptor queue is refreshed (`frer_example_reset_rx_descriptor`) so reception can continue.

#### Console Commands

| Role | Input | Action |
|------|-------|--------|
| Both (after reset) | `s` / `r` | Selects the role Sender / Receiver |
| Both (after reset) | ENTER | Prints the role menu again |
| Sender | ENTER | Pauses or resumes the transmission |
| Receiver | ENTER | Clears the statistics |
| Both (after selecting the role) | `p` | Shows or hides the log line of every frame (`TX #n` / `RX seq=...`) |

### Troubleshooting Tips
* If the Receiver stops after `Waiting for the Ethernet link...`, verify that at least one Ethernet cable is connected between the boards and that the other board is running (it is selected as Sender or Receiver). Both projects block at startup on `R_RMAC_PHY_LinkStatusGet` until one port is linked.
* If no output appears after the role selection and `R_LAYER3_SWITCH_Open` seems not to return, check that ETHPHYCLK is 25 MHz. A PHY that gets no valid reference clock does not answer on MDIO, and the driver then waits in its error handling. If the problem remains, take ETHPHYCLK from PLL1Q (Div/16, with PLL1Q Div/5), which also gives 25 MHz.
* If the board stops with a HardFault right after the role selection, check the main stack size (0x1000). The frame buffer of the Receiver is static, but `printf` and the call tree still need several hundred bytes of stack.
* If the Sender is restarted while the Receiver keeps running, the sequence numbers restart from 0 and the Receiver can report `FAIL`. Press ENTER on the Receiver to clear the statistics, or restart both boards.
* The `[STAT]` line is longer than 80 characters. Widen the terminal window if it wraps, as in the screenshot of [Case 2](#case-2-port-0-cable-disconnected).
* The first frames after a link change can show `switch` increasing quickly; this only means that the copy of the other port arrived first.

### Known Limitations
* The FRER timeout supervision is not used in this example (`timeout_enable = false`).
* The latent error detection of IEEE 802.1CB is not implemented by the hardware. It would have to be implemented in software with the FRER passed and discarded packet counters.

## Special Topics

### FRER Overview (IEEE 802.1CB)

FRER sends the frames of a stream over two or more independent paths at the same time and removes the duplicates at the receiver. A path failure does not interrupt the stream, because the frames still arrive through the remaining path and no re-convergence time is needed.

```
                     Path A  (cable 1)
  Sender ──replicate──────────────────────┐
     │  (R-TAG, sequence number N)        ├──► eliminate duplicates ──► Receiver CPU
     └────────────────────────────────────┘      (keep the first copy of N)
                     Path B  (cable 2)
```

### R-TAG

The R-TAG is a 6-byte tag that follows the source MAC address (and the VLAN tag, if there is one):

```
| DA (6) | SA (6) | R-TAG (6)                           | EtherType (2) | Payload |
                    | 0xF1C1 | Reserved (2) | Sequence number (2) |
```

The L3 Switch generates the 16-bit sequence number and adds the R-TAG in hardware, and it reads the number at the receiver. The application only reads it from byte 16 and 17 of the received frame.

### Mapping of the FRER functions to the L3 Switch

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| FRER function | Where | L3 Switch resource used by this example |
|---|---|---|
| Replication | Sender | Layer 3 forwarding rule with two destination ports (`destination_ports` = Port 0 and Port 1) and one Layer 2/3 update rule per port |
| Sequence number generation | Sender | `sequence_number_generation_enable` (registers `FWSEQNGCi`, `FWSEQNGMi`) |
| R-TAG insertion | Sender | Layer 2/3 update, `r_tag_update_mode` = `LAYER3_SWITCH_FORWARDING_R_TAG_ALWAYS_ADD` |
| Stream identification | Receiver | Layer 3 forwarding rule (destination MAC, source MAC, IPv4 addresses, UDP ports) |
| Individual recovery | Receiver | One FRER table entry per ingress port (`individual_recovery`) |
| Sequence recovery (elimination) | Receiver | One shared FRER table entry (`p_sequence_recovery`, registers `FWFTL0`, `FWFTL1`) |
| Discarded frame counter | Receiver | `FWFRDPCNi` (read to clear), added up as `elim` |

</div><br>

### Duplicate Detection Algorithms

| Algorithm | History length | Description |
|---|---|---|
| Match | 0 | A frame is a duplicate if its sequence number equals the previous one. Simple, but a copy that arrives after a newer frame is not detected. |
| Vector | 1 to 15 | A window of (history length + 1) sequence numbers is kept. A frame is accepted if its sequence number was not accepted before. |

This example uses the match algorithm, which is sufficient for two cables with the same delay. To use the vector algorithm, set `sequence_history_length` to `FRER_EXAMPLE_HISTORY_LENGTH_VECTOR` (7, window of 8) in `frer_example_entry()`.

## Conclusion and Next Steps
* To learn more about the FRER implementation on Renesas RA MCUs:
    * Review the project source code located in the `src` directory of the project.
    * Refer to the L3 Switch driver documentation in the FSP User Manual for deeper technical insights into descriptor queue management and the FRER table.
    * Visit renesas.com for additional resources, application notes, and documentation related to RA devices.

## References
* [IEEE 802.1CB Frame Replication and Elimination for Reliability](https://1.ieee802.org/tsn/802-1cb/)
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
* [Renesas Flexible Software Package (FSP) User's Manual](https://www.renesas.com/en/software-tool/ra-flexible-software-package-fsp)
* [Renesas RA8T2 Group User's Manual: Hardware](https://www.renesas.com/en/document/mah/ra8t2-group-users-manual-hardware)
* [Documentation & Downloads Search](https://www.renesas.com/en/support/document-search?page=0)
* [FSP Known Issues](https://github.com/renesas/fsp/issues)

## Notice

1. Descriptions of circuits, software and other related
information in this document are provided only to illustrate the
operation of semiconductor products and application examples. You are
fully responsible for the incorporation or any other use of the
circuits, software, and information in the design of your product or
system. Renesas Electronics disclaims any and all liability for any
losses and damages incurred by you or third parties arising from the use
of these circuits, software, or information.

2. Renesas Electronics
hereby expressly disclaims any warranties against and liability for
infringement or any other claims involving patents, copyrights, or other
intellectual property rights of third parties, by or arising from the
use of Renesas Electronics products or technical information described
in this document, including but not limited to, the product data,
drawings, charts, programs, algorithms, and application examples.

3. No license, express, implied or otherwise, is granted hereby under any
patents, copyrights or other intellectual property rights of Renesas
Electronics or others.

4. You shall be responsible for determining what
licenses are required from any third parties, and obtaining such
licenses for the lawful import, export, manufacture, sales, utilization,
distribution or other disposal of any products incorporating Renesas
Electronics products, if required.

5. You shall not alter, modify, copy,
or reverse engineer any Renesas Electronics product, whether in whole or
in part. Renesas Electronics disclaims any and all liability for any
losses or damages incurred by you or third parties arising from such
alteration, modification, copying or reverse engineering.

6. Renesas Electronics products are classified according to the following two
quality grades: "Standard" and "High Quality". The intended applications
for each Renesas Electronics product depends on the product's quality
grade, as indicated below. "Standard": Computers; office equipment;
communications equipment; test and measurement equipment; audio and
visual equipment; home electronic appliances; machine tools; personal
electronic equipment; industrial robots; etc. "High Quality":
Transportation equipment (automobiles, trains, ships, etc.); traffic
control (traffic lights); large-scale communication equipment; key
financial terminal systems; safety control equipment; etc. Unless
expressly designated as a high reliability product or a product for
harsh environments in a Renesas Electronics data sheet or other Renesas
Electronics document, Renesas Electronics products are not intended or
authorized for use in products or systems that may pose a direct threat
to human life or bodily injury (artificial life support devices or
systems; surgical implantations; etc.), or may cause serious property
damage (space system; undersea repeaters; nuclear power control systems;
aircraft control systems; key plant systems; military equipment; etc.).
Renesas Electronics disclaims any and all liability for any damages or
losses incurred by you or any third parties arising from the use of any
Renesas Electronics product that is inconsistent with any Renesas
Electronics data sheet, user's manual or other Renesas Electronics
document.

7. No semiconductor product is absolutely secure. Notwithstanding any security measures or features that may be implemented in Renesas Electronics hardware or software products, Renesas Electronics shall have absolutely no liability arising out of
any vulnerability or security breach, including but not limited to any unauthorized access to or use of a Renesas Electronics product or a system that uses a Renesas Electronics product. RENESAS ELECTRONICS DOES NOT WARRANT OR GUARANTEE THAT RENESAS ELECTRONICS PRODUCTS, OR ANY
SYSTEMS CREATED USING RENESAS ELECTRONICS PRODUCTS WILL BE INVULNERABLE OR FREE FROM CORRUPTION, ATTACK, VIRUSES, INTERFERENCE, HACKING, DATA LOSS OR THEFT, OR OTHER SECURITY INTRUSION ("Vulnerability Issues"). RENESAS ELECTRONICS DISCLAIMS ANY AND ALL RESPONSIBILITY OR LIABILITY
ARISING FROM OR RELATED TO ANY VULNERABILITY ISSUES. FURTHERMORE, TO THE EXTENT PERMITTED BY APPLICABLE LAW, RENESAS ELECTRONICS DISCLAIMS ANY AND ALL WARRANTIES, EXPRESS OR IMPLIED, WITH RESPECT TO THIS DOCUMENT
AND ANY RELATED OR ACCOMPANYING SOFTWARE OR HARDWARE, INCLUDING BUT NOT LIMITED TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.

8. When using Renesas Electronics products, refer to the latest product information (data sheets, user's manuals, application notes, "General Notes for Handling and Using Semiconductor Devices" in
the reliability handbook, etc.), and ensure that usage conditions are within the ranges specified by Renesas Electronics with respect to
maximum ratings, operating power supply voltage range, heat dissipation characteristics, installation, etc. Renesas Electronics disclaims any
and all liability for any malfunctions, failure or accident arising out of the use of Renesas Electronics products outside of such specified
ranges.

9. Although Renesas Electronics endeavors to improve the quality and reliability of Renesas Electronics products, semiconductor products
have specific characteristics, such as the occurrence of failure at a certain rate and malfunctions under certain use conditions. Unless
designated as a high reliability product or a product for harsh environments in a Renesas Electronics data sheet or other Renesas
Electronics document, Renesas Electronics products are not subject to radiation resistance design. You are responsible for implementing safety
measures to guard against the possibility of bodily injury, injury or damage caused by fire, and/or danger to the public in the event of a
failure or malfunction of Renesas Electronics products, such as safety design for hardware and software, including but not limited to
redundancy, fire control and malfunction prevention, appropriate treatment for aging degradation or any other appropriate measures.
Because the evaluation of microcomputer software alone is very difficult and impractical, you are responsible for evaluating the safety of the
final products or systems manufactured by you.

10. Please contact a
Renesas Electronics sales office for details as to environmental matters such as the environmental compatibility of each Renesas Electronics
product. You are responsible for carefully and sufficiently investigating applicable laws and regulations that regulate the
inclusion or use of controlled substances, including without limitation, the EU RoHS Directive, and using Renesas Electronics products in
compliance with all these applicable laws and regulations. Renesas Electronics disclaims any and all liability for damages or losses
occurring as a result of your noncompliance with applicable laws and regulations.

11. Renesas Electronics products and technologies shall not be used for or incorporated into any products or systems whose
manufacture, use, or sale is prohibited under any applicable domestic or foreign laws or regulations. You shall comply with any applicable export
control laws and regulations promulgated and administered by the governments of any countries asserting jurisdiction over the parties or
transactions.

12. It is the responsibility of the buyer or distributor of Renesas Electronics products, or any other party who distributes,
disposes of, or otherwise sells or transfers the product to a third party, to notify such third party in advance of the contents and
conditions set forth in this document.

13. This document shall not be
reprinted, reproduced or duplicated in any form, in whole or in part, without prior written consent of Renesas Electronics.

14. Please contact a Renesas Electronics sales office if you have any questions regarding the information contained in this document or Renesas Electronics
products. (Note1) "Renesas Electronics" as used in this document means Renesas Electronics Corporation and also includes its directly or
indirectly controlled subsidiaries. (Note2) "Renesas Electronics product(s)" means any product developed or manufactured by or for
Renesas Electronics.

                                                                                   (Rev.5.0-1 October 2020)
## Corporate Headquarters

Contact information TOYOSU FORESIA, 3-2-24

Toyosu, Koto-ku, Tokyo 135-0061, Japan

www.renesas.com

## Contact information

For further information on a product, technology, the most up-to-date version of a
document, or your nearest sales office, please visit:
www.renesas.com/contact/.

## Trademarks
Renesas and the Renesas logo are trademarks of Renesas Electronics Corporation. All trademarks and
registered trademarks are the property of their respective owners.

							© 2026 Renesas Electronics Corporation. All rights reserved
