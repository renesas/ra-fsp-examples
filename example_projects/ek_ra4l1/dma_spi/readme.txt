/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project demonstrates the typical use of the SPI HAL module APIs using SPI and DMAC modules.
	The project is split into two EPs, dma_spi_master and dma_spi_slave, which run on two separate boards. Each
	EP configures one DMA support SPI channel in Master or Slave mode. Once the modules are initialized and the
	SPI channel is configured, Master and Slave can transmit and receive data based on commands from the user
	sent through the terminal. SPI data is transmitted and received via the DMAC module.

2. Hardware Requirements:
	Supported RA boards: EK-RA4L1.
	2 x Renesas RA boards.
	2 x USB cables for programming and debugging (USB cable type varies by board model).
	3 x Jumper wires.

3. Hardware Connections:
	Connect the USB debug port of each board to the host PC using an appropriate USB cable for EP programming and
	debugging.

	For EK-RA4L1:
		Board1 (Master)			Board2 (Slave)
		P210 MISO0  (J2:45)	-->	P210 MISO0  (J2:45)
		P211 MOSI0  (J2:43)	-->	P211 MOSI0  (J2:43)
		P209 RSPCK0 (J2:39)	-->	P209 RSPCK0 (J2:39)

4. Verifying Operation:
	To run this example project, import and build the dma_spi_master and dma_spi_slave EPs.
	Then, follow the instructions below to observe the EP operation:

	a. Connect Board1 and Board2 to the host PC via two appropriate USB cables.

	b. Download the dma_spi_master EP to Board1 to run as Master.
	   Download the dma_spi_slave EP to Board2 to run as Slave.

	c. Connect Board1 to Board2 as described in the "Hardware Connections" section.

	d. Open a serial terminal application for each board (see Note 6) to see the output status of the
	   Example Projects for Master and Slave.

	e. For selecting the Write and Read operation, press "1" on both boards (start with the Slave board):
		- The user needs to enter an input message to Board1 (Master).
		- The transmitted/received messages are displayed on the serial terminals.

	f. For selecting the WriteRead operation, press "2" on both boards (start with the Slave board):
		- The user needs to enter an input message to Board1 (Master).
		- Both transmitted/received messages are displayed on the serial terminals.

	g. For selecting the Exit operation, press "3":
		- Board1/Board2 closes the SPI.

Note:
1) The user is expected to enter data that is less than 64 bytes in size, including the end-of-line character.

2) As SPI bit width is set to 32 bits, each 4 bytes of user data input will be transferred in single SPI transmission.

3) The user cannot change the configuration from Master to Slave at run time.
   The dma_spi_master EP has Master configuration settings and runs in Master mode.
   The dma_spi_slave EP has Slave configuration settings and runs in Slave mode.

4) Select the same operation on both boards. Start the operation on the Slave board first, then on the Master board.

5) Operation is not guaranteed for any user input value other than integer, char (e.g., float, special char)
   through the terminal.

6) To view output logs on a serial terminal application (e.g., Tera Term), configure the settings as shown below:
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
