/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project demonstrates the basic functionality of AWS HTTPS client library with Ethernet driver on
	Renesas RA MCUs based on Renesas FSP using FreeRTOS. AWS client is used to connect to HTTPS Adafruit server which
	is cloud platform. On successful connection, menu is displayed enabling user to send GET, PUT, POST requests to
	Adafruit server. On POST/PUT request, MCU Die temperature is read via (using) ADC and uploaded to server.
	On GET request, the last MCU die temperature data is read from the Adafruit server. The status and
	responses of the requests made to server are displayed on the serial terminal.

	Note: After the initial successful connection, the user should run the POST request first and then the GET
	      request prior to running the PUT request.

2. Software Requirements:
	Renesas Flexible Software Package (FSP): Version 6.7.0
	e2 studio: Version 2026-10.1
	Terminal Console Application: Tera Term or a similar application
	LLVM Embedded Toolchain for ARM: Version 22.1.0

3. Hardware Requirements:
	Supported RA boards: EK-RA6M3, EK-RA6M5, EK-RA8M1, EK-RA8D1, MCK-RA8T1, EK-RA8P1, EK-RA8D2, EK-RA8M2,
			     EK-RA8T2, EK-RA8P1 V2.
	1 x Renesas RA board.
	1 x USB cable for programming and debugging (USB cable type varies by board model).
	1 x LAN cable.
	1 x Ethernet switch.

4. Hardware Connections:
	Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming
	and debugging.

	Connect RA board Ethernet port to the Ethernet switch/router via a LAN cable.

	Note:
	- The Switch should have WAN connection to communicate the server over internet and connect to the router
	  which is connected to the Internet.
	- For EK-RA8T2: By default, using Ethernet port 0 (J15).

5. Hardware Configurations:
	- For EK-RA8D1: Set the configuration switches (SW1) as below to avoid potential failures.
	+-------------+-------------+--------------+------------+------------+------------+-------------+-----------+
	| SW1-1 PMOD1 | SW1-2 TRACE | SW1-3 CAMERA | SW1-4 ETHA | SW1-5 ETHB | SW1-6 GLCD | SW1-7 SDRAM | SW1-8 I3C |
	+-------------+-------------+--------------+------------+------------+------------+-------------+-----------+
	|     OFF     |      OFF    |      OFF     |     OFF    |     ON     |      OFF   |      OFF    |     OFF   |
	+-------------+-------------+--------------+------------+------------+------------+-------------+-----------+
	CAUTION: Do not enable SW1-4 and SW1-5 together.

	- For EK-RA8M1: Remove jumper J61 to enable Ethernet B.

	- For EK-RA8P1: Set the configuration switches (SW4) as below to avoid potential failures.
	+------------------+------------------+-----------------+------------------+----------------+----------------+------------------+------------------+
	| SW4-1 PMOD1_SEL0 | SW4-2 PMOD1_SEL1 |    SW4-3 OSPI   |   SW4-4 ARDUINO  |    SW4-5 I3C   |    SW4-6 MIPI  | SW4-7 USBFS_ROLE | SW4-8 USBHS_ROLE |
	+------------------+------------------+-----------------+------------------+----------------+----------------+------------------+------------------+
	|       OFF        |       OFF        |       OFF       |       OFF        |      OFF       |      OFF       |       OFF        |       OFF        |
	+------------------+------------------+-----------------+------------------+----------------+----------------+------------------+------------------+

	- For EK-RA8D2: Set the configuration switches (SW4) as below to avoid potential failures.
	+-------------+-------------+----------------+------------------------+-----------+------------+-------------+-------------+
	| SW4-1 PMOD1 | SW4-2 PMOD1 | SW4-3 Octo-SPI | SW4-4 Arduino/mikroBUS | SW4-5 I3C | SW4-6 MIPI | SW4-7 USBFS | SW4-8 USBHS |
	+-------------+-------------+----------------+------------------------+-----------+------------+-------------+-------------+
	|     OFF     |     OFF     |      OFF       |          OFF           |    OFF    |    OFF     |     OFF     |     OFF     |
	+-------------+-------------+----------------+------------------------+-----------+------------+-------------+-------------+

	- For EK-RA8M2: The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3,
	  and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.

	- For EK-RA8T2: The user must set the configuration switches (SW6 and SW4) as below to use the on-board
	  debug functionality and enable Ethernet 0.
	+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+
	| SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |
	+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+
	|  OFF  |  OFF  |  OFF  |  OFF  |  ON   |  OFF  |  ON   |  ON   |  ON   |   ON   |
	+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+

	+-------+-------+-------+-------+-------+-------+-------+-------+
	| SW4-1 | SW4-2 | SW4-3 | SW4-4 | SW4-5 | SW4-6 | SW4-7 | SW4-8 |
	+-------+-------+-------+-------+-------+-------+-------+-------+
	|  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |
	+-------+-------+-------+-------+-------+-------+-------+-------+

	- For EK-RA8P1 V2: The user must set the configuration switches (SW6 and SW4) as below to use the on-board
	  debug functionality and enable OSPI.
	+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+
	| SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |
	+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+
	|  OFF  |  OFF  |  OFF  |  OFF  |  ON   |  OFF  |  ON   |  ON   |  ON   |   ON   |
	+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+

	+-------+-------+-------+-------+-------+-------+-------+-------+
	| SW4-1 | SW4-2 | SW4-3 | SW4-4 | SW4-5 | SW4-6 | SW4-7 | SW4-8 |
	+-------+-------+-------+-------+-------+-------+-------+-------+
	|  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |
	+-------+-------+-------+-------+-------+-------+-------+-------+

Note:
1) On RA MCUs with TrustZone, IDAU boundaries are programmed by this project due to the use of Ethernet and EDMAC
   peripherals. Consequentially, it is necessary to connect the serial programming interface to meet this requirement.

2) To view output logs on a serial terminal application (e.g., Tera Term), configure the settings as shown below:
	a. To make sure the received data shows properly, the user needs to set:
		[Setup] -> [Terminal...] -> [New-line] -> Select [Receive: CR] & [Transmit: CR].

	b. To echo back characters typed in Tera Term, the user needs to enable it through:
		[Setup] -> [Terminal...] -> Check [Local echo].

	c. The configuration parameters of the serial port on the serial terminal application:
		Port: The port is provided by the J-Link On-Board.
		Speed: 115200
		Data: 8 bit
		Parity: none
		Stop bits: 1 bit
		Flow control: none
