**Navigation:** [<< Forwarding notes](forwarding_notes.md)

# Board-Specific Guides

## RA8T2-MCK

### Additional Hardware
* A host PC with two Ethernet network interfaces (NIC1 and NIC2) and a packet capture tool such as Wireshark, to observe the frames at each port (see [Capturing the Frames with Wireshark](forwarding_notes.md#capturing-the-frames-with-wireshark)). The capture is optional, because the example also counts the frames that each port transmits.

### Specific Connections
* Connect **Port 0** of the RA8T2-MCK board to the host PC (NIC1) using an Ethernet cable.
* Connect **Port 1** of the RA8T2-MCK board to the host PC (NIC2) using a second Ethernet cable.
* Connect the USB debug port of the board to the host PC.

### Special Notes
* The example waits at startup until the link of both ports is up. If only one port gets a link, the example continues after 5 seconds. A port without a cable shows `(link down)` in the statistics line and is not checked.
* The serial console is available through the J-Link OB VCOM of the board.
* Each board needs its own serial terminal (one COM port per board).

### Optional: Testing with a Second Board (Watch Mode)
The frames can also be checked with a second RA8T2-MCK board instead of the host PC. The board in the Watch mode does not send. It receives the frames of Port 0 and Port 1 and prints the header of each new kind of frame:

1. Connect Port 0 of board 1 to Port 0 of board 2, and Port 1 of board 1 to Port 1 of board 2.
2. Download the example to both boards and open a serial terminal for each board.
3. Reset both boards. Type `w` (Watch mode) on board 2, and type a table key (`m`, `v`, `l`, or `r`) on board 1. Both boards must have selected a mode before the links come up, because the Ethernet PHYs are started when the L3 Switch is opened.
4. Board 2 prints one line for each new kind of frame. The same frame is printed again only if it was not received for more than 5 seconds, or for every frame after `p`. It also prints an `[RX]` line every 5 seconds. With the Layer 3 routing table (`r`), the frames that were routed show `TTL 63 (routed: TTL - 1)`.

The fields of the Watch mode lines are:

| Field | Description |
|-------|-------------|
| `RX Port n` | Port that received the frame. |
| `DA` / `SA` | Destination and source MAC address of the received frame. |
| `VLAN` | VLAN ID of the C-TAG, or `no VLAN` if the frame has no tag. |
| `IPv4 a -> b` | Source and destination IPv4 address (frames with an IPv4 header only; other frames show their type and length). |
| `TTL` | Time To Live. The text `(routed: TTL - 1)` is printed when the TTL is one less than the TTL of the frames that the example sends (64). |
| `checksum` | `OK` if the IPv4 header checksum is correct. The L3 Switch corrects the checksum when it decrements the TTL. |
| `[RX] frames` / `routed` | Number of frames received by the port since the Watch mode started, and how many of them were routed. |

Notes on the Watch mode:

* The Watch mode creates an RX descriptor queue for Port 0 and Port 1 (8 receive buffers of 256 bytes). The L3 Switch keeps the VLAN C-TAG of the received frames (`LAYER3_SWITCH_VLAN_EGRESS_MODE_C_TAG` on the CPU port), so that the VLAN ID can be printed. The port that received a frame is given by the field `info1_rx.spn` of the RX descriptor.
* If the board in the Watch mode prints no frames, check that Port 0 and Port 1 are connected to the same ports of the sending board, and that the sending board has selected a table. The `[RX]` line shows `frames=0` while nothing is received.
* If the Watch mode shows `no VLAN` for tagged frames, the CPU port removes the C-TAG.
* The Watch mode only prints the frames and counts them. It does not forward them, and it does not answer ARP or other traffic. A frame longer than the 256-byte receive buffer is not printed.

**Navigation:** [<< Forwarding notes](forwarding_notes.md) | [Supported Boards >>](forwarding_notes.md#supported-boards)

<br>