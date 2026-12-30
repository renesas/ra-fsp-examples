# Forwarding Example on RA Boards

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
This example demonstrates **frame forwarding** on the RA MCU using the internal Layer 3 Switch (L3 Switch). The CPU sends four frames (A, B, C, D) repeatedly. The L3 Switch classifies each frame with a forwarding table and forwards it to one of four destinations:

* Forward to **Port 0**
* Forward to **Port 1**
* Forward to **both Port 0 and Port 1**
* **Reject** (the frame is not forwarded)

The forwarding table is selected on the serial console after reset, and it can be changed at any time while the example runs:

* **MAC table** (type `m`): the destination MAC address selects the destination port.
* **VLAN table** (type `v`): the VLAN ID selects the destination port.
* **Layer 3 table** (type `l`): the destination IPv4 address of a UDP frame selects the destination port.
* **Layer 3 routing table** (type `r`): the same selection as the Layer 3 table, and the L3 Switch also **routes** the frame with its L2/L3 update feature. It decrements the Time To Live (TTL) and corrects the IPv4 header checksum, writes the next hop to the destination MAC address, writes the MAC address of the output port to the source MAC address, and, on Port 1, changes the VLAN ID of the C-TAG from 10 to 20.

The example prints the forwarding rules of the selected table, and with the `p` key each frame that it sends with its expected destination. It also reads the frame counters of the Ethernet MAC (RMAC) of each port and prints how many frames each port transmitted, so the forwarding result is verified on the serial console. A PC with a packet capture tool such as Wireshark can be connected to the two ports to see the frames on the wire.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects.

### Supported Boards

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| #  | Board | MCU | J-Link OB VCOM | SEGGER_RTT Address | Board-Specific Guide |
|----|-------|-----|----------------|--------------------|----------------------|
| 1  | RA8T2-MCK | R7KA8T2LFECAC | ✅ | N/A | [RA8T2-MCK Guide](forwarding_board_specific_notes.md#ra8t2-mck) |

</div><br>

**Notes:**
- Boards with a checkmark under **J-Link OB VCOM** support serial communication via J-Link Virtual COM Port. Use a serial terminal (e.g., Tera Term) to interact.
- **SEGGER RTT Viewer** is an alternative for boards without J-Link OB VCOM support. The **SEGGER_RTT Address** may be required to locate the RTT buffer in memory.

## Required Resources

### Hardware Requirements

#### Common Hardware
* 1 x RA board.
* 1 x USB cable for programming and debugging (USB cable type varies by board model).

#### Additional Hardware
* Detailed **Additional Hardware** for the supported board is described in the [Board-Specific Guide](#supported-boards).

#### Hardware Connections
* Detailed **Specific Connections** for the supported board are described in the [Board-Specific Guide](#supported-boards).
* Common Connections (after completing board-specific hardware setup):
    * Connect the USB debug port of the board to the host PC using a USB cable.

### Software Requirements
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e2 studio: Version 2026-10.1
* LLVM Embedded Toolchain for ARM: Version 22.1.0
* Terminal Console Application: Tera Term or a similar application
* Packet capture application (optional): Wireshark or a similar application

**Note:** Refer to the [FSP version requirements](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/version_info_table.md) table per IDE to correctly download the needed [FSP release](https://github.com/renesas/fsp/releases).

## Execution Application
1. Import, generate, and build the example project.
2. Before running, make sure all [hardware connections](#hardware-connections) are completed.
3. Download the project to the RA board using the USB debug port.
4. Open a terminal window on the host PC and connect using the J-Link OB VCOM:
    - COM port: Provided by the J-Link on-board debugger
    - Baud rate: 115200 bps
    - Data length: 8 bits
    - Parity: None
    - Stop bit: 1 bit
    - Flow control: None
5. Reset the board. The terminal asks for the forwarding table. Type `m` (MAC table), `v` (VLAN table), `l` (Layer 3 table), or `r` (Layer 3 routing table).
6. The example waits until the Ethernet link of both ports is up (or 5 seconds after the first port is up, if the other port has no cable), adds the three forwarding rules of the selected table, and starts to send frame A, B, C, and D every 100 ms.
7. Check the result on the serial terminal: the `[STAT]` line, printed every 8 cycles (about 3 seconds), shows `OK` for each port. Optionally, capture the frames on the PC (NIC1 and NIC2, see [Capturing the Frames with Wireshark](#capturing-the-frames-with-wireshark)):
    - Port 0 (NIC1) receives frame A and frame D.
    - Port 1 (NIC2) receives frame B and frame D.
    - Frame C is not received on either port.
8. While the example runs, press **ENTER** to pause or resume the transmission, type `m`, `v`, `l`, or `r` to change the forwarding table, or type `p` to show or hide the log of every frame.

### Capturing the Frames with Wireshark

Wireshark shows which frames leave Port 0 and Port 1 of the L3 Switch, so it confirms the result of each forwarding table. This needs a PC with two network adapters (NIC1 and NIC2); a USB Ethernet adapter is enough.

1. Connect Port 0 of the board to NIC1 and Port 1 of the board to NIC2. Make sure that the link of both adapters is up in the operating system.
2. Install and open Wireshark (on Windows, the installer also installs Npcap, which is required for the capture).
3. On the Wireshark start page, select NIC1 and NIC2 together: click the first adapter, then press and hold **Ctrl** and click the second adapter. Click the blue shark fin button (**Start capturing packets**).
4. In the display filter bar, enter the following filter and press **Enter**. It shows only the frames sent by the board (the source MAC address starts with 70:B3:D5:34:00) and hides the other traffic of the PC:

   ```
   eth.src[0:5] == 70:b3:d5:34:00
   ```

5. Add the columns that show the forwarding result. Select a frame, then right-click the field in the **Packet Details** pane and select **Apply as Column**:
    - **Interface name** (`frame.interface_name`): the adapter that received the frame, which tells the output port of the board (NIC1 = Port 0, NIC2 = Port 1).
    - **VLAN ID** (`vlan.id`), **IPv4 destination** (`ip.dst`), and **TTL** (`ip.ttl`).
6. Reset the board, and then select the forwarding table on the serial terminal (step 5 of the procedure above). The frames appear in the packet list, one frame every 100 ms.
7. Compare the packet list with the expected result of the selected table (see [Output of Each Forwarding Table](#output-of-each-forwarding-table)). Select another table on the serial terminal to capture the next case.

**Notes:**
* In the images of this document the adapters are named NIC1 (Port 0) and NIC2 (Port 1). In your Wireshark they have the name of your adapters.
* To show the MAC addresses as numbers, clear **Edit > Preferences > Name Resolution > Resolve MAC addresses**.
* The time of each frame is relative to the first frame (**View > Time Display Format**).
* If the VLAN ID column is empty although the frames have a C-TAG, the network adapter driver removes the VLAN tag before Wireshark sees it. Disable the VLAN stripping (VLAN offload) in the advanced properties of the adapter.

### Execution Output

*Note:* Execution results may vary depending on the supported features and hardware capabilities of each board.

By default the console prints a `[STAT]` line every 8 cycles with the frames counted by each port. Type `p` to also print one line for each frame that is handed to the L3 Switch, with the key of the frame (destination MAC address, VLAN ID, or destination IPv4 address) and the expected destination; the `[STAT]` line is then printed after every cycle. The following image shows the log with every frame enabled:

![Forwarding console output](images/Forwarding_Console_Output.png "Forwarding console output (Tera Term, MAC table, log of every frame enabled)")

The image shows, from top to bottom:
1. The forwarding table selection: type `m`, `v`, `l`, or `r`. In the image, `m` was typed.
2. `Link: Port 0 up, Port 1 up`: the Ethernet link of both ports is up.
3. The forwarding rules of the selected table that were added to the L3 Switch (the MAC table in the image).
4. `[LOG] Log of every frame: ON`: the log of every frame was enabled with `p`.
5. Frame A, B, C, and D of each cycle, each with the destination expected from the rules. In the first cycle of the image, frame A is not shown because it was sent before `p` was typed.
6. The `[STAT]` line after every cycle: each port transmitted the number of frames expected for the completed cycles (2 per cycle), marked `OK`.

The fields of the `[STAT]` line are:

| Field | Description |
|-------|-------------|
| `cycles` | Number of completed cycles (frame A to D) since the table was selected. |
| `expected per port: tx` | Number of frames that each port must have transmitted: 2 per cycle (frame A and D leave Port 0, frame B and D leave Port 1). |
| `Port n tx` | Number of frames transmitted by Port n (counter `MTGFCE` of the RMAC). |
| `Port n rx` | Number of frames received by Port n (counter `MRGFCE` of the RMAC). The example does not process received frames. |
| `OK` / `NG` | `OK` if `tx` equals the expected number, `NG` if it differs. No verdict is printed while the transmission is paused. |
| `(link down)` | The Ethernet link of the port is down, so no verdict is printed for this port. |

### Output of Each Forwarding Table

For each forwarding table, the following images show the output of the serial terminal (Tera Term) and the frames that the board sent, captured with Wireshark on NIC1 (Port 0) and NIC2 (Port 1) as described in [Capturing the Frames with Wireshark](#capturing-the-frames-with-wireshark). In the terminal output, the table was selected after the reset, both links came up, the three rules of the table were added, and the first `[STAT]` line shows `OK` for both ports. Each Wireshark image shows the first 16 frames of the capture (about 1.5 seconds, 4 cycles). The frames of one cycle are sent every 100 ms in the order A, B, C, D: the time between frame B and frame D is 200 ms because frame C, which is rejected, is never sent to a port. The two copies of frame D (one for each port) arrive at nearly the same time.

**MAC table (`m`)**

![Tera Term output of the MAC table](images/Forwarding_TeraTerm_MAC_Table.png "Tera Term output of the MAC table")

![Wireshark capture of the MAC table](images/Forwarding_Wireshark_MAC_Table.png "Wireshark capture of the MAC table")

* Frame A (destination MAC address 44:44:44:00:00:0A) is received only on NIC1 (Port 0).
* Frame B (destination MAC address 44:44:44:00:00:0B) is received only on NIC2 (Port 1).
* Frame D (destination MAC address FF:FF:FF:FF:FF:FF) matches no rule and is received on both ports. Wireshark shows it in gray because it is a broadcast frame.
* Frame C (destination MAC address 44:44:44:00:00:0C) is rejected and does not appear.

**VLAN table (`v`)**

![Tera Term output of the VLAN table](images/Forwarding_TeraTerm_VLAN_Table.png "Tera Term output of the VLAN table")

![Wireshark capture of the VLAN table](images/Forwarding_Wireshark_VLAN_Table.png "Wireshark capture of the VLAN table")

* Frame A (VLAN ID 10) is received only on NIC1 (Port 0).
* Frame B (VLAN ID 20) is received only on NIC2 (Port 1).
* Frame D (VLAN ID 40) matches no rule and is received on both ports.
* Frame C (VLAN ID 30) is rejected and does not appear.

**Layer 3 table (`l`)**

![Tera Term output of the Layer 3 table](images/Forwarding_TeraTerm_Layer3_Table.png "Tera Term output of the Layer 3 table")

![Wireshark capture of the Layer 3 table](images/Forwarding_Wireshark_Layer3_Table.png "Wireshark capture of the Layer 3 table")

* Frame A (destination IPv4 address 192.168.10.1) is received only on NIC1 (Port 0).
* Frame B (destination IPv4 address 192.168.10.2) is received only on NIC2 (Port 1).
* Frame D (destination IPv4 address 255.255.255.255) matches no rule and is received on both ports.
* Frame C (destination IPv4 address 192.168.10.3) is rejected and does not appear.
* The frames are not changed: the TTL is 64 and the destination MAC address is 44:44:44:44:44:44.

**Layer 3 routing table (`r`)**

![Tera Term output of the Layer 3 routing table](images/Forwarding_TeraTerm_Routing_Table.png "Tera Term output of the Layer 3 routing table")

![Wireshark capture of the Layer 3 routing table](images/Forwarding_Wireshark_Routing_Table.png "Wireshark capture of the Layer 3 routing table")

* Frame A (192.168.10.1) is received only on NIC1 (Port 0). The L3 Switch changed the TTL to 63, the destination MAC address to 02:00:00:00:10:01, and the source MAC address to the MAC address of Port 0 (70:B3:D5:34:00:00).
* Frame B (192.168.20.1) is received only on NIC2 (Port 1). The L3 Switch changed the TTL to 63, the destination MAC address to 02:00:00:00:20:01, the source MAC address to the MAC address of Port 1 (70:B3:D5:34:00:01), and the VLAN ID from 10 to 20.
* Frame D (255.255.255.255) matches no rule and is received on both ports without any change (TTL 64, destination MAC address 44:44:44:44:44:44, VLAN ID 10).
* Frame C (192.168.30.1) is rejected and does not appear.

## Project Notes

### System-Level Block Diagram
![Forwarding block diagram](images/Forwarding_Block_Diagram.svg "High Level Block Diagram")


### FSP Modules Used

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Name | Usage | Searchable Keyword |
|-------------|-------|---------------------|
| Layer 3 Switch (r_layer3_switch) | Classifies the frames sent by the CPU with the MAC, VLAN, Layer 3, or Layer 3 routing forwarding table and forwards them to Port 0, Port 1, both ports, or rejects them. The routing table also updates the TTL, the MAC addresses, and the VLAN ID of the frames (L2/L3 update). A TX descriptor queue sends the frames from the CPU port, and an RX descriptor queue (Watch mode) receives the frames of Port 0 and Port 1. | r_layer3_switch |
| Ethernet PHY (r_rmac_phy) | Configures and manages the two external Ethernet PHYs (one per port). | r_rmac_phy |
| SCI UART (r_sci_b_uart) | Drives the serial console (`g_uart_console`) used for printf-based status/log output and for the keyboard input (table selection, ENTER). | r_sci_b_uart |

</div><br>

### Module Configuration Notes
This section describes FSP Configurator properties which are important or different from those selected by default.

---

**Configuration Properties for BSP** `configuration.xml > BSP > Properties > Settings > Property`

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Configuration | Default Value | Used Value | Description |
|---|---|---|---|
| RA Common > Main stack size (bytes) | 0x400 | 0x1000 | Main stack size. The application loop and the console `printf` need more than the default. |
| RA Common > Heap size (bytes) | 0x0 | 0 | Heap size |

</div><br>

---

**Configuration Properties for Layer 3 Switch (g_layer3_switch0, r_layer3_switch)** `configuration.xml > Stacks > g_layer3_switch0 Layer 3 Switch (r_layer3_switch) > Properties > Settings > Property`

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Configuration | Default Value | Used Value | Description |
|---|---|---|---|
| Ports > CPU > Forwarding | None | Port 0, Port 1 | Default destination of the frames sent by the CPU that match no forwarding rule (the `others` row of the tables). Frame D uses this setting. |
| Port 0 > MAC address | 00:11:22:33:44:55 | 70:B3:D5:34:00:00 | MAC address of Port 0. It is the source MAC address of the frames sent by the example, and the source MAC address that the L3 Switch writes to a frame routed to Port 0. |
| Port 1 > MAC address | 00:11:22:33:44:55 | 70:B3:D5:34:00:01 | MAC address of Port 1. The L3 Switch writes it to a frame routed to Port 1. |
| Ports > Port 0 > Forwarding, Port 1 > Forwarding | CPU | CPU | The default. It must include the CPU, so that the frames received by Port 0 and Port 1 are delivered to the CPU in the Watch mode. |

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
| `R_LAYER3_SWITCH_ConfigureTable` | Selects the forwarding table (MAC, VLAN, Layer 3, or Layer 3 routing) and resets the table. It is called again when the table is changed at runtime. In the Watch mode it keeps the VLAN C-TAG of the frames that are forwarded to the CPU. |
| `R_LAYER3_SWITCH_AddTableEntry` | Adds the three forwarding rules of the selected table (to Port 0, to Port 1, and reject). For the Layer 3 routing table the entries of Port 0 and Port 1 also carry an L2/L3 update configuration (`layer3_switch_l3_update_config_t`). |
| `R_LAYER3_SWITCH_CreateDescriptorQueue` | Creates the TX descriptor queue that sends the frames from the CPU port, and (Watch mode) the RX descriptor queue of Port 0 and Port 1 |
| `R_LAYER3_SWITCH_SetDescriptor` | Writes a TX descriptor into the queue — buffer pointer, size, and descriptor format — or an empty RX descriptor with its receive buffer |
| `R_LAYER3_SWITCH_StartDescriptorQueue` | Starts the queue after a descriptor is written. It also resets the queue indexes. Starting the RX queue enables the reception of Port 0 and Port 1 on the CPU. |
| `R_LAYER3_SWITCH_GetDescriptor` | Reads a received frame descriptor from the RX queue (Watch mode) |
| `R_RMAC_PHY_LinkStatusGet` | Polls the link status of each port |
| `R_FSP_VersionGet` | Reads the FSP version printed in the banner |
| `R_BSP_SoftwareDelay` | Blocking delay used for the 100 ms interval between two frames |

</div><br>

The frame counters `MTGFCE` and `MRGFCE` of the RMAC (`R_RMAC0` and `R_RMAC1`) are read directly from the registers, because the driver has no API for them.

### Memory Usage
Memory usage varies depending on the target board, compiler, and build configuration.

**Reference Measurements (RA8T2-MCK):**

| Project | Compiler | Flash Usage | RAM Usage (Static) |
|:---:|:---:|:---:|:---:|
| forwarding_mck_ra8t2_ep | LLVM (RA8T2-MCK) | 34 KB | 14 KB |

**Notes:**
* RAM usage reflects static allocation only. Additional memory is required for stack and heap.
* The values above are provided for reference purposes. Actual memory usage may differ based on project configuration and optimization settings.

**Memory Analysis:** refer to the build output (e.g., .map file) or use the Memory Usage view in e²studio (Renesas Views -> C/C++ -> Memory Usage).

### Clock Configuration
| Clock | Default Value | Source Clock | Divider | Description |
|---|---|---|---|---|
| SCICLK | Disabled | PLL2R | Div/4 | Clock source for the SCI UART console peripheral |
| ESWCLK | Disabled | PLL1P | Div/4 | Clock source for the Ethernet Switch (L3 Switch) core |
| ESWPHYCLK | Disabled | Disabled | Div/4 | Not used. The PHY interface is MII, which does not need this clock. |
| ETHPHYCLK | Disabled | PLL1Q | Div/16 | Clock source for the external Ethernet PHY reference clock (25 MHz). PLL1Q must be set to Div/5. |

**Note:** Do not take the ETHPHYCLK from PLL2Q. In the test setup, the PHY of one RA8T2-MCK board did not answer on the MDIO interface with that setting, and `R_LAYER3_SWITCH_Open` did not return. See the [Troubleshooting Tips](#troubleshooting-tips).

### Application Execution Flow
1. Initialize the UART console for serial terminal output (`uart_console_init`).
2. Read the FSP pack version (`R_FSP_VersionGet`) and print the startup banner and EP description to the serial terminal.
3. Ask for the forwarding table or the Watch mode (`forwarding_example_mode_select`): `m` for the MAC table, `v` for the VLAN table, `l` for the Layer 3 table, `r` for the Layer 3 routing table, `w` for the Watch mode. The question is printed once; press ENTER to print it again.
4. Open the L3 Switch driver (`R_LAYER3_SWITCH_Open`).
5. Create the TX descriptor queue (`forwarding_example_transmit_descriptor_initialize` -> `R_LAYER3_SWITCH_CreateDescriptorQueue`).
6. Poll `R_RMAC_PHY_LinkStatusGet` until the Ethernet link of both ports is established. If only one port is linked, continue 5 seconds after that link is up.
7. Apply the selected table (`forwarding_example_table_apply`):
    * Configure the table and add the three forwarding rules (`forwarding_example_table_configure` -> `R_LAYER3_SWITCH_ConfigureTable`, `R_LAYER3_SWITCH_AddTableEntry`). For the routing table, the entries of Port 0 and Port 1 include the L2/L3 update.
    * Build the four frames of the table (`forwarding_example_send_data_set`).
    * Print the rules and clear the port counters.

   In the Watch mode, step 7 is replaced by `forwarding_example_watch_start`: configure the L3 Switch (`forwarding_example_watch_configure`), create and start the RX descriptor queue (`forwarding_example_reception_descriptor_initialize`), and discard the frames that arrived earlier.
8. Print the startup message and the key instructions.
9. Enter the main loop. In the Watch mode, `forwarding_example_watch_run` polls the RX queue (`forwarding_example_reception_update`), prints the header of each new kind of frame (`forwarding_example_watch_kind_is_new`) and the `[RX]` line every 5 seconds, and returns when `m`, `v`, `l`, or `r` selects a table. Otherwise `forwarding_example_cycle_run` repeats the following steps:
    * Before each frame, check the console without blocking. ENTER pauses or resumes the transmission. `m`, `v`, `l`, or `r` applies another table (step 7) and starts a new cycle, and `w` starts the Watch mode.
    * Copy the frame to the TX buffer, program the TX descriptor, and start the queue (`forwarding_example_transmit_update`). The frame is skipped if the previous one is still being sent.
    * Print `TX <frame> [<key>] -> <expected destination>` if the log of every frame is enabled (`p`).
    * Wait 100 ms (`R_BSP_SoftwareDelay`).
    * After frame D, every 8 cycles (every cycle if the log of every frame is enabled), read the port counters, and print the `[STAT]` line with the `OK` / `NG` verdict of each port.

#### Console Commands

| Input | Action |
|-------|--------|
| `m` / `v` / `l` / `r` (after reset) | Selects the MAC / VLAN / Layer 3 / Layer 3 routing table |
| `w` (after reset) | Starts the Watch mode: the board does not send, and prints the frames received by Port 0 and Port 1 |
| `m` / `v` / `l` / `r` (while running or in the Watch mode) | Changes the forwarding table without a reset, clears the counters, and restarts the cycle |
| `w` (while running) | Stops the transmission and starts the Watch mode |
| ENTER | Pauses or resumes the transmission |
| `p` (while running) | Shows or hides the log line of every frame |

### Troubleshooting Tips
None.

### Known Limitations
None.

## Special Topics

### Forwarding Overview

The L3 Switch has three forwarding tables. A frame sent by the CPU enters the switch through the CPU port (Port 2) and is looked up in the table that is enabled for that port. The result is the set of destination ports. If no rule matches, the CPU port forwarding setting of the L3 Switch stack is used.

```
                                  L3 Switch
 CPU (Port 2) --frame-->  [ MAC / VLAN / Layer 3 table ]  --rule found-----> Port 0 and / or Port 1
                                                          --reject rule----> dropped
                                                          --no rule found--> CPU port forwarding
                                                                             (Port 0 and Port 1)
```

### Forwarding Cases

The example sends the four frames A, B, C, and D in every cycle. Each forwarding table selects the destination port of a frame from a different field of the frame. The following table shows all forwarding cases:

| Console key | Forwarding table | Key used by the L3 Switch | Frame A -> Port 0 | Frame B -> Port 1 | Frame C -> rejected | Frame D -> Port 0 and Port 1 | Frame update |
|---|---|---|---|---|---|---|---|
| `m` | MAC table | Destination MAC address | 44:44:44:00:00:0A | 44:44:44:00:00:0B | 44:44:44:00:00:0C | FF:FF:FF:FF:FF:FF (no rule) | None |
| `v` | VLAN table | VLAN ID of the C-TAG | VLAN ID 10 | VLAN ID 20 | VLAN ID 30 | VLAN ID 40 (no rule) | None |
| `l` | Layer 3 table | Destination IPv4 address (UDP) | 192.168.10.1 | 192.168.10.2 | 192.168.10.3 | 255.255.255.255 (no rule) | None |
| `r` | Layer 3 routing table | Destination IPv4 address (UDP) | 192.168.10.1 | 192.168.20.1 | 192.168.30.1 | 255.255.255.255 (no rule) | A and B: TTL - 1, destination MAC, source MAC = MAC address of the output port. B: VLAN ID 10 -> 20. D: none. |

* Frame D matches no rule, so the CPU port forwarding setting sends it to both ports. It is the "Others" case of every table.
* The `w` key does not select a forwarding table. It starts the Watch mode, which is used with a second board (see the [Board-Specific Guide](#supported-boards)).
* The rules are static. They are added once when the table is selected, and the L3 Switch does not learn MAC addresses.

### Forwarding Rules

The three rules of each table (source port: CPU port). The routing table is described after the Layer 3 table:

**MAC table** (key: destination MAC address)

| Destination MAC address | Destination port |
|---|---|
| 44:44:44:00:00:0A | Port 0 |
| 44:44:44:00:00:0B | Port 1 |
| 44:44:44:00:00:0C | None (reject) |
| Others | Port 0 and Port 1 |

**VLAN table** (key: VLAN ID of the C-TAG)

| VLAN ID | Destination port |
|---|---|
| 10 | Port 0 |
| 20 | Port 1 |
| 30 | None (reject) |
| Others | Port 0 and Port 1 |

**Layer 3 table** (key: destination IPv4 address, UDP, VLAN ID 10)

| Destination IPv4 address | Destination port |
|---|---|
| 192.168.10.1 | Port 0 |
| 192.168.10.2 | Port 1 |
| 192.168.10.3 | None (reject) |
| Others | Port 0 and Port 1 |

**Layer 3 routing table** (key: destination IPv4 address, UDP, VLAN ID 10; one subnet behind each port)

| Destination IPv4 address | Destination port | L2/L3 update applied to the frame |
|---|---|---|
| 192.168.10.1 | Port 0 | TTL - 1 (and IPv4 header checksum corrected), destination MAC = 02:00:00:00:10:01, source MAC = MAC address of Port 0 |
| 192.168.20.1 | Port 1 | TTL - 1 (and IPv4 header checksum corrected), destination MAC = 02:00:00:00:20:01, source MAC = MAC address of Port 1, C-TAG VLAN ID 10 -> 20 |
| 192.168.30.1 | None (reject) | - |
| Others | Port 0 and Port 1 | None. The frame is sent unchanged. |

### L2/L3 Update (Routing)

Each entry of the Layer 3 table can have one L2/L3 update rule per output port (`layer3_switch_l3_update_config_t`, passed with `layer3.p_update_configs` of the table entry). The L3 Switch applies the rule to the frame when it sends it to the port, and which fields it changes is selected with a bitmask (`layer3_switch_l3_update_bitmask_t`):

| Bit | Update |
|---|---|
| `LAYER3_SWITCH_L3_UPDATE_BITMASK_TTL` | Decrements the TTL of an IPv4 frame (the HopLimit of an IPv6 frame) and corrects the IPv4 header checksum. |
| `LAYER3_SWITCH_L3_UPDATE_BITMASK_MAC_DESTINATION` | Writes the MAC address given in the rule (`p_mac_destination_address`) to the destination MAC address. |
| `LAYER3_SWITCH_L3_UPDATE_BITMASK_MAC_SOURCE` | Writes the MAC address of the output port to the source MAC address. |
| `LAYER3_SWITCH_L3_UPDATE_BITMASK_CTAG_ID` / `_PCP` / `_DEI` | Writes the VLAN ID, PCP, or DEI given in the rule (`vlan_c_tag`) to the C-TAG. |
| `LAYER3_SWITCH_L3_UPDATE_BITMASK_STAG_ID` / `_PCP` / `_DEI` | The same for the S-TAG. |

This example uses the TTL, destination MAC, source MAC, and (Port 1 only) C-TAG VLAN ID updates. A frame with a TTL of 0 is not decremented further. A frame that is not an IPv4 or IPv6 frame keeps its L3 header: only its L2 fields are updated.

### Frames Sent by the CPU

Every cycle sends the four frames in the order A, B, C, D, with 100 ms between two frames. All frames are 114 bytes long and have the source MAC address 70:B3:D5:34:00:00.

| Frame | MAC table (destination MAC) | VLAN table (VLAN ID, destination MAC 44:44:44:44:44:44) | Layer 3 table (destination IPv4, VLAN ID 10, MAC 44:44:44:44:44:44) | Layer 3 routing table (destination IPv4, VLAN ID 10, MAC 44:44:44:44:44:44) | Expected destination |
|---|---|---|---|---|---|
| A | 44:44:44:00:00:0A | 10 | 192.168.10.1 | 192.168.10.1 | Port 0 (routed with the routing table) |
| B | 44:44:44:00:00:0B | 20 | 192.168.10.2 | 192.168.20.1 | Port 1 (routed with the routing table) |
| C | 44:44:44:00:00:0C | 30 | 192.168.10.3 | 192.168.30.1 | Rejected |
| D | FF:FF:FF:FF:FF:FF | 40 | 255.255.255.255 | 255.255.255.255 | Port 0 and Port 1 |

* MAC table frame: Ethernet header (the type field holds the length 100) and a 100-byte payload.
* VLAN table frame: Ethernet header with a VLAN C-TAG (TPID 0x8100), the length 96, and a 96-byte payload.
* Layer 3 table and Layer 3 routing table frame: Ethernet header with a VLAN C-TAG (VLAN ID 10), an IPv4 header (source 192.168.10.4, TTL 64, with a valid checksum), a UDP header (source and destination port 50000), and a 68-byte payload.

### TX Descriptor Format

The driver supports two types of TX descriptors, selected with `info1_tx.fmt`:

| `info1_tx.fmt` | Descriptor | Forwarding behavior |
|---|---|---|
| 0 | Ethernet descriptor | The frame is forwarded according to the forwarding rules (MAC / VLAN / Layer 3 / Layer 3 routing table). |
| 1 | Direct descriptor | The frame is forwarded to the destination ports given in the descriptor (`info1_tx.dv`), and the forwarding rules are not used. |

This example uses the forwarding rules, so it sets `info1_tx.fmt = 0`.

### Frame Counters of the Ethernet Ports

The Ethernet MAC (RMAC) of each port has good-frame counters. The example uses them to show where the frames were forwarded:

| Register | Description |
|---|---|
| `MTGFCE` | Transmitted good frame number (E-frames). Incremented when a frame is transmitted without error. |
| `MRGFCE` | Received good frame number (E-frames). Incremented when a frame is received without error. |

Both counters are cleared when they are read, so the example adds every read to a software total. In the test on the RA8T2-MCK, the transmit counter of a port also counted the frames while the link of that port was down.

## Conclusion and Next Steps
* To learn more about the forwarding implementation on Renesas RA MCUs:
    * Review the project source code located in the `src` directory of the project.
    * Refer to the L3 Switch driver documentation in the FSP User Manual for deeper technical insights into forwarding tables and descriptor queue management.
    * Visit renesas.com for additional resources, application notes, and documentation related to RA devices.

## References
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
