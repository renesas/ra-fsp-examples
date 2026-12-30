/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project demonstrates the use of the FreeRTOS+TCP Module with Ethernet. The example project
	demonstrates the usage of FreeRTOS DHCP Client, DNS Client and ICMP code. This example project has 2 modes
	for the user
	1) DHCP Mode, where the IP credentials are obtained from the DHCP Server on the Network.
	2) Static IP Address mode, where in the Static IP address can be configured for the Ethernet based on the
	   availability of free address in the LAN.

	Note: The user is expected to enter the static IP address according to the network settings of the LAN.
	      In case of DHCP, the user just needs to run the application and DHCP client will communicate to the
	      DHCP server and get the IP address. After obtaining the IP address and DNS lookup for the domain name
	      requested, please wait for pinging to the requested IP address then the response information will be
	      displayed in the terminal. Following is example of successful response in terminal:
	      Ping Statistics for 8.8.8.8:
	      Packets: Sent = 100, Received = 99, Lost = 00

2. Software Requirements:
	Refer to the "Tools" section in the FSP release notes to set up all the required software via the link below:
	https://github.com/renesas/fsp/releases

3. Hardware Requirements:
	Supported RA boards: EK-RA6M4, EK-RA6M5, CK-RA6M5, EK-RA8D1, EK-RA8M1, MCK-RA8T1.
	1 x Renesas RA board.
	1 x USB cable for programming and debugging (USB cable type varies by board model).
	1 x LAN cable.
	1 x Ethernet switch.

4. Hardware Connections:
	Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and
	debugging.

	For EK-RA6M4, EK-RA6M5, CK-RA6M5, MCK-RA8T1:
		Connect RA board Ethernet port to the Ethernet switch/router via a LAN cable.

	For EK-RA8D1:
		Set the configuration switches (SW1) as below to avoid potential failures.
		+-------------+-------------+--------------+------------+------------+------------+-------------+-----------+
		| SW1-1 PMOD1 | SW1-2 TRACE | SW1-3 CAMERA | SW1-4 ETHA | SW1-5 ETHB | SW1-6 GLCD | SW1-7 SDRAM | SW1-8 I3C |
		+-------------+-------------+--------------+------------+------------+------------+-------------+-----------+
		|     OFF     |      OFF    |      OFF     |     OFF    |     ON     |      OFF   |      OFF    |     OFF   |
		+-------------+-------------+--------------+------------+------------+------------+-------------+-----------+
		Connect RA board Ethernet port to the Ethernet switch/router via a LAN cable.
		CAUTION: Do not enable SW1-4 and SW1-5 together.

	For EK-RA8M1:
		Remove jumper J61 to enable Ethernet B.
		Connect RA board Ethernet port to the Ethernet switch/router via a LAN cable.

5. Configuration Settings:
	The project supports both Dynamic IP and Static IP modes.
	To switch mode in configuration:
		Setting for FreeRTOS+TCP:
			i. Dynamic IP (Default):
				Use DHCP               : Enable
				DHCP Register Hostname : Enable
				DHCP Uses Unicast      : Enable
				DHCP callback function : Enable

			ii. Static IP:
				Use DHCP               : Disable
				DHCP Register Hostname : Disable
				DHCP Uses Unicast      : Disable
				DHCP callback function : Disable
				Note:
				Please make sure to check and update the values of the ucIPAddress, ucNetMask,
				ucGatewayAddress, and ucDNSServerAddress variables in ...\src\ethernet_example_app.c
				file to match the network environment currently used by the project.

Note:
1) User should view section 5 of application note R11AN0467 on how to build and run a trustzone project.
   https://www.renesas.com/us/en/document/apn/renesas-ra-security-design-arm-trustzone-ip-protection

2) For the IAR project, user can launch the Workspace using the .eww workspace file in the non-secure project folder.
   It included multiple workspace which has both secure (_s) and non-secure (_ns) project.
   (IAR project is not available for CK-RA6M5.)

3) For the KEIL project, user can launch the Workspace using the .uvmpw file in keil folder. It included multiple workspace
   which has both secure (_s) and non-secure (_ns) project.
   (KEIL project is not available for CK-RA6M5.)

4) User must build secure project (_s) first, then build non-secure (_ns) project.

5) After the projects are built successfully, user should follow these three steps in sequence to launch the debug session:
   - Initialize device back to factory default. Refer to the corresponding screen shots in the R11AN0467 to perform the action.
   - Set Trustzone secure / non-secure boundaries. Refer to the corresponding screen shots in the R11AN0467 to perform the action.
   - Launch the Debug session from the non-secure project.

6) For IAR project, User can change setting in the Tools -> Option -> Stack -> Uncheck "Stack pointer(s) not
   valid until program reaches" option to ignore Stack Warning at launch.

7) On RA MCUs with TrustZone, IDAU boundaries are programmed by this project due to the use of Ethernet and EDMAC peripherals.
   Consequentially, it is necessary to connect the serial programming interface to meet this requirement.

8) To view output logs on a serial terminal application (e.g., Tera Term), configure the settings as shown below:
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
