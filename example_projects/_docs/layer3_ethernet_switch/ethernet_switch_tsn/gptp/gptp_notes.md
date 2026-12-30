# gPTP Multi-Node Time Synchronization Example on RA Boards

## Table of Contents
1. [Introduction](#introduction)
    1. [Supported Boards](#supported-boards)
2. [Required Resources](#required-resources)
    1. [Hardware Requirements](#hardware-requirements)
        1. [Required Boards](#required-boards)
        2. [Additional Hardware](#additional-hardware)
        3. [Hardware Connections](#hardware-connections)
    2. [Software Requirements](#software-requirements)
3. [Verifying Application](#verifying-application)
    1. [PPS Measurement Setup](#pps-measurement-setup)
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

This example project demonstrates IEEE 802.1AS (gPTP) time synchronization across a multi-node
Ethernet network built from Renesas RA MCUs. The shared RTT status reports each node's role,
`priority1`, offset, grandmaster identity, and both port states. The 1 PPS output is used to cross-check synchronization on an oscilloscope.

The example is a **single e² studio firmware image** for every board. BMCA selects each board's
network role from its `priority1` value; the Configurator value is read at startup and can be
changed from the RTT console with `gptp prio`.

| Role | BMCA behavior |
|------|---------------|
| Grand Master | Lowest `priority1` wins and originates Sync / Follow_Up / Announce |
| Bridge | BMCA-selected relay between the upstream and downstream nodes |
| TSN Device | Uses a `priority1` that lets nother nodes win BMCA; synchronizes to the selected GM |

The default use case uses **three boards, one bridge**:

```
[TSN GM] ──> [Bridge] ──> [TSN Device]
```

Flash the same image to every board. Select the intended role by setting `priority1`; no separate
role-specific project is required.


The chain can be extended by flashing the same image to additional boards and selecting each
additional board's role through BMCA priority.

Each node prints its current role, priority, clock offset, and both Ethernet-port states over
SEGGER RTT. Use the RTT console's `gptp prio` command to change the local BMCA priority.

### Supported Boards

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| # | Board | MCU | J-Link OB VCOM | Role Support | Board-Specific Guide |
|---|-------|-----|----------------|--------------|-----------------------|
| 1 | MCK-RA8T2 | R7KA8T2LFECAC | ☑ | Grand Master, Bridge, Device | [MCK-RA8T2 Guide](gptp_board_specific_notes.md#ra8t2-mck) |
| 2 | EK-RA8T2 | R7KA8T2LFECAC | ☑ | Grand Master, Bridge, Device | [EK-RA8T2 Guide](gptp_board_specific_notes.md#ek-ra8t2) |

</div><br>

* A minimum of **three** boards is used in the default use case. Add nodes by flashing the same
  firmware image and selecting their BMCA priority.

## Required Resources

### Hardware Requirements

#### Required Boards

* 3 × [supported boards](#supported-boards) of the same type for the default use case (1 Grand Master + 1 Bridge + 1 TSN Device).
* Additional boards of the same type can be added to the chain using the same firmware image.

#### Additional Hardware

* 3 × USB cables for programming and SEGGER RTT access (one per board).
* 2 × Ethernet cables for the GM ↔ Bridge and Bridge ↔ TSN Device links.
* *(Optional)* 1 × oscilloscope to compare `GPTP1_PPS` edges.

#### Hardware Connections

Cable the boards into a linear chain.

![gPTP Network Topology](images/gptp_network_topology.png "gPTP Network Topology")

* Connect each board's USB debug port to the PC and open a SEGGER RTT Viewer
session for each board.

### Hardware Configuration

None.

### Software Requirements

* Renesas Flexible Software Package (FSP): Version 6.7.0
* e² studio: Version 2026-10.1
* LLVM Embedded Toolchain for ARM: Version 22.1.0
* SEGGER J-Link RTT Viewer 9.96a

## Verifying Application

1. Import the single project into e² studio, run **Generate Project Content**, and build it.
2. Flash the same firmware image to every board.
3. Connect the boards as described in [Hardware Connections](#hardware-connections).
4. Connect each board's USB debug port to the PC, power the boards, and open a SEGGER RTT Viewer
   session for each board.
5. Observe each node's role, `priority1`, offset, and port states. Change a node's BMCA priority
   from the RTT console with `gptp prio` when assigning its role.

### PPS Measurement Setup

**Optional** — an independent, hardware-level cross-check of synchronization accuracy on top of
the role-specific RTT status (see [Execution Output](#execution-output)).

Every supported board outputs the pulse signal named `GPTP1_PPS` on the same pin, so probing is
identical on all three boards. The pin is driven by the gPTP hardware timer, not by application
code. In the middleware version supplied with this EP, `GPTP_OUTPUT_PULSE_PERIOD` is hard-coded to
`GPTP_PULSE_PERIOD_MSEC`, so the output pulse repeats every **1 ms** despite the signal name.

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Oscilloscope Channel | Board | Signal | Acceptance target |
|---|---|---|---|
| Ch.0 | Grand Master | `GPTP1_PPS` | Reference edge |
| Ch.1 | Bridge | `GPTP1_PPS` | Edge-to-edge offset from the GM < 1 µs after convergence |
| Ch.2 | TSN Device | `GPTP1_PPS` | Edge-to-edge offset from the GM < 1 µs after convergence |

</div><br>

For the MCU pin and board connector that `GPTP1_PPS` maps to, see the
[Board-Specific Guide](#supported-boards).

Captured result — `GPTP1_PPS` edges across all three boards after convergence:

![Jitter Report](images/gptp_jitter_report.png "gPTP1_PPS edge-to-edge jitter across GM, Bridge, TSN Device")

### Execution Output

Each board prints the same status block periodically over SEGGER RTT, with different values per
role.

**Startup banner**:

![EP Info](images/gptp_ep_info.png "gPTP EP banner and info")

**Periodic status**:

![Sync Log](images/gptp_sync_log.png "gPTP sync status log — GM, Bridge, TSN Device")

Every node prints the same two-line status:

```
[gPTP D0] <role> | prio=<priority1> | offset=<x> ns
          GM=<grandmaster clock identity> | P0=<UP|DOWN> P1=<UP|DOWN>
```

* `<role>` — `MASTER` on the Grand Master, `SLAVE` on a node synchronized to it, `INIT` while the
  node has not yet reached either state.
* `prio` — the node's `priority1`; the lowest value becomes the Grand Master.
* `offset` — time offset to the Grand Master in ns. The Grand Master always shows `0`; on a
  Bridge or TSN Device it should settle to within about ±100 ns once `SLAVE`.
* `GM` — clock identity of the actual Grand Master, the same on every node once the network has
  converged.
* `P0` / `P1` — `UP` when the port has link, `DOWN` when it is not connected.

Until a Grand Master is found the node prints `[gPTP D0] WAIT_GM | prio=<x> | P0=<..> P1=<..>`
instead — use that as the "not converged yet" indicator. A node is converged when its role is
`SLAVE` (or `MASTER` on the Grand Master), `GM` is the same on all nodes, and `offset` is stable.

For the actual edge alignment, compare the `GPTP1_PPS` outputs across the boards as described in
[PPS Measurement Setup](#pps-measurement-setup).

## Project Notes

### System-Level Block Diagram

![gPTP High-Level Block Diagram](images/gptp_block_diagram.png "gPTP High-Level Block Diagram")

The same firmware image runs on every board. The layers are:

* **Application layer** (`src/`) — generated FreeRTOS threads initialize gPTP, create service
  tasks, and print status through SEGGER RTT.
* **gPTP ESWM middleware** — runs BMCA and the gPTP protocol service.
* **Hardware** — ESWM Ethernet switch, RMAC ports, PHYs, and gPTP timestamp/clock hardware.

### FSP Modules Used

<div style="margin-left:2em; max-height:300px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Name | Usage | Searchable Keyword |
|-------------|-------|--------------------|
| gPTP ESWM (Ethernet Switch with gPTP) | IEEE 802.1AS protocol and BMCA | `rm_gptp_eswm` |
| Ethernet Switch (Layer3 Switch) | Embedded switch and gPTP frame timestamp storage | `r_layer3_switch` |
| Ethernet (RMAC) | Ethernet frame transmission/reception and hardware SFD timestamping | `r_ether` |
| Ethernet PHY (RMAC PHY) | PHY management and link status | `r_rmac_phy` |

</div><br>

### Module Configuration Notes

The gPTP behaviour of the node is configured **at runtime from the application layer** (the same
firmware image runs on every board), plus FSP Configurator properties for the `rm_gptp_eswm` stack.

| Parameter | Value | Notes |
|---|---|---|
| `priority1` (default) | `255` (`GPTP_DEFAULT_PRIORITY`) | The node is not a Grandmaster candidate until its priority is lowered. |
| `priority1` (runtime) | set with `gptp prio <n>` / `gptp gm` / `gptp auto` over the RTT console | Applied to every local gPTP instance through `gptp_set_local_priority()`; BMCA re-runs immediately. Lower wins. |
| Status print period | 1000 ms | `print_gptp_status()` over SEGGER RTT. |
| Mean link delay threshold, announce/sync receipt timeouts, Pdelay interval | **[UNVERIFIED for redesign]** | Old values: `10000000` ns, `10`, `10`, log₂ `-3`. Re-check against the redesign's generated configuration. |
| Port roles | Selected dynamically by BMCA | No port role is fixed in code. |

**Configuration Properties for "g_layer3_switch0 Ethernet Switch (r_layer3_switch)" instance**
`configuration.xml > Stacks > g_layer3_switch0 Ethernet Switch (r_layer3_switch) > Properties`

<div style="margin-left:2em; max-height:300px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Property Path and Identifier | Used Value | Description |
|---|---|---|
| General > Channel | 0 | Layer 3 switch channel. |
| Port 0 > MAC Address | `00:11:22:33:44:00` | Initial Port 0 MAC address; the application derives the final address at start-up. |
| Port 1 > MAC Address | `00:11:22:33:44:00` | Initial Port 1 MAC address; the application derives the final address at start-up. |
| Port 0 / Port 1 > Forwarding to CPU | Port 2 (CPU/GWCA) | Frames received on either port are also forwarded to the CPU port, so gPTP frames reach the stack. |
| Forwarding target port masks | Port 0: CPU, Port 1: CPU, CPU: none | Static forwarding target of each port. |
| L3 Filter List Length | 10 | Length of the layer-3 filter list. |
| IPV Queue Depth List | 64 for each of 8 queues, on Port 0 and Port 1 | Queue depth of each IPV queue. |
| IPV Queue Preemptable Bitmask | none, on Port 0 and Port 1 | No queue uses frame preemption. |
| Frame Preemption Fragment Size | 64 bytes, on Port 0 and Port 1 | Minimum fragment size of preemptable frames. |
| CBS Configuration | Bandwidth 0 and burst 0 for all 8 queues, on Port 0 and Port 1 | Credit-based shaper not used. |
| Timestamp Descriptor Arrays | 8 TX-timestamp descriptors per port, write-back mode full | Store the transmit timestamp of each gPTP frame. |
| RX Timestamp Storage | Disabled | Receive timestamps are not stored in the descriptor arrays. |
| gPTP Instance | `g_gptp0` | gPTP stack linked to the switch for timestamp handling. |
| gPTP Timer Numbers | `{0, 0}` | gPTP timer used by Port 0 and Port 1. |
| Interrupt priority: switch (GWDI0) and ETHA error (Port 0 and Port 1) | 12 | Priority of the switch and port error interrupts. |
| `LAYER3_SWITCH_CFG_GPTP_ENABLE` | 1 | gPTP support enabled in the driver. |
| `LAYER3_SWITCH_CFG_TAS_ENABLE` | 0 | TAS support disabled in the driver. |
| `LAYER3_SWITCH_CFG_AVAILABLE_QUEUE_NUM` | 60 | Number of queues available to the driver. |
</div><br>

**Configuration Properties for "g_rmac_phy0" and "g_rmac_phy1" Ethernet (`r_rmac_phy`) instances**
`configuration.xml > Stacks > g_rmac_phy0 or g_rmac_phy1 Ethernet (r_rmac_phy) > Properties`

<div style="margin-left:2em; max-height:300px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Property Path and Identifier | Used Value | Description |
|---|---|---|
| General > Channel | 0 | PHY channel, both instances. |
| Select MII type | MII | External Ethernet interface mode, both instances. |
| MDC Clock Rate | 2500000 Hz (2.5 MHz) | MDIO management clock, both instances. |
| MDIO Hold Time | 7 | Both instances. |
| MDIO Capture Time | 0 | Both instances. |
| PHY Reset Wait Time | `0x00020000` | Wait time after PHY reset, both instances. |
| Flow Control | Disabled | Both instances. |
</div><br>

**Configuration Properties for the gPTP stack** (`rm_gptp_eswm`, `rm_gptp_sys_freertos`)
`configuration.xml > Stacks > g_gptp0 gPTP (r_gptp) and g_gptp_sys_port0 gPTP system port (FreeRTOS)`

<div style="margin-left:2em; max-height:300px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Property Path and Identifier | Used Value | Description |
|---|---|---|
| Callback | None | No gPTP event callback is registered. |
| ESW PHY clock period (`GPTP_MIDDLEWARE_CFG_ESWPHY_CLOCK_PERIOD`) | 4 ns | Clock period of the switch PHY interface. |
| ETH PHY clock period (`GPTP_MIDDLEWARE_CFG_ETHPHY_CLOCK_PERIOD`) | 40 ns | Clock period of the Ethernet PHY interface. |
| Middleware log (`GPTP_MIDDLEWARE_CFG_LOG_ENABLE`) | Disabled | Middleware logging is off. |
| PTP task | Stack 10240 bytes, priority 5 | gPTP protocol task. |
| Message task | Stack 10240 bytes, priority 6 | gPTP message generation task. |
| Read task | Stack 10240 bytes, priority 7 | gPTP frame receive task. |
| Event handler task | Stack 10240 bytes, priority 4 | gPTP event handling task. |
</div><br>

**Configuration Properties for the FreeRTOS threads**

<div style="margin-left:2em; max-height:300px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Thread | Stack Size | Priority | Description |
|---|---|---|---|
| gPTP Thread | 20480 bytes | 1 | Initializes the gPTP stack and starts its service tasks. |
| Terminal Thread | 8192 bytes | 1 | Console command handling and periodic gPTP status print. |
</div><br>

### API Usage

`gptp_thread_entry()` waits for the terminal thread's start request, derives both port MAC addresses,
then calls `rm_gptp_eswm_init()`. After successful initialization it reads the configured
`priority1` and starts the gPTP FreeRTOS service tasks.

`terminal_thread_entry()` requests gPTP startup, then checks readiness and calls
`print_gptp_status()` every 1000 ms. The status routine uses middleware state and
`read_offset_from_master()` for the displayed offset.

### Memory Usage

Comparable image flash/RAM totals are **open**; no redesign build/map measurements are available.
Generated task allocations include a 20,480-byte gPTP thread stack and a terminal task with an
8,192-byte stack allocation (2,048 `StackType_t` words).

### Clock Configuration

No special clock adjustments are necessary for this EP.

### Application Execution Flow

The generated gPTP thread initializes the middleware and creates its FreeRTOS service tasks. The
terminal thread triggers startup and periodically prints status over RTT.

![gPTP Sequence Diagram](images/gptp_sequence_diagram.png "gPTP Sequence Diagram")

### Troubleshooting Tips

None.

### Known Limitations

None.

## Special Topics

The firmware is shared by every board. MAC addresses are derived from the chip factory UID before
ESWM initialization; the local Configurator `priority1` is read after initialization and can be
changed at runtime.

| Setting | Redesign behavior |
|---------|-------------------|
| MAC address | `board_mac_derive()` derives a distinct locally administered address for each RMAC port |
| `priority1` | Read from the Configurator at startup; default macro is `255`; changed through `gptp prio` |
| BMCA role | Selected dynamically from priority; no separate role image |

## Conclusion and Next Steps

* One firmware image is used on all boards; BMCA selects each board's role from `priority1`.
* Verify open configuration, topology, clock, and memory items before publication.

**Next Steps:**
* Confirm open items against the redesign's generated configuration and hardware.
* Refer to the FSP User Manual for the `rm_gptp_eswm` and `r_layer3_switch` documentation.

## References

The following documents can be referred to for enhancing your understanding of the operation of this example project:
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
* [FSP Known Issues](https://github.com/renesas/fsp/issues)
* [Documentation & Downloads Search](https://www.renesas.com/en/support/document-search?page=0)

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
intellectual property rights of third parties, by or arising from the use
of Renesas Electronics products or technical information described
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
