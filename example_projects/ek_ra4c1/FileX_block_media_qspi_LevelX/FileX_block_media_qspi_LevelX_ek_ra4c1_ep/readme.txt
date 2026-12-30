/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project demonstrates how to use FileX Block Media QSPI with LevelX on Renesas RA MCUs.
	The project performs various file operations (open, close, read, write, format, and erase) and adds
	timestamps to files on the QSPI flash, based on user input from the terminal. Status information and
	error messages are displayed on the terminal.

2. Hardware Requirements:
	Supported RA boards: EK-RA4M2, EK-RA4M3, EK-RA6E2, EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA4L1, EK-RA4C1.
	1 x Renesas RA board.
	1 x USB cable for programming and debugging (USB cable type varies by board model).
	1 x Host PC.

3. Hardware Connections:
	Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and
	debugging.

     	For EK-RA6E2:
		Connect jumper J35 pins.

	For EK-RA4L1:
		Connect jumper J15 pins.
		E1 must be closed.

	For EK-RA4C1:
		The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3 and turn OFF SW4-4 to use
		the on-board debug functionality.

Note:
1) EK-RA6E2 board uses the onboard Adesto AT25SF128A QSPI flash.

2) Format the QSPI flash before performing any operation.

3) The example project writes 10 KB of predefined data. The user can modify the amount of data written
   by changing the WRITE_ITEM_SIZE macro in the application code.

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
