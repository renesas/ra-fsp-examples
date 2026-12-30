/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project demonstrates basic functionalities of LittleFS for external flash (e.g., SPI, OSPI, QSPI)
	on the RA MCU. The project performs various file system operations based on the user's selection from the menu
	options, such as erase entire flash, erase 32 KB flash, format file system, directory management (create, get
	properties, delete), and file management (create, write, read, delete). The terminal application is used as
	the user interface. The menu options and system messages (errors and information messages) are displayed on
	the terminal application during the execution of the project.

2. Hardware Requirements:
	Supported RA boards: EK-RA4C1, EK-RA4M2, EK-RA4M3, EK-RA6E2, EK-RA6M3, EK-RA6M3G, EK-RA6M4, EK-RA6M5.
	1 x Renesas RA board.
	1 x USB cable for programming and debugging (USB cable type varies by board model).

3. Hardware Connections:
	Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and
	debugging.

	For EK-RA4C1:
		The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3 and turn OFF SW4-4 to use
		the on-board debug functionality.

	For EK-RA6E2:
		Close jumper J35 to enable the QSPI Flash.

4. Software Configurations:
	By default, to create an empty file or open an existed file with malloc
		LittleFS | Use Malloc        : Enabled
		BSP 	 | Heap size (bytes) : 0x400

	To create an empty file or open an existed file without malloc
		LittleFS | Use Malloc        : Disabled
		BSP 	 | Heap size (bytes) : 0

5. Verifying Operation:
	a. Import, generate, and build the example project.
	b. Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming
	   and debugging.
	c. Open a serial terminal application (e.g., Tera Term) to view output log, configure the settings as
	   shown below:
		To make sure the received data shows properly, the user needs to set:
			[Setup] -> [Terminal...] -> [New-line] -> Select [Receive: CR] & [Transmit: CR].

		To echo back characters typed in Tera Term, the user needs to enable it through:
			[Setup] -> [Terminal...] -> Check [Local echo].

		The configuration parameters of the serial port on the serial terminal application:
			Port: The port is provided by the J-Link On-Board.
			Speed: 115200
			Data: 8 bit
			Parity: none
			Stop bits: 1 bit
			Flow control: none
	d. Debug or flash the example project to the RA board.
	e. After the main menu is displayed on the serial terminal application, the user selects options to perform file
	   system management as desired.
		Type '1' and enter to select flash operations menu.
			Type '1' and enter to erase the entire flash.
			Type '2' and enter to erase the first 32 KB of the flash.
			Type '3' and enter to format the file system.
			Type '4' and enter to go back to the main menu.
			Note: After erasing the entire flash or 32 KB flash, the user must format the file system.

		Type '2' and enter to select directory operations menu.
			Type '1' and enter to create a new directory.
			Type '2' and enter to get the root directory properties.
			Type '3' and enter to delete a directory.
			Type '4' and enter to go back to the main menu.

		Type '3' and enter to select file operations menu.
			Type '1' and enter to create an empty file or open an existed file.
			Type '2' and enter to write a fixed content into a file.
			Type '3' and enter to read the entire file and display the first 1 KB of its content.
			Type '4' and enter to delete a file.
			Type '5' and enter to go back to the main menu.
