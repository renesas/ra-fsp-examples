/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project demonstrates the basic functionality of the USBX Host Printer (HPRN) class on Renesas
	RA MCUs using Azure RTOS and Renesas FSP. The RA board acts as a USB host to communicate with a connected
	printer and print a test page. The application status is displayed on the terminal.

2. Hardware Requirements:
	Supported RA boards: EK-RA6M5, EK-RA6M3, EK-RA6M4, EK-RA8M1, EK-RA8D1, MCK-RA8T1, EK-RA4L1, EK-RA8E2,
	                     EK-RA8P1, MCK-RA8T2, EK-RA8D2, EK-RA8M2.
	1 x Renesas RA board.
	1 x USB cable for programming and debugging (USB cable type varies by board model).
	1 x OTG cable for connecting the RA board to the USB printer (OTG cable type varies by board model).
	1 x Printer with a USB interface.
	1 x Printer USB cable to connect the printer to the RA board.

3. Configuration Settings:
	To switch USB Speed in configuration:
	i. Full-Speed: (For EK-RA6M4, EK-RA8M1, EK-RA8D1, MCK-RA8T1, EK-RA4L1, EK-RA8E2, MCK-RA8T2, EK-RA8D2)
		Setting for r_usb_basic:
			USB Speed         : Full Speed
			USB Module Number : USB_IP0 Port
		Setting for r_dmac:
			Transfer Size (for both g_transfer0 and g_transfer1) : 2 Bytes
			Activation Source (for g_transfer0)                  : USBFS FIFO 1 (DMA/DTC transfer request 1)
			Activation Source (for g_transfer1)                  : USBFS FIFO 0 (DMA/DTC transfer request 0)

	ii. High-Speed: (For EK-RA6M3, EK-RA6M5, EK-RA8P1, EK-RA8D2, EK-RA8M2)
		Setting for r_usb_basic:
			USB Speed         : Hi Speed
			USB Module Number : USB_IP1 Port
		Setting for r_dmac:
			Transfer Size (for both g_transfer0 and g_transfer1) : 4 Bytes
			Activation Source (for g_transfer0)                  : USBHS FIFO 1 (DMA transfer request 1)
			Activation Source (for g_transfer1)                  : USBHS FIFO 0 (DMA transfer request 0)

4. Hardware Connections:
	Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and
	debugging.

	For EK-RA6M4, EK-RA8M1, EK-RA8D1 (Full-Speed):
		Jumper J12: Connect pins 1-2.
		Remove jumper J15 pins.
		Connect the USB printer to the J11 connector using the appropriate OTG cable and
		the printer's USB cable.

	For MCK-RA8T1 (Full-Speed):
		Jumper JP9: Connect pins 1-2.
		Remove jumper JP10 pins.
		Connect the USB printer to the CN14 connector using the appropriate OTG cable and
		the printer's USB cable.

	For EK-RA4L1 (Full-Speed):
		Turn OFF S4-4 to use USB Host Controller.
		Set J17 jumper to pins 2-3, Set J7 jumper to use P407 for USBFS VBUS.
		Connect the USB printer to the J11 connector using the appropriate OTG cable and
		the printer's USB cable.
	
	For EK-RA8E2, EK-RA8D2 (Full-Speed):
		Connect the USB printer to the J11 connector using the appropriate OTG cable and
		the printer's USB cable.

	For MCK-RA8T2 (Full-Speed):
		Jumper JP6: Connect pins 1-2.
		Remove jumper JP7 pins.
		Connect the USB printer to the CN18 connector using the appropriate OTG cable and
		the printer's USB cable.

	For EK-RA6M3 (High-Speed):
		Jumper J7: Connect pins 1-2.
		Remove jumper J17 pins.
		Connect the USB printer to the J6 connector using the appropriate OTG cable and
		the printer's USB cable.

	For EK-RA6M5 (High-Speed):
		Jumper J7: Connect pins 1-2.
		Remove jumper J17 pins.
		Connect the USB printer to the J31 connector using the appropriate OTG cable and
		the printer's USB cable.

	For EK-RA8P1, EK-RA8D2, EK-RA8M2 (High-Speed):
		For EK-RA8M2: The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29
		on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
		Connect the USB printer to the J7 connector using the appropriate OTG cable and
		the printer's USB cable.

5. Verifying Operation:
	a. Import, generate, and build the example project (EP).
	b. Set up hardware connection properly as described in the Hardware Connections section.
	c. Download the EP into the RA board.
	d. Open a serial terminal application (e.g., Tera Term) to view output logs.

Note:
1) By default, the USBX HPRN example project runs in High-Speed mode (If the RA board supports High-Speed mode).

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
