**Navigation:** [<< FRER notes](frer_notes.md)

# Board-Specific Guides

## RA8T2-MCK
### Additional Hardware
* None

### Specific Connections
* Connect **Port 0** of the first RA8T2-MCK board directly to **Port 0** of the second RA8T2-MCK board using an Ethernet cable.
* Connect **Port 1** of the first RA8T2-MCK board directly to **Port 1** of the second RA8T2-MCK board using a second Ethernet cable.
* Connect the USB debug port of each board to the host PC.

### Switch Settings
* None

### Special Notes
* The role of each board (Sender or Receiver) is selected on the serial console after reset, so the same binary is downloaded to both boards.
* The serial console is available through the J-Link OB VCOM of each board. Two COM ports appear on the host PC when both boards are connected; identify the port of each board before selecting the roles.

**Navigation:** [<< FRER notes](frer_notes.md) | [Supported Boards >>](frer_notes.md#supported-boards)

<br>

## EK-RA8T2
### Additional Hardware
* None

### Specific Connections
* Connect **Port 0** of the first EK-RA8T2 board directly to **Port 0** of the second EK-RA8T2 board using an Ethernet cable.
* Connect **Port 1** of the first EK-RA8T2 board directly to **Port 1** of the second EK-RA8T2 board using a second Ethernet cable.
* Connect the USB debug port of each board to the host PC.

### Switch Settings
#### SW6 Configuration

| SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |
|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:------:|
| OFF    | OFF    | OFF    | OFF    | ON     | OFF    | ON     | ON     | ON     | ON      |

#### SW5 Configuration

| SW5-1 | SW5-2 | SW5-3 | SW5-4 | SW5-5 | SW5-6 | SW5-7 | SW5-8 |
|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|
| OFF    | OFF    | OFF    | OFF    | OFF    | OFF    | OFF    | OFF    |

#### SW4 Configuration

| SW4-1 | SW4-2 | SW4-3 | SW4-4 | SW4-5 | SW4-6 | SW4-7 | SW4-8 |
|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|
| OFF    | OFF    | OFF    | OFF    | OFF    | OFF    | OFF    | OFF    |

### Special Notes
* The role of each board (Sender or Receiver) is selected on the serial console after reset, so the same binary is downloaded to both boards.
* The serial console is available through the J-Link OB VCOM of each board. Two COM ports appear on the host PC when both boards are connected; identify the port of each board before selecting the roles.

**Navigation:** [<< FRER notes](frer_notes.md) | [Supported Boards >>](frer_notes.md#supported-boards)

<br>
