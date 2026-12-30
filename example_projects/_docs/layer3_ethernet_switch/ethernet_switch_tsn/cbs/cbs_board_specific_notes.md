**Navigation:** [<< CBS notes](cbs_notes.md)

# Board-Specific Guides

## RA8T2-MCK
### Additional Hardware
* None

### Specific Connections
* None

### Switch Settings
* None

### Special Notes
* None

**Navigation:** [<< CBS notes](cbs_notes.md) | [Supported Boards >>](cbs_notes.md#supported-boards)

<br>

## EK-RA8T2
### Additional Hardware
* None

### Specific Connections
* None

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
* On EK-RA8T2 the limits are 10 Mbit/s (Traffic A) and 30 Mbit/s (Traffic B) on a 1 Gbit/s link, set by `CBS_IPV0_BANDWIDTH_MBPS` and `CBS_IPV1_BANDWIDTH_MBPS` in `src/cbs_config.h`.

**Navigation:** [<< CBS notes](cbs_notes.md) | [Supported Boards >>](cbs_notes.md#supported-boards)

<br>
