/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project demonstrates the basic functionality of USB Composite on Renesas RA MCUs based on Renesas
	FSP using FreeRTOS. The MCU is configured as a CDC device as well as a Mass Storage device. Tera Term is used
	to communicate with the CDC interface of the MCU, and the data written in Tera Term is echoed back by the RA
	board. At the same time, the user can read/write data from/to the Mass Storage device using the host machine.
	When the host sets or changes the control line state, the on-board LED will be toggled. Information and error
	messages will be printed on the terminal.

2. Software Requirements:
	Renesas Flexible Software Package (FSP): Version 6.7.0
	e2 studio: Version 2026-10.1
	LLVM Embedded Toolchain for ARM: Version 22.1.0
	Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
	Supported RA boards: EK-RA4L1, EK-RA4M2, EK-RA4M3, EK-RA6M1, EK-RA6M2, EK-RA6M3, EK-RA6M3G, EK-RA6M4, EK-RA6M5,
	                     EK-RA8D1, EK-RA8D2, EK-RA8E2, EK-RA8M1, EK-RA8M2, EK-RA8P1, EK-RA8T2, MCK-RA8T1, MCK-RA8T2.
	1 x Renesas RA board.
	1 x USB cable for programming and debugging (USB cable type varies by board model).
	1 x USB cable for USB communication between the RA board and the host PC (USB cable type varies by
	    board model).
	1 x Host PC with at least 2 available USB ports (1 for debugging and 1 for the COM port).

4. Hardware Connections:
	By default, the EP runs in Full-Speed mode, except for EK-RA6M3, EK-RA6M3G and EK-RA8M1 boards.
	To switch the USB speed, please refer to the "Configuration Settings" section for detailed instructions.

	Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and
	debugging.

	For EK-RA6M1, EK-RA6M2 (Full-Speed):
		Connect the USB Full-Speed port (J9) of the RA board to the host PC
		using the appropriate USB cable.

	For EK-RA4M2, EK-RA4M3, EK-RA6M4, EK-RA6M3, EK-RA6M3G, EK-RA6M5, EK-RA8M1, EK-RA8D1 (Full-Speed):
		Jumper J12: Connect pins 2-3.
		Connect jumper J15 pins.
		Connect the USB Full-Speed port (J11) of the RA board to the host PC
		using the appropriate USB cable.

	For MCK-RA8T1 (Full-Speed):
		Jumper JP9: Connect pins 2-3.
		Connect jumper JP10 pins.
		Connect the USB Full-Speed port (CN14) of the RA board to the host PC
		using the appropriate USB cable.

	For EK-RA4L1 (Full-Speed):
		Turn ON S4-4 to select USB device mode.
		Set J17 jumper to pins 2-3 and set J7 jumper to use P407 for USBFS VBUS.
		Connect the USB Full-Speed port (J11) of the RA board to the host PC
		using the appropriate USB cable.

	For EK-RA8E2, EK-RA8P1, EK-RA8D2, EK-RA8M2, EK-RA8T2 (Full-Speed):
		Note: For EK-RA8M2, the user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3,
		and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
		Note: For EK-RA8T2, the user must set the configuration switches (SW6 and SW4) as below to use the on-board
		debug functionality.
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
		Connect the USB Full-Speed port (J11) of the RA board to the host PC
		using the appropriate USB cable.

	For MCK-RA8T2 (Full-Speed):
		Jumper JP6: Connect pins 2-3.
		Connect jumper JP7 pins.
		Connect the USB Full-Speed port (CN18) of the RA board to the host PC
		using the appropriate USB cable.

	For EK-RA6M3, EK-RA6M3G (High-Speed):
		Jumper J7: Connect pins 2-3.
		Connect jumper J17 pins.
		Connect the USB High-Speed port (J6) of the RA board to the host PC
		using the appropriate USB cable.

	For EK-RA6M5, EK-RA8M1, EK-RA8D1 (High-Speed):
		For EK-RA8D1, the user needs to turn OFF SW1-6 to use USB HS.
		Jumper J7: Connect pins 2-3.
		Connect jumper J17 pins.
		Connect the USB High-Speed port (J31) of the RA board to the host PC
		using the appropriate USB cable.

	For EK-RA8P1, EK-RA8D2, EK-RA8M2 (High-Speed):
		Note: For EK-RA8M2, the user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3,
		and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
		Connect the USB High-Speed port (J7) of the RA board to the host PC
		using the appropriate USB cable.

5. Configuration Settings:
	To switch USB Speed in configuration:
	i. Full-Speed: (For EK-RA4M2, EK-RA4M3, EK-RA6M1, EK-RA6M2, EK-RA6M4, EK-RA6M3, EK-RA6M3G, EK-RA6M5, EK-RA8M1,
	                    EK-RA8D1, MCK-RA8T1, EK-RA4L1, EK-RA8E2, EK-RA8P1, MCK-RA8T2, EK-RA8D2, EK-RA8M2, EK-RA8T2)
		Setting for r_usb_basic:
			USB Speed         : Full Speed
			USB Module Number : USB_IP0 Port

		Setting for r_dmac:
			Transfer Size (for both g_transfer0 and g_transfer1) : 2 Bytes
			Activation Source (for g_transfer0)		     : USBFS FIFO 1 (DMA/DTC transfer request 1)
			Activation Source (for g_transfer1)		     : USBFS FIFO 0 (DMA/DTC transfer request 0)

	ii. High-Speed: (For EK-RA6M3, EK-RA6M3G, EK-RA6M5, EK-RA8M1, EK-RA8D1, EK-RA8P1, EK-RA8D2, EK-RA8M2)
		Setting for r_usb_basic:
			USB Speed         : Hi Speed
			USB Module Number : USB_IP1 Port

		Setting for r_dmac:
			Transfer Size (for both g_transfer0 and g_transfer1) : 4 Bytes
			Activation Source (for g_transfer0)		     : USBHS FIFO 1 (DMA transfer request 1)
			Activation Source (for g_transfer1)		     : USBHS FIFO 0 (DMA transfer request 0)

6. USB Disconnect Behaviour:
	The application also handles removing & connecting the peripheral USB cable use case.
	Ex: If the user removes the peripheral USB cable from the board, the USB Composite example project will be
	running and it waits for the cable to be connected. Once the cable is connected back, the example project works
	the same.

	Note:
	- If the user runs the example project on a PC with full permissions, they need to close Tera Term and eject the
	  USB disk before removing the peripheral USB cable.
	- PMSC Disk content is retained only when the Peripheral USB cable is removed & connected back.
	  If the user removes the power cable of board, the disk content will be lost as the disk is implemented on RAM.

7. Verifying Operation:
	- Import, build, and debug the example project (EP).
	- Set up the hardware connections properly.
	- Open a serial terminal application (e.g., Tera Term) to view the output logs of the EP.
	- Debug or flash the EP to the RA board.
	- Check the device enumeration in "Device Manager".
	- Open another Tera Term for the USB CDC interface:
		+ Select the COM port of the USB CDC device.
		+ To echo back characters typed in Tera Term, the user needs to enable it through:
			[Setup] -> [Terminal...] -> Check [Local echo].
		+ Set parameters of the serial port: Speed, Data, Parity, Stop bits through:
			[Setup] -> [Serial port...].
		+ Type input to execute write and read operations.

Note:
1) On some PCs, the USB Mass Storage Device may not be recognized due to restricted access permissions for
   external devices.

2) The usb_composite example project does not function correctly on PCs with CrowdStrike security
   software installed.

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
