**Note :** MD file is common for both i3c_master and i3c_slave EPs.

# Introduction #
This example project demonstrates the typical use of the I3C Driver on Renesas RA MCUs based on Renesas FSP. The I3C Master on RA board demonstrates operations associated with an I3C slave running on another RA board. Once initialization is successful, I3C Master device assigns slave address to I3C slave device through DAA (Dynamic Address Assignment) using I3C Common Command Code (CCC). Once Dynamic Address Assignment is completed, the Master EP performs write/read operations, and displays slave device information based on user input. If the on-board switch is pressed on the slave side, it will initiate an IBI transfer request. Error and info messages will be printed on the terminal. Refer **[LED Status](#led-status)** section for LED observation.

Note: EK-RA8D1, EK-RA8P1, EK-RA8D2, EK-RA8M2, EK-RA8T2, EK-RA8P1 V2 boards support I3C HDR-DDR mode. The Master EP can perform write/read operations both in the SDR mode and HDR-DDR mode.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) 
for general information on example projects and [readme.txt](./readme.txt) for specifics of operation.

## Required Resources ## 
To build and run the I3C example project, the following resources are needed.

### Software ###
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e2 studio: Version 2026-10.1
* LLVM Embedded Toolchain for ARM: Version 22.1.0
* Terminal Console Application: Tera Term or a similar application

Refer to the software required section in [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf)

### Hardware ###
* Supported RA boards: EK-RA2E2, EK-RA4E2, EK-RA6E2, MCK-RA4T1, MCK-RA6T3, EK-RA8M1, EK-RA8D1, EK-RA4L1, EK-RA2L2, EK-RA8P1, EK-RA8D2, EK-RA8M2, EK-RA8T2, EK-RA8P1 V2, FPB-RA4E2, FPB-RA6E2.
	* 2 x Renesas RA boards.
	* 2 x USB cables for programming and debugging (USB cable type varies by board model).
	* Some jumper wires.
	* 1 x Resistor (1 kΩ, 3.9 kΩ, or 4.7 kΩ) for the SDA pull-up.
		* EK-RA8P1, EK-RA8D2, EK-RA8M2, EK-RA8T2, EK-RA8P1 V2, FPB-RA4E2, FPB-RA6E2: No external 3.3 V pull-up resistor is required.
		* EK-RA8M1, EK-RA8D1, EK-RA4L1, EK-RA2L2: Use a 1 kΩ resistor.

### Hardware Connections ###
* Connect USB debug ports of the two RA boards to USB ports of the host PC using two appropriate USB cables for EP programming and debugging.

* The jumper wires are required to establish loop back connection along I3C lines across the board with pins as mentioned below:  
	For EK-RA2E2:

		Master Board                         Slave Board
		-------------                        ------------
		SDA0 P401                ---->       SDA0 P401
		SCL0 P400                ---->       SCL0 P400
		Common GND

	For EK-RA4E2, EK-RA6E2:

		Master Board                         Slave Board
		-------------                        ------------
		I3C_SDA P101             ---->       I3C_SDA P101
		I3C_SCL P100             ---->       I3C_SCL P100
		Common GND

	For MCK-RA4T1, MCK-RA6T3:

		Master Board                         Slave Board
		-------------                        ------------
		I3C_SDA P101 (TP-16)     ---->       I3C_SDA P101 (TP-16)
		I3C_SCL P100 (TP-17)     ---->       I3C_SCL P100 (TP-17)
		Common GND

	For EK-RA8M1:

		Master Board                         Slave Board
		-------------                        ------------
		I3C_SDA0 (J27:2)          ---->      I3C_SDA0 (J27:2)
		I3C_SCL0 (J27:1)          ---->      I3C_SCL0 (J27:1)
		Common GND
		
	For EK-RA8D1:

		Master Board                         Slave Board
		-------------                        ------------
		I3C_SDA0 P401             ---->      I3C_SDA0 P401
		I3C_SCL0 P400             ---->      I3C_SCL0 P400
		Common GND

    For EK-RA4L1:

		Master Board                         Slave Board
		-------------                        ------------
		I3C_SDA0 P401 (J4:5)      ---->      I3C_SDA0 P401 (J4:5)
		I3C_SCL0 P400 (J4:6)      ---->      I3C_SCL0 P400 (J4:6)
		Common GND

	For EK-RA2L2:

		Master Board                         Slave Board
		-------------                        ------------
		I3C_SDA0 P401 (J1:9)      ---->      I3C_SDA0 P401 (J1:9)
		I3C_SCL0 P400 (J1:8)      ---->      I3C_SCL0 P400 (J1:8)
		Common GND

	For EK-RA8P1, EK-RA8D2, EK-RA8M2, EK-RA8T2, EK-RA8P1 V2:

		Master Board                         Slave Board
		-------------                        ------------
		I3C_SDA0 P401 (J24:9)     ---->      I3C_SDA0 P401 (J24:9)
		I3C_SCL0 P400 (J24:10)    ---->      I3C_SCL0 P400 (J24:10)
		Common GND

	For FPB-RA4E2:

		Master Board                         Slave Board
		-------------                        ------------
		I3C_SDA0 P101 (J1:9)      ---->      I3C_SDA0 P101 (J1:9)
		I3C_SCL0 P100 (J1:10)     ---->      I3C_SCL0 P100 (J1:10)
		Common GND

	For FPB-RA6E2:

		Master Board                         Slave Board
		-------------                        ------------
		I3C_SDA0 P101 (J1:9)      ---->      I3C_SDA0 P101 (J1:9)
		I3C_SCL0 P100 (J1:10)     ---->      I3C_SCL0 P100 (J1:10)
		Common GND

### Hardware Configurations ###

* For EK-RA8M1: Install jumper J61 to enable I3C.

* For EK-RA8D1: Set the configuration switches (SW1) as below to avoid potential failures.

	| SW1-1 PMOD1 | SW1-2 TRACE | SW1-3 CAMERA | SW1-4 ETHA | SW1-5 ETHB | SW1-6 GLCD | SW1-7 SDRAM | SW1-8 I3C |
	|-------------|-------------|--------------|------------|------------|------------|-------------|-----------|
	| OFF | OFF | OFF | OFF | OFF | OFF | OFF | OFF |

* For EK-RA4L1: The user needs to turn OFF S4-5 to enable I3C function.

* For EK-RA8P1: The user needs to turn ON SW4-5 to use P401, P400 on J24 for I3C function.

* For EK-RA8D2: The user needs to turn ON S4-5 to use P401, P400 on J24 for I3C function.

* For EK-RA8M2: The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.

* For EK-RA8T2: The user must set the configuration switches (SW6 and SW4) as below to use the on-board debug functionality.
	| SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |
	|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:------:|
	|  OFF  |  OFF  |  OFF  |  OFF  |  ON   |  OFF  |  ON   |  ON   |  ON   |  ON    |

	| SW4-1 | SW4-2 | SW4-3 | SW4-4 | SW4-5 | SW4-6 | SW4-7 | SW4-8 |
	|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|
	|  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |

* For EK-RA8P1 V2:
	* The user needs to turn ON SW4-5 to use P401, P400 on J24 for I3C function.
	* The user must set the configuration switches (SW6) as below to use the on-board debug functionality.

		| SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |
		|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:------:|
		|  OFF  |  OFF  |  OFF  |  OFF  |  ON   |  OFF  |  ON   |  ON   |  ON   |   ON   |

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
- [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
- [FSP Known Issues](https://github.com/renesas/fsp/issues)

# Project Notes #

## System Level Block Diagram ##
 High level block diagram

![I3C](images/i3c_high_level_design.jpg "High Level Block Diagram")

## FSP Modules Used ##
List of important modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage | Searchable Keyword |
|-------------|-----------------------------------------------|-----------------------------------------------|
| I3C | Driver for the I3C peripheral to demonstrate Master and Slave mode. | i3c |
| AGT | Driver for the AGT peripheral is used for demonstrating timeout condition. | agt |
| ICU | The external_irq interface is for configuring interrupts to fire when a trigger condition is detected on an external IRQ pin. | icu |

## Module Configuration Notes ##
This section describes FSP Configurator properties which are important or different from those selected by default. 

**I3C Master Configuration properties**
|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Common > Slave Support | Enabled | Disabled | As only master mode is required, disable slave support to decrease code size. |
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Module g_i3c0 I3C (r_i3c) > Bitrate Settings > Standard Mode > Push-Pull > Logic High Period (ns) | 167 | 45 | Set 45ns as the Logic High Period of SCL during Standard Mode Push-Pull transfers. |
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Module g_i3c0 I3C (r_i3c) > Bitrate Settings > Standard Mode > Push-Pull > Frequency | 3400000 | 12500000 | Set 12.5MHz as the frequency of SCL during Standard Mode Push-Pull transfers. |
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Module g_i3c0 I3C (r_i3c) > Master Mode > ACK Hot-Join Requests | Disabled | Enabled | Enable Hot-Join Requests acknowledgment. If a Hot-Join event is received, then the master will initiate the dynamic address assignment. |
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Module g_i3c0 I3C (r_i3c) > Master Mode > Notify Rejected Hot-Join Requests | Disabled | Enabled | Generate a callback when an IBI Hot-Join Request is rejected. |
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Module g_i3c0 I3C (r_i3c) > Master Mode > Notify Rejected Mastership Requests | Disabled | Enabled | Generate a callback when an IBI Mastership Request is rejected. |
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Module g_i3c0 I3C (r_i3c) > Master Mode > Notify Rejected Interrupt Requests | Disabled | Enabled | Generate a callback when an IBI Interrupt Request is rejected. |  
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Module g_i3c0 I3C (r_i3c) > Device Type | Slave | Main Master | Set the role of the I3C instance on the I3C bus. |

**I3C Slave Configuration properties**
|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Common > Master Support | Enable | Disable | If only slave mode is required, disable master support to decrease code size. |
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Module g_i3c0 I3C (r_i3c) > Slave Mode > Command Response Info > ENEC/DISEC > In-Band Interrupts | Disabled | Enabled | Enable the In-Band Interrupts capability, so that the slave should issue IBI requests. |
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Module g_i3c0 I3C (r_i3c) > Slave Mode > Command Response Info > ENEC/DISEC > Hot-Join Requests | Disabled | Enabled | Enable the Hot-Join Requests capability, so that the slave should issue Hot-Join requests. |
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Module g_i3c0 I3C (r_i3c) > Slave Mode > Command Response Info > SETMWL/GETMWL > Max Write Length | 65535 | 64 | Set the Device Max Write Length. In this EP, the write buffer is 64-byte. |
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Module g_i3c0 I3C (r_i3c) > Slave Mode > Command Response Info > SETMRL/GETMRL > Max Read Length | 65535 | 64 | Set the Device Max Read Length. In this EP, the read buffer is 64-byte. |
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Module g_i3c0 I3C (r_i3c) > Slave Mode > Command Response Info > SETMRL/GETMRL > Max IBI Payload Length | 0 | 32 | Set the Device Max IBI Payload Length. In this EP, the IBI read buffer is 32-byte. |
| configuration.xml > Stacks > g_i3c0 I3C (r_i3c) > Properties > Settings > Property > Module g_i3c0 I3C (r_i3c) > Device Type | Slave | Slave | Set the role of the I3C instance on the I3C bus. |

The table below lists the FSP provided API used at the application layer by this example project.  
| API Name    | Usage                                                                          |
|-------------|--------------------------------------------------------------------------------|
| R_I3C_Open | This API is used to open the I3C instance. |
| R_I3C_DeviceCfgSet | This API is used to set the configuration for this device. |
| R_I3C_MasterDeviceTableSet | This API is used to configure an entry in the master device table. |
| R_I3C_Enable | This API is used to enable the I3C device. |
| R_I3C_IbiRead | This API is used to set the read buffer for storing received IBI data. Used in only master mode. |
| R_I3C_DynamicAddressAssignmentStart | This API is used to start the Dynamic Address Assignment Process. |
| R_I3C_Write | This API is used to set the write buffer for the transfer. In master mode, start the transfer. |
| R_I3C_Read | This API is used to set the read buffer for the transfer. In master mode, start the transfer. |
| R_I3C_SlaveStatusSet | This API is used to set the status returned to the master in response to a GETSTATUS command. |
| R_I3C_IbIWrite | This API is used to initiate an IBI write operation. Used in only Slave mode. |
| R_I3C_Close | This API is used to close the I3C instance. |
| R_AGT_Open | This API is used to initialize the AGT module instance. |
| R_AGT_Stop | This API is used to stop the timer. |
| R_AGT_Reset | This API is used to reset the counter value. |
| R_AGT_Start | This API is used to start timer. |
| R_AGT_Close | This API is used to close the AGT module instance. |
| R_ICU_ExternalIrqOpen | This API is used to prepare an external IRQ pin for operation. |
| R_ICU_ExternalIrqEnable | This API is used to enable external interrupt for specified channel at NVIC. |
| R_ICU_ExternalIrqClose | This API is used to close the external interrupt channel. |
| R_IOPORT_PinRead | This API is used to read the current status of GPIO Pin. |
| R_IOPORT_PinWrite | This API is used to write the value on GPIO Pin. |

## Verifying Operation ##
1. Import, generate and build both i3c_master and i3c_slave EPs in different workspaces. Before running the example project, make sure hardware connections are done on both Master and Slave sides.
2. Download i3c_master EP to one RA MCU and run the project.
3. Download i3c_slave EP to another RA MCU and run the project.
4. Now open a serial terminal application (e.g., Tera Term) and connect to the Master board. Then, open another terminal and connect to the Slave board.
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
5. The user can perform Menu option operations on the Master side and check corresponding results for the Master and Slave EPs on the respective terminal application.
6. Also on slave side the user can perform IBI transfer request using on-board push button (SW2) and verify result on the terminal.
	* For MCK-RA4T1/MCK-RA6T3: The user needs to use toggle switch (S1) instead.
	* For FPB-RA4E2/FPB-RA6E2: The user needs to use on-board push button (S1) instead.

The images below showcase the I3C Master output on the terminal:

![I3C Master banner snapshot](images/i3c_master_banner_info.jpg "Banner Info")

![I3C Master menu snapshot](images/i3c_master_menu.jpg "Menu")

![I3C Master init DDA snapshot](images/i3c_master_init_DAA.jpg "Initialize DDA")
 
![I3C Display slave info snapshot](images/i3c_master_display_slave_info.jpg "display slave info")
 
![I3C Master write/read in SDR mode snapshot](images/i3c_master_write_read_sdr_mode.jpg "Write/Read in SDR mode")

![I3C Master write/read in HDR-DDR mode snapshot](images/i3c_master_write_read_hdr_ddr_mode.jpg "Write/Read in HDR-DDR mode")

![I3C Master IBI receive](images/i3c_master_ibi_receive.jpg "IBI receive")

The images below showcase the I3C Slave output on the terminal:

![I3C Slave banner snapshot](images/i3c_slave_banner_info.jpg "Banner Info")

![I3C Slave dynamic address snapshot](images/i3c_slave_dynamic_address.jpg "Dynamic address")

![I3C Slave write/read in SDR mode snapshot](images/i3c_slave_write_read_sdr_mode.jpg "Write/Read in SDR mode")

![I3C Slave write/read in HDR-DDR mode snapshot](images/i3c_slave_write_read_hdr_ddr_mode.jpg "Write/Read in HDR-DDR mode")

![I3C Slave IBI transfer request snapshot](images/i3c_slave_ibi_transfer_request.jpg "IBI transfer request")

## LED Status ##
The observations of the LED operation on the slave board are as follows:
* For MCK-RA4T1, MCK-RA6T3, FPB-RA4E2 and FPB-RA6E2:
	* When the Dynamic Address Assignment completes, both onboard LED1 and LED2 status will be toggled.
	* When the writing transfer completes, the onboard LED1 status will be toggled.
	* When the reading transfer completes, the onboard LED2 status will be toggled.
	* When the IBI writing transfer completes, the onboard LED1 status will be toggled.

* For all other supported boards:
	* When the Dynamic Address Assignment completes, the onboard LED1 status will be toggled.
	* When the writing transfer completes, the onboard LED2 status will be toggled.
	* When the reading transfer completes, the onboard LED3 status will be toggled.
	* When the IBI writing transfer completes, the onboard LED2 status will be toggled.
