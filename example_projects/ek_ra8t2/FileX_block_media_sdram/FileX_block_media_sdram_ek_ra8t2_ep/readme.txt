/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project showcases how the FileX file system operates on the SDRAM block media of the RA MCU.
	The project will perform various FileX file system operations based on the user's selection from the menu
	options, such as media management (format), directory management (create, get properties, delete), and file
	management (create, write, read, delete). The terminal application is used as the user interface. The menu
	options and system messages (errors and information messages) will be printed on the terminal application
	during the execution of the project.

	Note:
		- To display information, users can choose between the SEGGER J-Link RTT Viewer and the Serial
		  Terminal (UART) with J-Link OB VCOM. It is important to note that the user should only operate
		  a single terminal application at a time to avoid conflicts or data inconsistencies.
		- For instructions on how to switch between these options, please refer to the "Verifying Operation"
		  section in the FileX_block_media_sdram_notes.md file.
		- By default, EP information is printed to the host PC using the serial terminal for boards that
		  support J-Link OB VCOM. Vice versa, for the RA boards that do not support J-Link OB VCOM, EP uses
		  the SEGGER J-Link RTT Viewer by default instead.
		- RA boards supported for J-Link OB VCOM: EK-RA8D1, EK-RA8P1, EK-RA8D2, EK-RA8T2.

2. Software Requirements:
	Renesas Flexible Software Package (FSP): Version 6.7.0
	e2 studio: Version 2026-10.1
	SEGGER J-Link RTT Viewer: Version 9.96a
	LLVM Embedded Toolchain for ARM: Version 22.1.0
	Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
	Supported RA boards: EK-RA8D1, EK-RA8P1, EK-RA8D2, EK-RA8T2
	1 x Renesas RA board.
	1 x Type-C USB cable for programming and debugging.

4. Hardware Connections:
	Connect the USB Debug port on the RA board to the host PC via a Type-C USB cable.

	For EK-RA8D1: Set the configuration switches (SW1) as below.
	+-------------+-------------+--------------+------------+------------+------------+-------------+-----------+
	| SW1-1 PMOD1 | SW1-2 TRACE | SW1-3 CAMERA | SW1-4 ETHA | SW1-5 ETHB | SW1-6 GLCD | SW1-7 SDRAM | SW1-8 I3C |
	+-------------+-------------+--------------+------------+------------+------------+-------------+-----------+
	|     OFF     |     OFF     |      OFF     |     OFF    |     OFF    |     OFF    |     ON      |    OFF    |
	+-------------+-------------+--------------+------------+------------+------------+-------------+-----------+

	For EK-RA8T2:
	The user must set the configuration switches (SW6 and SW4) as below to use the on-board debug functionality.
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

5. Verifying Operation:
	1. Import the example project. Note that the EP supports the serial terminal by default for RA boards that
	   support J-Link OB VCOM.
	2. Generate, and build the example project.
	3. Before running the example project, make sure hardware connections are done.
	4. Open a serial terminal application on the host PC and connect to the COM Port provided by the J-Link
	   on-board or open J-Link RTT Viewer (In case user selected SEGGER J-Link RTT Viewer or RA boards do not
	   support J-Link OB VCOM).
	5. Debug or flash the EP to the RA board.
	6. After the main menu is displayed on the terminal application, the user selects options to perform file system
	   management as desired.
		Type '1' and enter to format the media.
		Type '2' and enter to create a new directory.
		Type '3' and enter to get root directory properties.
		Type '4' and enter to delete a directory.
		Type '5' and enter to create an empty file.
		Type '6' and enter to write a fixed content into a file.
		Type '7' and enter to read the first 1 KB of content in a file.
		Type '8' and enter to delete a file.

Note:
1) For using the serial terminal application:
	1.1 To echo back what was typed in Tera Term, the user needs to enable it through:
		[Setup] -> [Terminal...] -> Check [Local echo].
	1.2 The configuration parameters of the serial port on the terminal application are as follows:
		COM port is port provided by the J-Link on-board.
		Baud rate: 115200 bps
		Data length: 8 bit
		Parity: none
		Stop bit: 1 bit
		Flow control: none

2) For using the J-Link RTT Viewer:
   If an EP is modified, compiled, and downloaded please find the block address (for the variable in RAM called
   _SEGGER_RTT) in .map file generated in the project folder (e2studio\Debug or e2studio\Release).
