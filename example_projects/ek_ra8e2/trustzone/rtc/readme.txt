/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project demonstrates the typical use of the RTC HAL module APIs. The project initializes the RTC
	module and allows the user to set RTC calendar time and calendar alarm. The user can enable periodic interrupt
	and can also view the current RTC calendar time. On enabling periodic interrupt, on-board LED toggles every 1
	second and on occurrence of calendar alarm, LED is turned ON.

2. Software Requirements:
	Refer to the "Tools" section in the FSP release notes to set up all the required software via the link below:
	https://github.com/renesas/fsp/releases

3. Hardware Requirements:
	Supported RA boards: EK-RA4C1, EK-RA4E2, EK-RA4L1, EK-RA4M2, EK-RA4M3, EK-RA6E2, EK-RA6M4, EK-RA6M5,
			     EK-RA8D1, EK-RA8E2, EK-RA8M1, EK-RA8P1, FPB-RA8E1, MCK-RA8T2, FPB-RA4E2, FPB-RA6E2.
	1 x Renesas RA board.
	1 x USB cable for programming and debugging (USB cable type varies by board model).

4. Hardware Connections:
	Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and
	debugging.

	For EK-RA4C1:
		The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3 and turn OFF SW4-4 to use
		the on-board debug functionality.

5. Verifying Operation:
	a) Import and build projects: the user must build secure project (_s) first, then build non-secure (_ns) project.
	b) After the projects are built successfully, the user should follow these steps in sequence to launch the debug
	   session:
		- Open Renesas Device Partition Manager (RDPM): In e2studio or IAR and Keil using RASC -> Run ->
		  Renesas Debug Tools -> Renesas Device Partition Manager, then choose "Connection Type" as SWD.
		- Initialize the MCU: On RDPM, select only "Initialize device" option, then click "Run". If successful,
		  go to the next steps.
		- Set Trustzone secure/ non-secure boundaries: On RDPM, uncheck "Initialize device", select only
		  "Set Trustzone secure/ non-secure boundaries" -> Select "Use Renesas Partition Data file" ->
		  Use "Browse" to select the .rpd file generated from the secure project (For "e2studio":
		  e2studio\secure_project\Debug, for "Keil": keil\secure_project\Objects, and for "IAR":
		  iar\secure_project\Debug\Exe), then click "Run". If successful, go to the next steps.
		- Only setting used for IAR project: The user can change setting in the Tools -> Option -> Stack ->
		  Uncheck "Stack pointer(s) not valid until program reaches" option to ignore Stack Warning at launch.
		- Launch the debug session from the non-secure project.
	c) Open a serial terminal application (e.g., Tera Term) to view the example project operation.

Note:
1) The user is expected to set RTC calendar Date and Time (option 1) before performing other operations.

2) The user is expected to enter data not exceeding 32 bytes in size.

3) Operation is not guaranteed for any user input value other than integer, char (e.g., float, special char) through
   the terminal.

4) The user is expected to enter Time values to set calendar date and time (Option 1) as shown below.
	Sample input: 23:10:2019 16:14:55 (Format: DD:MM:YYYY HH:MM:SS)

5) The user is expected to enter Second values to set calendar alarm date and time (Option 2) as shown below.
	Sample input: 35 (Format: SS)

6) The user should view "Example Project for IP Protection" section of application note R11AN0467 on how to build and run
   a trustzone project via link: https://www.renesas.com/en/document/apn/security-design-arm-trustzone-using-cortex-m33

7) The user should refer to the "RASC User Guide for MDK and IAR" section for instructions on using RASC for IAR and Keil
   via link: https://renesas.github.io/fsp/_s_t_a_r_t__d_e_v.html#RASC-MDK-IAR-user-guide

8) For the IAR project, the user can launch the workspace using the .eww file in the non-secure project folder.
   It included multiple workspaces which has both secure (_s) and non-secure (_ns) projects.

9) For the KEIL project, the user can launch the workspace using the .uvmpw file in keil folder.
   It included multiple workspaces which has both secure (_s) and non-secure (_ns) projects.

10) For EK-RA8P1, MCK-RA8T2: When using SEGGER J-Flash Lite to flash the hex file of the non-secure project into the RA board,
    make sure to select the correct flash bank in the "Flash banks" section of the SEGGER J-Flash Lite by ticking
    the checkbox: 0x12000000 MRAM (Non-Secure) (Loader: Default).

11) To view output logs on a serial terminal application (e.g., Tera Term), configure the settings as shown below:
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
