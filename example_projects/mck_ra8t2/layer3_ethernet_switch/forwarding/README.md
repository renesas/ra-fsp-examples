# Forwarding Example Project

This example demonstrates **frame forwarding** on the RA MCU using the internal Layer 3 Switch (L3 Switch). The example consists of one project. The CPU sends four frames (A, B, C, D) repeatedly, and the L3 Switch forwards each frame to Port 0, to Port 1, to both ports, or rejects it, according to the MAC, VLAN, Layer 3, or Layer 3 routing forwarding table that is selected on the serial console. The Layer 3 routing table also decrements the TTL and rewrites the MAC addresses and the VLAN ID of the frames (L2/L3 update). A PC with a packet capture tool such as Wireshark shows the frames on the wire.

## Documentation

| Document | Description | 🔗 Link |
|----------|-------------|--------|
| Notes | Overview, runtime selection, configuration, and verification | [View on GitHub](https://github.com/renesas/ra-fsp-examples/tree/master/example_projects/_docs/layer3_ethernet_switch/forwarding/forwarding_notes.md) |
| Board-Specific Guide | Board-specific details | [View on GitHub](https://github.com/renesas/ra-fsp-examples/tree/master/example_projects/_docs/layer3_ethernet_switch/forwarding/forwarding_board_specific_notes.md) |