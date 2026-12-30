# Credit-Based Shaper (CBS) Example on RA Boards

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
    2. [Execution Output](#execution-output)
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

This single-board example demonstrates IEEE 802.1Qav Credit-Based Shaping (CBS) on the Ethernet
switch. CBS regulates outgoing traffic using credits to limit each configured queue's bandwidth.

A **traffic class** is a group of frames. An internal priority value (IPV) identifies a switch
queue. For external frames, the switch looks up the destination media access control (MAC)
address and assigns IPV0 or IPV1. For CPU-generated frames, the transmit descriptor also
specifies the class IPV. The gateway controller (GWCA) connects the CPU to the switch as internal
Port 2. A physical layer device (PHY) provides an external Ethernet link.

The serial console (UART) selects a traffic source. Both cases shape outgoing traffic on Port 1.
In **Use Case 1 — port-to-port**, `cbs_example_win.py` sends frames into Port 0. In
**Use Case 2 — CPU-generated**, the microcontroller (MCU) sends frames through the internal
CPU/GWCA Port 2 switch interface.

### Supported Boards

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| # | Board | MCU | Board-Specific Guide |
|---|-------|-----|----------------------|
| 1 | MCK-RA8T2 | R7KA8T2LFECAC | [MCK-RA8T2 Guide](cbs_board_specific_notes.md#ra8t2-mck) |
| 2 | EK-RA8T2 | R7KA8T2LFECAC | [EK-RA8T2 Guide](cbs_board_specific_notes.md#ek-ra8t2) |

</div><br>

## Required Resources

### Hardware Requirements

#### Required Boards
* 1 × Supported RA board (see [Supported Boards](#supported-boards)).

#### Additional Hardware
* 1 × USB cable for programming and debugging.
* 1 × Ethernet cable from Port 1 to a powered link partner or capture PC, for both use cases.
* Additionally, Use Case 1 needs 1 × Ethernet cable from Port 0 to a PC with
  [Npcap](https://npcap.com/). If that PC also captures Port 1 traffic, it needs a second Ethernet interface.

#### Hardware Connections

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Use Case | Input | CBS-shaped egress | Destination MACs |
|---|---|---|---|
| 1 (runtime-selected) | External source on Port 0 | Port 1 | `44:44:44:00:00:0A` (IPV0), `44:44:44:00:00:0B` (IPV1) |
| 2 (runtime-selected) | CPU/GWCA Port 2 generated frames | Port 1 | `44:44:44:00:00:0A` (IPV0), `44:44:44:00:00:0B` (IPV1) |

</div><br>

* Connect USB and Ethernet cables as listed above. Port 0 can be connected after Use Case 1 starts.

### Hardware Configuration
* See [Switch Settings](cbs_board_specific_notes.md) in the board guide.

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
3. Open a serial terminal application (e.g. Tera Term) on the host PC and connect to the COM port provided by the board's UART console. The configuration parameters of the serial port are as follows:

   * Baud rate: 115200 bit/s
   * Data: 8 bit
   * Parity: none
   * Stop bits: 1 bit
   * Flow control: none

   Then reset the board.
4. Set the terminal transmit newline to CR only or LF only. Enter `1` for port-to-port or `2`
   for CPU-generated traffic, then press Enter. The console prints the selected configuration and
   waits for the Port 1 link before starting.
5. For Use Case 1, start the sender using
   [Setting Up the Python Environment for Use Case 1](#setting-up-the-python-environment-for-use-case-1).
6. Capture and check the output using [Execution Output](#execution-output).
7. To change use case while active, enter the other digit and press Enter; the active digit leaves
   it unchanged. Changing use case briefly interrupts Port 1 traffic while the switch closes and
   reopens.

### Setting Up the Python Environment for Use Case 1

* The sender uses 1514-byte Ethernet frames (14-byte header plus 1500-byte payload, excluding FCS)
  to exercise near-full frames. It targets 15 Mbit/s for A and 45 Mbit/s for B, above the
  respective 10 and 30 Mbit/s shaping limits.
* Raw frame injection on Windows requires [Npcap](https://npcap.com/).

1. Install Python from https://www.python.org/downloads/

2. Install [Npcap](https://npcap.com/) (select WinPcap API-compatible mode during installation).

3. Open a terminal in the folder containing `cbs_example_win.py` and `run_cbs.bat`.

4. Rename `run_cbs.txt` to `run_cbs.bat`.

5. Run `run_cbs.bat`; it creates a virtual environment, installs Scapy and starts the sender.

6. Select the PC network interface connected to Port 0. Enter the displayed interface number and
   press Enter.

7. Select the traffic to send. Enter a traffic menu number and press Enter. Each selection runs for
   10 seconds, prints its statistics, and returns to the menu.

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Menu input | Traffic | Destination MAC | IPV queue |
|---|---|---|---|
| `0` | Traffic A | `44:44:44:00:00:0A` | IPV0 |
| `1` | Traffic B | `44:44:44:00:00:0B` | IPV1 |
| `2` | Traffic A and B, interleaved | Both | IPV0 and IPV1 |
| `q` | Exit | — | — |

</div><br>

* `INPUT STATISTICS` and `CBS VERIFICATION` report the PC input, not measured Port 1 output.

### Execution Output

* Connect the capture interface to Port 1. Start a Wireshark capture on that interface before
  starting traffic. For Use Case 1, select the separate Port 0 interface in the sender and start a
  10-second run; for Use Case 2, start capture before selecting `2` on the UART menu. Open
  **Statistics → I/O Graph** and set **Interval** to **1 sec**.
* Add one graph line per class. Name them `Traffic A` and `Traffic B`, set their display filters to
  `eth.dst == 44:44:44:00:00:0a` and `eth.dst == 44:44:44:00:00:0b`, give each a distinct color,
  and leave Y Axis on **Bits**.
* Expect `Traffic A` to level off near 10 Mbit per interval and `Traffic B` near 30 Mbit per
  interval, on a 100 Mbps Port 1 link. The 10% and 30% limits are relative to the Port 1 link rate.
  For Use Case 1, send above each class limit to make shaping visible.
* One-second graphs show averaged traffic, not instantaneous credit or per-frame latency.

<img src="images/cbs_ep_info.png" alt="CBS EP information" title="CBS EP information" width="1080">

**Use Case 1: port-to-port**

* Expected console output: Port 0 source, Port 1 destination, and the configured MAC-to-IPV
  mapping and bandwidths.

<img src="images/usecase1_p2p.png" alt="CBS Use Case 1 UART output" title="CBS Use Case 1 external traffic" width="1080">

<img src="images/cbs_sender_a.png" alt="CBS Use Case 1 sender, Traffic A only" title="CBS Use Case 1 sender, Traffic A only" width="1080">
<img src="images/cbs_sender_b.png" alt="CBS Use Case 1 sender, Traffic B only" title="CBS Use Case 1 sender, Traffic B only" width="1080">
<img src="images/cbs_sender_ab.png" alt="CBS Use Case 1 sender, Traffic A and B" title="CBS Use Case 1 sender, Traffic A and B" width="1080">


| Case | Console keys | Sender keys | Expected (approximately) | Measured | Result |
|---|---|---|---|---|---|
| A only (UC1, sender menu 0) | `1`, Enter | Select the displayed Port 0 interface number, Enter; `0`, Enter | A: 10 Mbit/s | A: 9.898 Mbit/s | PASS |
| B only (UC1, sender menu 1) | `1`, Enter | Select the displayed Port 0 interface number, Enter; `1`, Enter | B: 30 Mbit/s | B: 29.751 Mbit/s | PASS |
| A + B (UC1, sender menu 2) | `1`, Enter | Select the displayed Port 0 interface number, Enter; `2`, Enter | A: 10 Mbit/s; B: 30 Mbit/s | A: 9.864 Mbit/s; B: 29.593 Mbit/s | PASS |

* In the sender, choose the displayed network interface connected to Port 0 before selecting a traffic menu number.

<img src="images/wireshark_result_p2p.png" alt="CBS Use Case 1 wire capture" title="CBS Use Case 1 Port 1 wire capture" width="1080">

* For menu 0, expect A near 10 Mbit/s and no B; for menu 1, expect B near 30 Mbit/s and no A; for menu 2, expect both levels. These expectations assume offered traffic exceeds the corresponding limit.

**Use Case 2: CPU-generated traffic**

* Expected console output: CPU/GWCA Port 2 source and Port 1 destination; transmission starts after
  the link is up.

<img src="images/usecase2_c2p.png" alt="CBS Use Case 2 UART output" title="CBS Use Case 2 CPU-generated traffic" width="1080">

| Case | Console keys | Sender keys | Expected () | Measured | Result |
|---|---|---|---|---|---|
| Traffic A (UC2, board-generated) | `2`, Enter | None (board-generated) | A: 10 Mbit/s | A: 9.952 Mbit/s | PASS |
| Traffic B (UC2, board-generated) | `2`, Enter | None (board-generated) | B: 30 Mbit/s | B: 29.859 Mbit/s | PASS |

* No sender program or Port 0 interface selection is used for Use Case 2.

<img src="images/wireshark_result_c2p.png" alt="CBS Use Case 2 wire capture" title="CBS Use Case 2 Port 1 wire capture" width="1080">

* Expected Wireshark result: both traffic classes follow the expected levels above.

## Project Notes

### System-Level Block Diagram

* Port 1 is the CBS-shaped egress.

<img src="images/cbs_high_level_design.png" alt="CBS system-level block diagram" title="CBS system-level block diagram" width="1080">

### FSP Modules Used

* See the FSP User Manual for module details.

<div style="margin-left:2em; max-height:300px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Name | Usage | Searchable Keyword |
|-------------|-------|--------------------|
| Ethernet Switch (Layer3 Switch) | Opens, configures, and closes the switch for profile changes; when Use Case 2 is selected, creates, fills, and starts the CPU/GWCA TX descriptor queue. | `r_layer3_switch` |
| Ethernet PHY (RMAC PHY) | Waits for the common Port 1 egress link through `linkStatusGet()`. The external Port 0 sender link is not a startup prerequisite for Use Case 1. | `r_rmac_phy` |
| SCI_B UART | Receives the initial and runtime use-case selections and retargets `printf` to the UART console for the EP banner, CBS configuration, start messages, and errors. | `r_sci_b_uart` |
| Data Transfer Controller | Transfers UART console TX and RX data for the SCI_B UART instance. | `r_dtc` |
| I/O Port | Board pin configuration at warm start. | `r_ioport` |
| Board Support Package | Provides link/idle and descriptor-retry delays. | `r_bsp` |

</div><br>

### Module Configuration Notes

* CBS settings are applied to copies of the generated configuration before switch open; do not
  hand-edit generated FSP files.
* `cbs_prepare_switch_config()` configures forwarding and Port 1 queues;
  `cbs_configure_mac_table()` enables destination-MAC lookup and adds the class entries.

**Configuration Properties for the CBS application** `src/cbs_config.h`
The UART menu selects the source profile at runtime; the following macros are compile-time settings.

<div style="margin-left:2em; max-height:300px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Macro | Used Value | Description |
|---|---|---|
| `CBS_SHAPING_ENABLE` | `1` | Uses each class's configured bandwidth; `0` programs 100% for both classes. |
| `CBS_EXTERNAL_SOURCE_PORT` | `0` | Ingress port when Use Case 1 is selected. |
| `CBS_DESTINATION_PORT` | `1` | Port whose copied CBS configuration is changed before switch open. |
| `CBS_CPU_PORT` | `2` | Internal CPU/GWCA source port when Use Case 2 is selected. |
| `CBS_CLASS_COUNT` | `2` | Configures IPV0 and IPV1. |
| `CBS_IPV_QUEUE_DEPTH` | `5` | Runtime queue depth for the configured Port 1 IPV queues. |
| `CBS_IPV0_BANDWIDTH_PERCENT` | `10` | CBS bandwidth for IPV0. |
| `CBS_IPV1_BANDWIDTH_PERCENT` | `30` | CBS bandwidth for IPV1. |
| `CBS_LINK_POLL_DELAY_MS` | `1` | PHY link-down polling delay. |
| `CBS_TX_FRAME_SIZE` | `1514` bytes | Near-full frame size used when Use Case 2 is selected. |
| `CBS_TX_ETHERTYPE` | `0x88B5` | EtherType of the frames generated when Use Case 2 is selected. |
| `CBS_TX_SOURCE_MAC` | `70:B3:D5:34:00:01` | Source MAC of the frames generated when Use Case 2 is selected. |
| `CBS_TX_RETRY_DELAY_US` | `1` | Busy descriptor-queue retry delay when Use Case 2 is selected. |

</div><br>

**CBS traffic-class map** `src/cbs_config.c`

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Class | IPV queue | Shaped bandwidth | Destination MAC | Use Case 2 frame value when selected |
|---|---:|---:|---|---:|
| IPV0 | 0 | 10% | `44:44:44:00:00:0A` | `0` in the first payload byte |
| IPV1 | 1 | 30% | `44:44:44:00:00:0B` | `1` in the first payload byte |

</div><br>

**Configuration Properties for "g_layer3_switch0 Ethernet Switch (r_layer3_switch)" instance**
`configuration.xml > Stacks > g_layer3_switch0 Ethernet Switch (r_layer3_switch) > Properties > Settings > Property > Module g_layer3_switch0 Ethernet Switch (r_layer3_switch)`

<div style="margin-left:2em; max-height:250px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Property Path and Identifier | Default Value | Used Value | Description |
|---|---|---|---|
| General > CBS Support | Disable | Enable | The generated configuration provides one CBS configuration block for each external port. |
| Port 0 > MAC Address | `00:11:22:33:44:55` | `70:B3:D5:34:00:00` | Set MAC address for Port 0. |
| Port 1 > MAC Address | `00:11:22:33:44:55` | `70:B3:D5:34:00:01` | Set MAC address for Port 1. |
| Port 0/1 > Forwarding to CPU | Disable | Enable | Generated baseline forwards external-port ingress to the CPU port; the application also adds Port 1 as a forwarding target for the selected source. |
| Port 0/1 > CBS Bandwidth List (IPV0-IPV7) | `0, 0, 0, 0, 0, 0, 0, 0` | `0, 0, 0, 0, 0, 0, 0, 0` | CBS starts disabled in the generated configuration. The application changes only Port 1 IPV0 and IPV1 at runtime. |
| Port 0/1 > IPV Queue Depth List (IPV0-IPV7) | `64, 64, 64, 64, 64, 64, 64, 64` | `64, 64, 64, 64, 64, 64, 64, 64` | The application changes only Port 1 IPV0 and IPV1 to `CBS_IPV_QUEUE_DEPTH` at runtime. |

</div><br>

**Configuration Properties for "g_rmac_phy0" and "g_rmac_phy1" RMAC PHY (`r_rmac_phy`) instances**
`configuration.xml > Stacks > g_rmac_phy0 or g_rmac_phy1 RMAC PHY (r_rmac_phy) > Properties > Settings > Property > Module RMAC PHY (r_rmac_phy)`


<div style="margin-left:2em; max-height:250px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Property Path and Identifier | Default Value | Used Value | Description |
|---|---|---|---|
| General > MDC Clock Rate | `2500000` Hz | `2500000` Hz | MDIO management clock used by both external PHY instances. |
| General > PHY LSI Address List | `0` | Address `1`, Address `2` | Each RMAC PHY instance selects address `1` by default and retains address `2` as the alternate LSI entry. |
| Ethernet > MII Type | RMII | MII | External Ethernet interface mode used by both PHY instances. |

</div><br>

### API Usage

* The FSP API sequence is shown in [Application Execution Flow](#application-execution-flow).

* [Ethernet Switch (Layer3 Switch) APIs on FSP User Manual on GitHub](https://renesas.github.io/fsp/group___l_a_y_e_r3___s_w_i_t_c_h.html)
* [Ethernet PHY (RMAC PHY) APIs in the FSP User Manual](https://renesas.github.io/fsp/group___r_m_a_c___p_h_y.html)
* [SCI_B UART Module APIs on FSP User Manual on GitHub](https://renesas.github.io/fsp/group___s_c_i___b___u_a_r_t.html)
* [I/O Port APIs on FSP User Manual on GitHub](https://renesas.github.io/fsp/group___i_o_p_o_r_t.html)

### Memory Usage

* Debug build; flash is `text + data`, static RAM is `data + bss`.

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Compiler | Flash Usage | RAM Usage (Static) |
|:--------:|:-----------:|:-------------------:|
| LLVM 22.1.0 | 30,286 bytes (~29.6 KB) | 8,272 bytes (~8.1 KB) |

</div><br>

* For a breakdown, open the project's `.map` file in `Debug/` or the **Memory Usage** view in e² studio.

### Clock Configuration

* No special clock adjustments are needed; the application uses generated board clocks and BSP delays.

### Application Execution Flow

* The sequence diagram follows `hal_entry()` through setup, link polling and the selected traffic flow.

<img src="images/cbs_sequence_diagram.png" alt="CBS application sequence diagram" title="CBS application execution flow" width="1080">

### Troubleshooting Tips

None.

### Known Limitations

None.

## Special Topics

* **Reusing the module:** `cbs_ep.{c,h}` checks FSP errors without printing and requires generated
  `g_layer3_switch0` and `g_rmac_phy1` instances. Configure classes and ports in `cbs_config.{c,h}`.
* **Unshaped comparison:** set `CBS_SHAPING_ENABLE` to `0`, rebuild and confirm the configuration;
  both queues then use 100% bandwidth. Set it to `1` for the configured CBS bandwidths.

## Conclusion and Next Steps

* In `src/cbs_config.h`, choose a bandwidth from 1 to 100 percent for each class, rebuild, and recapture Port 1 traffic. To observe shaping, offer each class more traffic than its configured limit; update the sender targets and graph expectations to match.

## References
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
* [Renesas RA Flexible Software Package](https://www.renesas.com/en/software-tool/ra-flexible-software-package-fsp)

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
