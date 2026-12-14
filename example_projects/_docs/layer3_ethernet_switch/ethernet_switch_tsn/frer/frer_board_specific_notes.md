**Navigation:** [<< FRER notes](frer_notes.md)

# Board-Specific Guides

## RA8T2-MCK

### Additional Hardware
* None

### Specific Connections
* Connect **Port 0** of the first RA8T2-MCK board directly to **Port 0** of the second RA8T2-MCK board using an Ethernet cable.
* Connect **Port 1** of the first RA8T2-MCK board directly to **Port 1** of the second RA8T2-MCK board using a second Ethernet cable.
* Connect the USB debug port of each board to the host PC.

### Special Notes
* The role of each board (Sender or Receiver) is selected on the serial console after reset, so the same binary is downloaded to both boards.
* The serial console is available through the J-Link OB VCOM of each board. Two COM ports appear on the host PC when both boards are connected; identify the port of each board before selecting the roles.

**Navigation:** [<< FRER notes](frer_notes.md) | [Supported Boards >>](frer_notes.md#supported-boards)

<br>
