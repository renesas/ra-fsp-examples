# Per-Stream Filtering and Policing (PSFP) Example Project

This example demonstrates IEEE 802.1Qci Per-Stream Filtering and Policing (PSFP) on the Ethernet
switch of a single Renesas RA MCU. The MSDU frame-size limit is 1000 bytes, excluding the FCS:
frames 1000 bytes or less are forwarded, and frames 1001 bytes or more are filtered (dropped).
It also demonstrates two flow meters: a single-bucket meter (CIR/CBS) and a double-bucket meter
(CIR/CBS plus EIR/EBS, with green and yellow traffic). Use case 1 sends the test stream from a
PC, and use case 2 sends it from the MCU through the internal CPU port.

## Documentation

| Document | Description | 🔗 Link |
|----------|-------------|------|
| Per-Stream Filtering and Policing Notes | Overview, configuration, verification, and API usage. | [View on GitHub](https://github.com/renesas/ra-fsp-examples/tree/master/example_projects/_docs/layer3_ethernet_switch/ethernet_switch_tsn/psfp/psfp_notes.md) |
| Board-Specific Guide | Board-specific details. | [View on GitHub](https://github.com/renesas/ra-fsp-examples/tree/master/example_projects/_docs/layer3_ethernet_switch/ethernet_switch_tsn/psfp/psfp_board_specific_notes.md) |
