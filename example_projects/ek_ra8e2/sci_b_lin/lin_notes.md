# Introduction #

The example project demonstrates the basic functionalities of LIN on Renesas RA MCUs based on Renesas FSP. The Master defines four distinct messages, each assigned a unique ID, allowing the user to select and transmit a specific message to the Slave. The Master sends a start frame with the selected ID to retrieve data, and the Slave responds accordingly. The user can configure the baud rate to other supported values. The SAU LIN Slave also supports Low Power Mode (Software Standby) and wake-up triggered by the Master.  

**Key Features**

Illustrates how a LIN Master sends and receives messages based on user-selected LIN IDs, along with the corresponding response behavior of the LIN Slave.

**LIN MASTER MODE**

In **Main menu**, the user selects operations to perform.  
1. Configure baud rate
2. Transmit LIN data
3. Transmit and receive LIN data
4. Send a wake-up signal (Only support in SAU LIN)

In **Configure baud rate menu**, the user can configure the baud rate to other supported values.  
1. 2400 bps
2. 4800 bps
3. 9600 bps
4. 10400 bps
5. 14400 bps
6. 19200 bps (Default)

In **Write menu**, the **LIN Master** sends messages (Frame IDs 0x20–0x23) based on the user-selected LIN IDs. Upon receiving the data, the **Slave** processes the message and prints the corresponding data to the terminal.  
1. Frame ID: 0x20
2. Frame ID: 0x21
3. Frame ID: 0x22
4. Frame ID: 0x23
0. Exit

In **Read menu**, the **LIN Master** sends specific Frame IDs (0x10–0x13) to request data from the **LIN Slave**. The **LIN Slave** detects the corresponding Frame ID and responds with a 2-byte predefined message, providing the requested information.
1. Frame ID: 0x10
2. Frame ID: 0x11
3. Frame ID: 0x12
4. Frame ID: 0x13
0. Exit

**LIN SLAVE MODE**  

In **Main menu**, the user selects operations to perform or wait for **LIN Master** communication.  
1. Configure baud rate
2. Enter software standby mode (Only support in SAU LIN)  

**Note on Module Differences:**  

In this example, there are key differences between SCI LIN, SCI B LIN and SAU LIN simplementations:

- **ID Filtering:**  
  This feature is supported only on **SCI LIN and SCI B LIN**. ID filtering, applicable only to LIN Slave devices, enables the system to accept or reject LIN messages based on their frame identifier (ID), thereby optimizing message processing and reducing unnecessary load on the Slave node.

- **LIN Wake-Up Signal:**  
  This functionality is available only on **SAU LIN**. The LIN wake-up signal is used to bring nodes out of a low-power state when activity is detected on the bus. The wake-up signal is transmitted by the Master, and all Slaves on the bus receive it. After receiving the wake-up signal, each Slave monitors the subsequent header and responds only if the PID (Protected Identifier) matches one that the Slave is configured to respond to.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects.

## Required Resources ##  
To build and run this example project, the following resources are needed.

### Hardware Requirements ###  
- Supported RA boards

| Module name | Supported RA boards                                                                          |
|-------------|----------------------------------------------------------------------------------------------|
| SAU LIN     | FPB-RA0E1, FPB-RA0E2, FPB-RA0E3, FPB-RA0L1                                                   |
| SCI B LIN   | EK-RA8M1, EK-RA8D1, EK-RA8D2, EK-RA8E2, EK-RA8M2, FPB-RA8E1, MCK-RA8T1, MCK-RA8T2, MCK-RA6T2 |
| SCI LIN     | EK-RA4C1, EK-RA4L1                                                                           |

- 2 x RA boards
- 2 × USB cables for programming and debugging (USB cable type varies by board model)
- 2 x LIN transceiver
  - Link Product: <https://www.mikroe.com/lin-click>
    - Manufacturer Product Number: MIKROE-3816
- 1 x 12V DC Power Supply
- Jumper cables
- 3 x cables for LIN bus connection
- 2 × 10kΩ pull-up resistors

### Hardware Connections ###

| Board     | Pin Name | Pin Number   |
|-----------|----------|--------------|
| FPB-RA0E1 | RX_PIN   | P110 (J2:19) |
|           | TX_PIN   | P109 (J2:18) |
|           | P3V3     | 3V3  (J3:4)  |
|           | GND      | GND  (J3:6)  |

| Board     | Pin Name | Pin Number   |
|-----------|----------|--------------|
| FPB-RA0E2 | RX_PIN   | P403 (J1:4)  |
|           | TX_PIN   | P402 (J1:3)  |
|           | P3V3     | 3V3  (J3:4)  |
|           | GND      | GND  (J3:6)  |

| Board     | Pin Name | Pin Number   |
|-----------|----------|--------------|
| FPB-RA0E3 | RX_PIN   | P100 (J2:7)  |
|           | TX_PIN   | P101 (J2:6)  |
|           | P3V3     | 3V3  (J21:4) |
|           | GND      | GND  (J21:6) |

| Board     | Pin Name | Pin Number   |
|-----------|----------|--------------|
| FPB-RA0L1 | RX_PIN   | P110 (J2:3)  |
|           | TX_PIN   | P109 (J2:2)  |
|           | P3V3     | VCC  (J1:9)  |
|           | GND      | VSS  (J1:6)  |

| Board    | Pin Name | Pin Number    |
|----------|----------|---------------|
| EK-RA4C1 | RX_PIN   | P401 (J1:4)   |
|          | TX_PIN   | P400 (J1:3)   |
|          | P3V3     | VCC  (J1:1)   |
|          | GND      | VSS  (J1:25)  |

| Board    | Pin Name | Pin Number    |
|----------|----------|---------------|
| EK-RA4L1 | RX_PIN   | P401 (J4:5)   |
|          | TX_PIN   | P400 (J4:6)   |
|          | P3V3     | VCC  (J4:1)   |
|          | GND      | VSS  (J4:25)  |

| Board    | Pin Name | Pin Number    |
|----------|----------|---------------|
| EK-RA8M1 | RX_PIN   | P610 (J54:22) |
|          | TX_PIN   | P609 (J54:16) |
|          | P3V3     | 3V3  (J54:1)  |
|          | GND      | GND  (J54:39) |

| Board    | Pin Name | Pin Number    |
|----------|----------|---------------|
| EK-RA8D1 | RX_PIN   | P610 (J55:3)  |
|          | TX_PIN   | P609 (J55:1)  |
|          | P3V3     | 3V3  (J55:2)  |
|          | GND      | GND  (J55:20) |

| Board    | Pin Name | Pin Number    |
|----------|----------|---------------|
| EK-RA8D2 | RX_PIN   | P602 (J4:8)   |
|          | TX_PIN   | P603 (J4:4)   |
|          | P3V3     | 3V3  (J4:1)   |
|          | GND      | GND  (J4:19)  |

| Board    | Pin Name | Pin Number    |
|----------|----------|---------------|
| EK-RA8E2 | RX_PIN   | P610 (J14:9)  |
|          | TX_PIN   | P609 (J14:11) |
|          | P3V3     | 3V3  (J14:1)  |
|          | GND      | GND  (J14:26) |

| Board    | Pin Name | Pin Number    |
|----------|----------|---------------|
| EK-RA8M2 | RX_PIN   | P602 (J3:40)  |
|          | TX_PIN   | P603 (J37:3)  |
|          | P3V3     | 3V3  (J3:1)   |
|          | GND      | GND  (J3:39)  |

| Board     | Pin Name | Pin Number   |
|-----------|----------|--------------|
| FPB-RA8E1 | RX_PIN   | P610 (J3:14) |
|           | TX_PIN   | P609 (J3:13) |
|           | P3V3     | 3V3  (J3:1)  |
|           | GND      | GND  (J3:20) |

| Board     | Pin Name | Pin Number    |
|-----------|----------|---------------|
| MCK-RA6T2 | RX_PIN   | PA10 (CN6:3)  |
|           | TX_PIN   | PA09 (CN7:31) |
|           | P3V3     | VCC  (CN7:23) |
|           | GND      | VSS  (CN7:25) |

| Board     | Pin Name | Pin Number    |
|-----------|----------|---------------|
| MCK-RA8T1 | RX_PIN   | P610 (CN4:27) |
|           | TX_PIN   | P609 (CN1:27) |
|           | P3V3     | VCC  (CN1:23) |
|           | GND      | VSS  (CN1:25) |

| Board     | Pin Name | Pin Number    |
|-----------|----------|---------------|
| MCK-RA8T2 | RX_PIN   | P602 (CN1:31) |
|           | TX_PIN   | P603 (CN1:33) |
|           | P3V3     | 3V3  (CN1:23) |
|           | GND      | GND  (CN1:25) |

Please refer to the RX_PIN, TX_PIN, P3V3, and GND assignments above for the connections below:

![hardware_connection](images/lin_connection.png "Lin Hardware Connection")

Note:

- The LIN transceiver requires a 12V supply. Connect VS to 12V and GND to ground.
- For LIN transceiver (TLE7259-3), digital I/O levels compatible with 3.3V and 5V microcontrollers.
- The RX pin of LIN transceiver requires an external pull-up resistor connected to the microcontroller supply to define the output voltage level (as shown in the image above).
- For LIN transceiver Master Mode, the resistor at JP2 (MODE) must be relocated to the right side: Removing the resistor at the left side and soldering it at the right side.

### Hardware Configuration ###

**LIN transceiver settings**

| Label | Name    | Default | Description                                                                             |
|-------|---------|---------|-----------------------------------------------------------------------------------------|
| JP1   | VCC SEL | Left    | Power supply voltage selection: Left position (3.3V), Right position (5V).              |
| JP2   | MODE    | Left    | Communication mode selection: Left position (Slave mode), Right position (Master mode). |

For FPB-RA0E2:
  - The user must close E46, E47 to use J-Link OB VCOM for Serial Terminal (UART).

For FPB-RA0E3:
  - The user must turn OFF S3 to use the on-board debug functionality.

For FPB-RA0L1: 
  - The user must place jumper J9 on pins 1-2 to use the on-board debug functionality.
  - The user must close E28, E29 to use J-Link OB VCOM for Serial Terminal (UART).

For EK-RA4C1:
  - The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3 and turn OFF SW4-4 to use the on-board debug functionality.

For EK-RA8D1: 
  - The user must turn ON SW1-1 to use P609 and P610 in UART mode.
  - Please note that SW1‑7 must remain OFF when SW1‑1 is set to ON.

### Software Requirements ###

- Renesas Flexible Software Package (FSP): Version 6.7.0
- e2 studio: Version 2026-10.1
- LLVM Embedded Toolchain for ARM: Version 22.1.0
- Terminal Console Application: Tera Term or a similar application

Refer to the software required section in [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf)

## Related Collateral References ##

The following documents can be referred to for enhancing your understanding of the operation of this example project:

- [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
- [FSP Known Issues](https://github.com/renesas/fsp/issues)

# Project Notes #

## System Level Block Diagram ##

**The high-level block diagram of the system is shown below:**

![High Level Block Diagram](images/lin_block_diagram.jpg "The High Level Block Diagram")

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

### SAU LIN ###
#### Master mode ####
| Module Name | Usage                                                                        | Searchable Keyword |
|-------------|------------------------------------------------------------------------------|--------------------|
| r_sau_lin   | SAU LIN supports Local Interface Network (LIN) transactions in master mode   | r_sau_lin          |
| r_tau       | The TAU module can be used to measure LIN transaction timing in master mode. | r_tau              |

#### Slave mode ####
| Module Name | Usage                                                                                                 | Searchable Keyword |
|-------------|-------------------------------------------------------------------------------------------------------|--------------------|
| r_sau_lin   | SAU LIN supports Local Interface Network (LIN) transactions in slave mode.                            | r_sau_lin          |
| r_lpm       | The low power modes driver is used to configure and place the device into the desired low power mode. | r_lpm              |

### SCI B LIN ###
#### Master mode ####
| Module Name | Usage                                                                                                  | Searchable Keyword |
|-------------|--------------------------------------------------------------------------------------------------------|--------------------|
| r_sci_b_lin | The Simple LIN on SCI_B HAL module supports Local Interface Network (LIN) transactions in master mode. | r_sci_b_lin        |
| r_gpt       | The GPT module can be used to measure LIN transaction timing in master mode.                           | r_gpt              |

#### Slave mode ####
| Module Name | Usage                                                                                                 | Searchable Keyword |
|-------------|-------------------------------------------------------------------------------------------------------|--------------------|
| r_sci_b_lin | The Simple LIN on SCI_B HAL module supports Local Interface Network (LIN) transactions in slave mode. | r_sci_b_lin        |

### SCI LIN ###
#### Master mode ####
| Module Name | Usage                                                                                                | Searchable Keyword |
|-------------|------------------------------------------------------------------------------------------------------|--------------------|
| r_sci_lin   | The Simple LIN on SCI HAL module supports Local Interface Network (LIN) transactions in master mode. | r_sci_lin          |
| r_gpt       | The GPT module can be used to measure LIN transaction timing in master mode.                         | r_gpt              |

#### Slave mode ####
| Module Name | Usage                                                                                               | Searchable Keyword |
|-------------|-----------------------------------------------------------------------------------------------------|--------------------|
| r_sci_lin   | The Simple LIN on SCI HAL module supports Local Interface Network (LIN) transactions in slave mode. | r_sci_lin          |

## Module Configuration Notes ##

This section describes FSP configuration properties that are important or different from those selected by default.  
**Note: The configuration shown in this document is based on the original target board (e.g., EK-RA8D2). Some settings may differ on other supported boards due to hardware differences.** 

### SAU LIN Configuration

#### Master Mode

| Module Property Path and Identifier                                                                              | Default Value     | Used Value                   | Reason                                       |
|------------------------------------------------------------------------------------------------------------------|-------------------|------------------------------|----------------------------------------------|
| `configuration.xml > Stacks > r_sau_lin > Settings > Property > Common > Master Support`                         | Disabled          | Enabled                      | Select the LIN operating in master mode      |
| `configuration.xml > Stacks > r_sau_lin > Settings > Property > Common > Slave Support`                          | Enabled           | Disabled                     | Disable slave support in master mode         |
| `configuration.xml > Stacks > r_sau_lin > Settings > Property > Common > Wake-up Support`                        | Disabled          | Enabled                      | Enable LIN wake-up signal                    |
| `configuration.xml > Stacks > r_sau_lin > Settings > Property > Module g_master LIN (r_sau_lin) > Callback`      | sau_lin0_callback | lin_master_callback          | Set user-defined callback for SAU LIN module |
| `configuration.xml > Stacks > r_sau_lin > Settings > Property > Module g_master LIN (r_sau_lin) > Baud Rate`     | 19200             | 19200                        | Select the LIN baudrate                      |
| `configuration.xml > Stacks > r_tau > Settings > Property > Module g_lin_master_timeout > General > Period`      | 0x10000           | 1                            | Specify the timer period                     |
| `configuration.xml > Stacks > r_tau > Settings > Property > Module g_lin_master_timeout > General > Period Unit` | Raw Counts        | Microseconds                 | Define timer period unit                     |
| `configuration.xml > Stacks > r_tau > Settings > Property > Module g_lin_master_timeout > Callback`              | NULL              | lin_master_overflow_callback | Set user-defined callback for timer module   |

#### Slave Mode

| Module Property Path and Identifier                                                                         | Default Value     | Used Value         | Reason                                       |
|-------------------------------------------------------------------------------------------------------------|-------------------|--------------------|----------------------------------------------|
| `configuration.xml > Stacks > r_sau_lin > Settings > Property > Common > Wake-up Support`                   | Disabled          | Enabled            | Enable LIN wake-up signal                    |
| `configuration.xml > Stacks > r_sau_lin > Settings > Property > Common > Auto Synchronization Support`      | Disabled          | Enabled            | Enable automatic synchronization             |
| `configuration.xml > Stacks > r_sau_lin > Settings > Property > Module g_slave LIN (r_sau_lin) > Callback`  | sau_lin0_callback | lin_slave_callback | Set user-defined callback for SAU LIN module |
| `configuration.xml > Stacks > r_sau_lin > Settings > Property > Module g_slave LIN (r_sau_lin) > Baud Rate` | 19200             | 19200              | Select the LIN baudrate                      |



### SCI B LIN Configuration ###
#### Master Mode

| Module Property Path and Identifier                                                                                          | Default Value      | Used Value                   | Reason                                         |
|------------------------------------------------------------------------------------------------------------------------------|--------------------|------------------------------|------------------------------------------------|
| `configuration.xml > Stacks > r_sci_b_lin > Settings > Property > Module g_master LIN (r_sci_b_lin) > General > Mode`        | Master             | Master                       | Select the LIN operating in master mode        |
| `configuration.xml > Stacks > r_sci_b_lin > Settings > Property > Module g_master LIN (r_sci_b_lin) > Interrupts > Callback` | sci_b_lin_callback | lin_master_callback          | Set user-defined callback for SCI B LIN module |
| `configuration.xml > Stacks > r_sci_b_lin > Settings > Property > Module g_master LIN (r_sci_b_lin) > Baud Rate`             | 19200              | 19200                        | Select the LIN baudrate                        |
| `configuration.xml > Stacks > r_gpt > Settings > Property > Module g_lin_master_timeout > General > Period`                  | 0x10000            | 1                            | Specify the timer period                       |
| `configuration.xml > Stacks > r_gpt > Settings > Property > Module g_lin_master_timeout > General > Period Unit`             | Raw Counts         | Microseconds                 | Define timer period unit                       |
| `configuration.xml > Stacks > r_gpt > Settings > Property > Module g_lin_master_timeout > Callback`                          | NULL               | lin_master_overflow_callback | Set user-defined callback for timer module     |

#### Slave Mode

| Module Property Path and Identifier                                                                                                                                    | Default Value      | Used Value         | Reason                                                                                                                         |
|------------------------------------------------------------------------------------------------------------------------------------------------------------------------|--------------------|--------------------|--------------------------------------------------------------------------------------------------------------------------------|
| `configuration.xml > Stacks > r_sci_b_lin > Settings > Property > Module g_slave LIN (r_sci_b_lin) > General > Mode`                                                   | Master             | Slave              | Select the LIN operating in slave mode                                                                                         |
| `configuration.xml > Stacks > r_sci_b_lin > Settings > Property > Module g_slave LIN (r_sci_b_lin) > Framing > ID Filter (Slave Mode) > Compare Data Mask`             | 0                  | 0xFF               | All bits of the received PID are considered during comparison                                                                  |
| `configuration.xml > Stacks > r_sci_b_lin > Settings > Property > Module g_slave LIN (r_sci_b_lin) > Framing > ID Filter (Slave Mode) > Priority Compare Data`         | 0                  | 0x20               | Select the priority compare filter data                                                                                        |
| `configuration.xml > Stacks > r_sci_b_lin > Settings > Property > Module g_slave LIN (r_sci_b_lin) > Framing > ID Filter (Slave Mode) > Secondary Compare Data`        | 0                  | 0x50               | Select the secondary compare filter data                                                                                       |
| `configuration.xml > Stacks > r_sci_b_lin > Settings > Property > Module g_slave LIN (r_sci_b_lin) > Framing > ID Filter (Slave Mode) > Compare Data Select`           | Priority           | Both               | Select the compare data to use                                                                                                 |
| `configuration.xml > Stacks > r_sci_b_lin > Settings > Property > Module g_slave LIN (r_sci_b_lin) > Framing > Break Field Bits/Break Detection Threshold (bits)`      | 13                 | 11                 | When configuring this setting in slave mode, take care to set the detection threshold less than the master break field length. |
| `configuration.xml > Stacks > r_sci_b_lin > Settings > Property > Module g_slave LIN (r_sci_b_lin) > Framing > ID Filter (Slave Mode) > Priority Interrupt Bit Enable` | Disabled           | Enabled            | Enable the Priority Interrupt Bit filter                                                                                       |
| `configuration.xml > Stacks > r_sci_b_lin > Settings > Property > Module g_slave LIN (r_sci_b_lin) > Framing > ID Filter (Slave Mode) > Priority Interrupt Bit`        | 0                  | 3                  | This is the bit position used for an additional check                                                                          |
| `configuration.xml > Stacks > r_sci_b_lin > Settings > Property > Module g_slave LIN (r_sci_b_lin) > Callback`                                                         | sci_b_lin_callback | lin_slave_callback | Set user-defined callback for SCI B LIN module                                                                                 |
| `configuration.xml > Stacks > r_sci_b_lin > Settings > Property > Module g_slave LIN (r_sci_b_lin) > Baud Rate`                                                        | 19200              | 19200              | Select the LIN baudrate                                                                                                        |

### SCI LIN Configuration ###

#### Master Mode

| Module Property Path and Identifier                                                                                                                    | Default Value     | Used Value                   | Reason                                        |
|--------------------------------------------------------------------------------------------------------------------------------------------------------|-------------------|------------------------------|-----------------------------------------------|
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Common > Auto Synchronization Support`                                    | Disabled          | Enabled                      | Enable the auto synchronization for LIN       |
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Module g_master LIN (r_sci_lin) > General > Mode`                         | Master            | Master                       | Select the LIN operating in master mode       |
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Module g_master LIN (r_sci_lin) > Baud > Baud Rate`                       | 19200             | 19200                        | Select the LIN baudrate                       |
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Module g_master LIN (r_sci_lin) > Interrupts > Callback`                  | sci_lin0_callback | lin_master_callback          | Set user-defined callback for SCI LIN module  |
| `configuration.xml > Stacks > r_gpt > Properties > Settings > Property > Module g_lin_master_timeout > General > Period`                               | 0x10000           | 1                            | Specify the timer period                      |
| `configuration.xml > Stacks > r_gpt > Properties > Settings > Property > Module g_lin_master_timeout > General > Period Unit`                          | Raw Counts        | Microseconds                 | Define timer period unit                      |
| `configuration.xml > Stacks > r_gpt > Properties > Settings > Property > Module g_lin_master_timeout > Callback`                                       | NULL              | lin_master_overflow_callback | Set user-defined callback for timer module    |
| `configuration.xml > Stacks > r_gpt > Properties > Settings > Property > Module g_lin_master_timeout > Interrupts > Overflow/Crest Interrupt Priority` | Disabled          | Priority 2                   | Set priority for the overflow/crest interrupt |

#### Slave Mode

| Module Property Path and Identifier                                                                                                                                             | Default Value    | Used Value         | Reason                                                                                                                         |
|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|------------------|--------------------|--------------------------------------------------------------------------------------------------------------------------------|
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Common > Auto Synchronization Support`                                                             | Disabled         | Enabled            | Enable the auto synchronization for LIN                                                                                        |
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Module g_slave LIN (r_sci_lin) > General > Mode`                                                   | Master           | Slave              | Select the LIN operating in slave mode                                                                                         |
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Module g_slave LIN (r_sci_lin) > Baud > Baud Rate`                                                 | 19200            | 19200              | Select the LIN baudrate                                                                                                        |
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Module g_slave LIN (r_sci_lin) > Framing > ID Filter (Slave Mode) > Compare Data Mask`             | 0                | 0xFF               | All bits of the received PID are considered during comparison                                                                  |
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Module g_slave LIN (r_sci_lin) > Framing > ID Filter (Slave Mode) > Priority Compare Data`         | 0                | 0x20               | Select the priority compare filter data                                                                                        |
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Module g_slave LIN (r_sci_lin) > Framing > ID Filter (Slave Mode) > Secondary Compare Data`        | 0                | 0x50               | Select the secondary compare filter data                                                                                       |
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Module g_slave LIN (r_sci_lin) > Framing > ID Filter (Slave Mode) > Compare Data Select`           | Priority         | Both               | Select the compare data to use                                                                                                 |
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Module g_slave LIN (r_sci_lin) > Framing > ID Filter (Slave Mode) > Priority Interrupt Bit Enable` | Disabled         | Enabled            | Enable the Priority Interrupt Bit filter                                                                                       |
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Module g_slave LIN (r_sci_lin) > Framing > ID Filter (Slave Mode) > Priority Interrupt Bit`        | 0                | 3                  | This is the bit position used for an additional check                                                                          |
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Module g_slave LIN (r_sci_lin) > Framing > Break Field Bits/Break Detection Threshold (bits)`      | 13               | 11                 | When configuring this setting in slave mode, take care to set the detection threshold less than the master break field length. |
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Module g_slave LIN (r_sci_lin) > Framing > LIN Timer Divider`                                      | 1                | 4                  | Set the LIN timer divider.                                                                                                     |
| `configuration.xml > Stacks > r_sci_lin > Properties > Settings > Property > Module g_slave LIN (r_sci_lin) > Interrupts > Callback`                                            | sci_lin_callback | lin_slave_callback | Set user-defined callback for SCI LIN module                                                                                   |

## API Usage ##
The table below lists the FSP provided API used at the application layer in this example project.

| #  | SAU LIN API Name             | SCI B LIN API Name             | SCI LIN API Name             | Usage in Approach                                               |
|----|------------------------------|--------------------------------|------------------------------|-----------------------------------------------------------------|
| 1  | R_SAU_LIN_Open               | R_SCI_B_LIN_Open               | R_SCI_LIN_Open               | Configure the LIN driver                                        |
| 2  | R_SAU_LIN_Close              | R_SCI_B_LIN_Close              | R_SCI_LIN_Close              | Close the LIN driver                                            |
| 3  | R_SAU_LIN_Write              | R_SCI_B_LIN_Write              | R_SCI_LIN_Write              | Begin non-blocking transmission of a LIN frame                  |
| 4  | R_SAU_LIN_Read               | R_SCI_B_LIN_Read               | R_SCI_LIN_Read               | Begin non-blocking reception of a LIN frame to receive LIN data |
| 5  | R_SAU_LIN_CommunicationAbort | R_SCI_B_LIN_CommunicationAbort | R_SCI_LIN_CommunicationAbort | Cancel in progress data read or write, or header read or write  |
| 6  | R_SAU_UART_BaudCalculate     | R_SCI_B_LIN_BaudCalculate      | R_SCI_LIN_BaudCalculate      | Calculate baud rate register settings                           |
| 7  | R_SAU_LIN_SleepEnter         | Not supported                  | Not supported                | Place the LIN node in bus sleep mode                            |
| 8  | R_SAU_LIN_SleepExit          | Not supported                  | Not supported                | Exit the bus sleep mode for LIN device                          |
| 9  | R_SAU_LIN_WakeupSend         | Not supported                  | Not supported                | Begin non-blocking transmission of the LIN wakeup signal        |
| 10 | R_LPM_LowPowerModeEnter      | Not used                       | Not used                     | Enter to LPM mode                                               |
| 11 | R_TAU_Open                   | R_GPT_Open                     | R_GPT_Open                   | Initialize the timer module                                     |
| 12 | R_TAU_Reset                  | R_GPT_Reset                    | R_GPT_Reset                  | Reset the counter value to the period minus one                 |
| 13 | R_TAU_PeriodSet              | R_GPT_PeriodSet                | R_GPT_PeriodSet              | Set period value provided                                       |
| 14 | R_TAU_InfoGet                | R_GPT_InfoGet                  | R_GPT_InfoGet                | Get timer information                                           |
| 15 | R_TAU_Start                  | R_GPT_Start                    | R_GPT_Start                  | Start timer                                                     |
| 16 | R_TAU_Stop                   | R_GPT_Stop                     | R_GPT_Stop                   | Stop timer                                                      |
| 17 | R_TAU_Close                  | R_GPT_Close                    | R_GPT_Close                  | Close timer module                                              |

## Verifying Operation ##
* Import, generate, and build the example project.
* Before running the example project, make sure [Hardware Connections](#hardware-connections) are completed.
* Open a serial terminal application (e.g., Tera Term) to view output log, configure the settings as shown below:
    * To make sure the received data shows properly, the user needs to set:
        * [Setup] -> [Terminal...] -> [New-line] -> Select [Receive: CR] & [Transmit: CR].
    * To echo back characters typed in Tera Term, the user needs to enable it through:
        * [Setup] -> [Terminal...] -> Check [Local echo].
    * The configuration parameters of the serial port on the serial terminal application:
        * Port: The port is provided by the J-Link On-Board.
        * Speed: 115200
        * Data: 8 bit
        * Parity: none
        * Stop bits: 1 bit
        * Flow control: none
* Debug or flash the EP to the RA board.
* The user selects the appropriate option in the EP menu to initiate the LIN example operation. For further details, please refer to the image below.

### The images below showcase the output log ###

Note: Execution results may vary depending on the supported features and hardware capabilities of each board. The following example shows the execution output on the FPB-RA0E2 (support SAU LIN) board:

**The EP information**

![The EP information](images/lin_ep_information.png "The EP information")

**The user selects the baud rate to change**: Ensure that both the Master and Slave boards are configured with the same baud rate.

![LIN baudrate configuration](images/lin_config_baudrate.png "LIN baudrate configuration")

**The user selects the frame ID to send to the slave**

![Master writes](images/lin_master_write.png "Master writes")

**The user selects the frame ID to request data from the slave**

![Master reads](images/lin_master_read.png "Master reads")

**This applies only to SAU LIN: To initiate Software Standby mode, the user inputs '2' on the slave board. To wake the slave device, the user inputs '4' on the master board.**

![LIN wakeup](images/lin_wakeup.png "LIN wakeup")

## Special Topics ##

### ID Filter Configuration for SCI LIN EP

This configuration ensures that received messages with a PID matching either the priority or secondary compare data are processed. The Priority Interrupt is an additional filtering layer that ensures critical messages are prioritized and passed through for further processing.

#### Read Transactions (Master Reads from Slave)

| **Frame ID** | **PID** | **Data**   |
|--------------|---------|------------|
| 0x10         | 0x50    | 0x01, 0x02 |
| 0x11         | 0x11    | 0x03, 0x04 |
| 0x12         | 0x92    | 0x05, 0x06 |
| 0x13         | 0xD3    | 0x07, 0x08 |

#### Write Transactions (Master Writes to Slave)

| **Frame ID** | **PID** | **Data**         |
|--------------|---------|------------------|
| 0x20         | 0x20    | 0x01, 0x02, 0x03 |
| 0x21         | 0x61    | 0x11, 0x12, 0x13 |
| 0x22         | 0xE2    | 0x21, 0x22, 0x23 |
| 0x23         | 0xA3    | 0x31, 0x32, 0x33 |

**PID** The Protected Identifier (PID) can be determined based on the LIN frame ID, as defined in the LIN Protocol Specification (Table of Valid Frame Identifiers).

#### Example of PID Matching

- **Priority Compare Data:** `0x20`
  - When the Priority Compare Data is set to `0x20`, received PID values that match `0x20` will be allowed through the filter.
  
- **Secondary Compare Data:** `0x50`
  - When the Secondary Compare Data is set to `0x50`, received PID values that match `0x50` will be allowed through the filter.

- **Compare Data Select:** "Both"
  - The filter first attempts to match the received PID with the Priority Compare Data (`0x20`). If no match is found, it then checks the Secondary Compare Data (`0x50`).

- **Priority Interrupt Bit:** `3`
  - This bit position is used to perform an additional filtering check to refine the selection of received messages.

- **For example, received PID:** `0x11`
  - **Priority Compare Data:** `0x20` (binary: `0010 0000`) is used for bit-level comparison at bit position 3 (`0`).

  - **Bit 3 Check:**
    - For `0x11` (`0001 0001`), bit 3 is `0`.
    - **Result:** The bit values match, allowing the identifier to pass through the filter.

### FPB-RA0E3 limitations

Due to the limited RAM size (2 KB), Serial Terminal is not supported on FPB-RA0E3.
