/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project demonstrates the basic functionality of USBX Host CDC ACM on Renesas RA MCUs based on
	Renesas FSP using Azure RTOS. Board 1 acts as a USB host running the USBX HCDC ACM example project, while
	Board 2 acts as a USB peripheral running the USBX PCDC ACM example project. The two boards are connected
	using an OTG USB cable. The host sends data to the device, which echoes the data back to the host.
	The status of the example project is displayed on the terminal.

2. Hardware Requirements:
	Supported RA boards: EK-RA4M2, EK-RA4M3, EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA8M1, EK-RA8D1, MCK-RA8T1, EK-RA4L1,
			     EK-RA8E2, EK-RA8P1, EK-RA8D2, EK-RA8M2, MCK-RA8T2.
	2 x Renesas RA boards.
		1 x RA board running the USBX HCDC ACM example project (Board 1).
		1 x RA board running the USBX PCDC ACM example project (Board 2).
	3 x USB cables (USB cable type varies by board model).
		2 x USB cables for programming and debugging.
		1 x USB cable for USB communication between Board 1 and Board 2.
	1 x OTG cable used with the USB communication cable between Board 1 and Board 2 (OTG cable type varies by
            board model).

3. Configuration Settings:
	To select USB Speed in configuration:
		i. Full-Speed: (For EK-RA4M2, EK-RA4M3, EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA8M1, EK-RA8D1, MCK-RA8T1,
			            EK-RA4L1, EK-RA8E2, EK-RA8P1, EK-RA8D2, EK-RA8M2, MCK-RA8T2)
			USB Speed          : Full Speed
			USB Module Number  : USB_IP0 Port
			DMAC Transfer Size : 2 Bytes

		ii. High-Speed: (For EK-RA6M3, EK-RA8D2, EK-RA8M2)
			USB Speed          : Hi Speed
			USB Module Number  : USB_IP1 Port
			DMAC Transfer Size : 4 Bytes

4. Hardware Connections:
	Connect the USB debug ports of Board 1 and Board 2 to the host PC using the appropriate USB cables for EP
	programming and debugging.

	Connect Board 1, running the USBX HCDC ACM example project, to Board 2, running the USBX PCDC ACM example
	project, using the appropriate OTG cable and USB communication cable.

	For EK-RA4M2, EK-RA4M3, EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA8M1, EK-RA8D1 (Full-Speed):
		Jumper J12 placement is pins 1-2.
		Remove jumper J15 pins.
		Connect the Full-Speed port (J11) of Board 1 to Board 2 using the appropriate OTG cable.

	For MCK-RA8T1 (Full-Speed):
		Jumper JP9 placement is pins 1-2.
		Remove jumper J10 pins.
		Connect the Full-Speed port (CN14) of Board 1 to Board 2 using the appropriate OTG cable.

	For EK-RA4L1 (Full-Speed):
		The user must turn OFF S4-4 to select USB Host Controller mode.
		Set J17 jumper to pins 2-3, Set J7 jumper to use P407 for USBFS VBUS.
		Connect the Full-Speed port (J11) of Board 1 to Board 2 using the appropriate OTG cable.

	For EK-RA8E2, EK-RA8P1, EK-RA8D2, EK-RA8M2 (Full-Speed):
		Note: For EK-RA8M2, the user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3,
		and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
		Connect the Full-Speed port (J11) of Board 1 to Board 2 using the appropriate OTG cable.

	For MCK-RA8T2 (Full-Speed):
		Jumper JP6 placement is pins 1-2.
		Remove jumper JP7 pins.
		Connect the Full-Speed port (CN18) of Board 1 to Board 2 using the appropriate OTG cable.

	For EK-RA6M3 (High-Speed):
		Jumper J7: Connect pins 1-2.
		Remove jumper J17 pins.
		Connect the High-Speed port (J6) of Board 1 to Board 2 using the appropriate OTG cable.

	For EK-RA8D2, EK-RA8M2 (High-Speed):
		Note: For EK-RA8M2, the user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3,
		and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
		Connect the High-Speed port (J7) of Board 1 to Board 2 using the appropriate OTG cable.

5. Verifying Operation:
	a. Import, generate, and build the USBX HCDC ACM and USBX PCDC ACM EPs.
	b. Set up the hardware connections as described in the Hardware Connections section.
	c. Flash the USBX HCDC ACM EP onto Board 1 and the USBX PCDC ACM EP onto Board 2.
	d. Open a serial terminal application (e.g., Tera Term) and connect to Board 1 to view the output log.

Note:
1) Both USBX HCDC ACM and USBX PCDC ACM EPs must operate at either High-Speed or Full-Speed to function correctly.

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
