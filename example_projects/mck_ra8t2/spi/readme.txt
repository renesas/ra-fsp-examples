/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project demonstrates the typical use of the SPI HAL module APIs using SPI and DTC modules.
	The project is split into two EPs, spi_master and spi_slave, which run on two separate boards. Each EP
	configures the SPI module in Master or Slave mode. Once the modules are initialized and the SPI channel is
	configured, Master and Slave can transmit and receive data based on commands from the user sent through the
	terminal. SPI data transmission and reception are handled by the DTC module.

2. Hardware Requirements:
	Supported RA boards: EK-RA4L1, EK-RA2L2, FPB-RA2T1, MCK-RA8T2
	2 x Renesas RA boards.
	2 x USB cables for programming and debugging (USB cable type varies by board model).
	Some jumper wires.

3. Hardware Connections:
	Connect the USB debug port of each board to the host PC using an appropriate USB cable for EP programming and
	debugging.

	For EK-RA4L1:
		Board1 (Master)			Board2 (Slave)
		MISO0  P210 (J2:45)	-->	MISO0  P210 (J2:45)
		MOSI0  P211 (J2:43)	-->	MOSI0  P211 (J2:43)
		RSPCK0 P209 (J2:39)	-->	RSPCK0 P209 (J2:39)

	For EK-RA2L2:
		Board1 (Master)			Board2 (Slave)
		MISO0  P100 (J2:39)	-->	MISO0  P100 (J2:39)
		MOSI0  P101 (J2:38)	-->	MOSI0  P101 (J2:38)
		RSPCK0 P102 (J2:37)	-->	RSPCK0 P102 (J2:37)

	For FPB-RA2T1:
		Board1 (Master)			Board2 (Slave)
		MISO0  P100 (J4:12)	-->	MISO0  P100 (J4:12)
		MOSI0  P101 (J4:11)	-->	MOSI0  P101 (J4:11)
		RSPCK0 P102 (J4:10)	-->	RSPCK0 P102 (J4:10)

	For MCK-RA8T2:
		Board1 (Master)			Board2 (Slave)
		MISO0  P609 (CN2:7)	-->	MISO0  P609 (CN2:7)
		MOSI0  P115 (CN2:6)	-->	MOSI0  P115 (CN2:6)
		RSPCK0 P610 (CN2:5)	-->	RSPCK0 P610 (CN2:5)

4. Verifying Operation:
	To run this example project, the user needs to import and build the spi_master and spi_slave EPs.
	Then, follow the instructions below to observe the EP operation:

	a. Connect Board1 and Board2 to the host PC via two appropriate USB cables.

	b. Download the spi_master EP to Board1 to run in Master mode.
	   Download the spi_slave EP to Board2 to run in Slave mode.

	c. Connect Board1 to Board2 as described in the "Hardware Connections" section.

	d. Open a serial terminal application for each board (see Note 4) to see the output status.
	   It is important to note that the user must select the same option from the EP menu for both Board1
	   and Board2. Start the operation on the Slave board first, then on the Master board.

	e. For selecting the Write and Read operation, press "1":
		- The user needs to enter an input message to Board1.
		- The transmitted/received or any error message will be displayed on the serial terminal.

	f. For selecting the WriteRead operation, press "2":
		- The user needs to enter an input message to Board1.
		- The transmitted/received or any error message will be displayed on the serial terminal.

	g. For selecting the Exit operation, press "3":
		- Board1 and Board2 close the SPI module and stop the EP here.
		- Restart both boards to run the EP again.

Note:
1) By default, the user is expected to enter data that is less than 64 bytes in size, including the end-of-line
   character. As SPI bit width is set to 32 bits, each 4 bytes of user data input will be transferred in single SPI
   transmission.

2) Operation is not guaranteed for any user input value other than integer, char (e.g., float, special char)
   through the terminal.

3) The user cannot change the configuration from Master to Slave at run time.
   The spi_master EP has Master configuration settings and runs in Master mode.
   The spi_slave EP has Slave configuration settings and runs in Slave mode.

4) To view output logs on a serial terminal application (e.g., Tera Term), configure the settings as shown below:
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
