/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project demonstrates the basic functionality of NetX Duo FTP Server with an Ethernet driver
	on Renesas RA MCUs based on Renesas FSP using Azure RTOS. After the FTP Server is created, the user can
	communicate with it from an FTP Client machine. On successful completion of each operation, the success
	status is displayed on the terminal. Error and info messages will be printed on the terminal.

2. Software Requirements:
	Renesas Flexible Software Package (FSP): Version 6.7.0
	e2 studio: Version 2026-10.1
	Terminal Console Application: Tera Term or a similar application
	LLVM Embedded Toolchain for ARM: Version 22.1.0

3. Hardware Requirements:
	Supported RA boards: EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA8M1, EK-RA8D1, EK-RA8D2, EK-RA8M2, EK-RA8P1,
	                     EK-RA8T2.
	1 x Renesas RA board.
	1 x USB cable for programming and debugging (USB cable type varies by board model).
	2 x Ethernet/LAN cables (Ethernet cable CAT5/6).
	1 x Ethernet switch.
	1 x Linux machine, Raspberry Pi, or Windows PC to run as FTP Client.

4. Hardware Connections:
	For EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA8M1, EK-RA8D1:
		Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming
		and debugging.
		Connect Ethernet port of the RA board to Ethernet switch/router via a LAN cable.
		Connect Ethernet port of the Linux machine/Raspberry Pi/Windows PC to Ethernet switch/router
		via a LAN cable.

	For EK-RA8P1, EK-RA8D2, EK-RA8M2:
		Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming
		and debugging.
		Connect Ethernet port (J15) of the RA board to Ethernet switch/router via a LAN cable.
		Connect Ethernet port of the Linux machine/Raspberry Pi/Windows PC to Ethernet switch/router
		via a LAN cable.

	For EK-RA8T2:
		Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming
		and debugging.
		Connect Ethernet port 0 (J15) of the RA board to Ethernet switch/router via a LAN cable.
		Connect Ethernet port of the Linux machine/Raspberry Pi/Windows PC to Ethernet switch/router
		via a LAN cable.

5. Hardware Configurations:
	For EK-RA8D1: Set the configuration switches (SW1) as below to avoid potential failures.
		+-------------+-------------+--------------+------------+------------+------------+-------------+-----------+
		| SW1-1 PMOD1 | SW1-2 TRACE | SW1-3 CAMERA | SW1-4 ETHA | SW1-5 ETHB | SW1-6 GLCD | SW1-7 SDRAM | SW1-8 I3C |
		+-------------+-------------+--------------+------------+------------+------------+-------------+-----------+
		|     OFF     |     OFF     |      OFF     |     OFF    |     ON     |     OFF    |     OFF     |     OFF   |
		+-------------+-------------+--------------+------------+------------+------------+-------------+-----------+
		CAUTION: Do not enable SW1-4 and SW1-5 together.

	For EK-RA8M1: Remove jumper J61 to enable Ethernet B.

	For EK-RA8P1: Set the configuration switches (SW4) as below to avoid potential failures.
		+------------------+------------------+-----------------+------------------+----------------+----------------+------------------+------------------+
		| SW4-1 PMOD1_SEL0 | SW4-2 PMOD1_SEL1 |    SW4-3 OSPI   |   SW4-4 ARDUINO  |    SW4-5 I3C   |    SW4-6 MIPI  | SW4-7 USBFS_ROLE | SW4-8 USBHS_ROLE |
		+------------------+------------------+-----------------+------------------+----------------+----------------+------------------+------------------+
		|       OFF        |       OFF        |       OFF       |       OFF        |      OFF       |      OFF       |       OFF        |       OFF        |
		+------------------+------------------+-----------------+------------------+----------------+----------------+------------------+------------------+

	For EK-RA8D2: Set the configuration switches (SW4) as below to avoid potential failures.
		+-------------+-------------+----------------+------------------------+-----------+------------+-------------+-------------+
		| SW4-1 PMOD1 | SW4-2 PMOD1 | SW4-3 Octo-SPI | SW4-4 Arduino/mikroBUS | SW4-5 I3C | SW4-6 MIPI | SW4-7 USBFS | SW4-8 USBHS |
		+-------------+-------------+----------------+------------------------+-----------+------------+-------------+-------------+
		|     OFF     |     OFF     |      OFF       |          OFF           |    OFF    |    OFF     |     OFF     |     OFF     |
		+-------------+-------------+----------------+------------------------+-----------+------------+-------------+-------------+

	For EK-RA8M2:
		The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2,
		3-4, 5-6, 7-8 to use the on-board debug functionality.

	For EK-RA8T2:
		The user must set the configuration switches (SW6 and SW4) as below to use the on-board debug
		functionality and enable Ethernet 0.
		+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+
		| SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |
		+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+
		|  OFF  |  OFF  |  OFF  |  OFF  |  ON   |  OFF  |  ON   |  ON   |  ON   |   ON   |
		+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+

		+-------------+-------------+------------+------------+------------+------------+-------------+-------------+
		| SW4-1 PMOD1 | SW4-2 PMOD1 | SW4-3 CAN0 | SW4-4 CAN1 | SW4-5 PMIC | SW4-6 ETH0 | SW4-7 USBFS | SW4-8 RS485 |
		+-------------+-------------+------------+------------+------------+------------+-------------+-------------+
		|     OFF     |     OFF     |     OFF    |     OFF    |     OFF    |     OFF    |     OFF     |      OFF    |
		+-------------+-------------+------------+------------+------------+------------+-------------+-------------+

Note:
1) The project is expected that user should use necessary network set up and user need to run FTP Client by
   passing FTP Server IP address which is set in configurator property of g_ip0 Azure RTOS NetX Duo IP
   Instance -> IPv4 Address as per their network environment.
   FTP Server IP: if it's a home/close network user can use 192.168.0.x where x represent any available IP
                  address on network.
   FTP Client   : For FTP Client use PC command prompt with default FTP utility(available in both windows and Linux)
                  which will act as FTP Client and the PC should be running in the same network environment.
   For establishing connection with FTP Server using FTP Client, user should wait for message
   "FTP Server started and ready to use!" on the terminal.

2) On RA MCUs with TrustZone, IDAU boundaries are programmed by this project due to the use of Ethernet and EDMAC
   peripherals. Consequently, it is necessary to connect the serial programming interface to meet this requirement.

3) To view output logs on a serial terminal application (e.g., Tera Term), configure the settings as shown below:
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

4) To check a file after it is sent or created, input the file name to the terminal to view the data content of the file.
   The EP prints the first 40 bytes of the file. If the file name is wrong, the files in the directory are printed.
