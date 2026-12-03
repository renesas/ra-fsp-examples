/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The project demonstrates the basic functionalities of USB Host Composite (CDC and MSC) on Renesas RA MCUs
	based on Renesas FSP. This example project configures the RA MCU as a Host Communications Device Class (HCDC)
	and a Host Mass Storage Class (HMSC). The EP presents menus that allow the user to communicate with both PMSC
	and PCDC devices. The usb_composite EP can be used to demonstrate both device classes in this USB Multi Host
	EP. For HCDC operation, the host prompts the user to input text for transfer to the PCDC device and retrieves
	echoed data from the PCDC device. For HMSC operation, the EP performs file operations such as creating,
	writing, reading, and deleting a file, and USB-specific operations such as formatting, ejecting, and
	reinitializing a USB drive.

	If only the CDC device is connected or only the MSC device is connected, the EP provides the corresponding
	operation: HCDC operation or HMSC operation.

2. Software Requirements:
	Renesas Flexible Software Package (FSP): Version 6.7.0
	e2 studio: Version 2026-10.1
	LLVM Embedded Toolchain for ARM: Version 22.1.0
	Serial Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
	Supported RA boards: EK-RA4M2, EK-RA4M3, EK-RA6M3, EK-RA6M3G, EK-RA6M4, EK-RA6M5, EK-RA8D1, EK-RA8M1,
			     MCK-RA8T1, EK-RA8D2, EK-RA8P1, MCK-RA8T2.
	2 x Renesas RA boards:
		- 1 x RA board running the usb_multi_host EP.
		- 1 x RA board running the usb_composite EP or usb_pcdc EP (Optional).
	3 x USB cables.
		- 2 x USB cables for programming and debugging (USB cable type varies by board model).
		- 1 x USB cable for connection between RA board 1 and RA board 2.
	1 x OTG cable for connection between RA board 1 and RA board 2 or a USB flash drive (OTG cable type varies
	    by board model).
	1 x USB flash drive (Optional).

4. Hardware Connections:
	Connect the USB debug ports of the two RA boards to the host PC using the appropriate USB cables for EP
	programming and debugging.

	Connect the RA board running the usb_multi_host EP to one of the following USB devices using the appropriate
	USB and OTG cables:
		- An RA board running the usb_composite EP.
		- An RA board running the usb_pcdc EP (Optional).
		- A USB flash drive (Optional).

	For EK-RA4M2, EK-RA4M3, EK-RA6M4:
		- Full-Speed:
			+ Set jumper J12 to pins 1-2.
			+ Remove the jumper from J15.
			+ Connect the USB device to the J11 connector.

	For EK-RA6M3, EK-RA6M3G:
	  	- High-Speed (Default):
			+ Set jumper J7 to pins 1-2.
			+ Remove the jumper from J17.
			+ Connect the USB device to the J6 connector.

		- Full-Speed:
			+ Set jumper J12 to pins 1-2.
			+ Remove the jumper from J15.
			+ Connect the USB device to the J11 connector.

	For EK-RA6M5, EK-RA8M1, EK-RA8D1:
		- High-Speed (Default for EK-RA8D1):
			+ For EK-RA8D1, the user needs to turn off SW1-6 to use USBHS.
			+ Set jumper J7 to pins 1-2.
			+ Remove the jumper from J17.
			+ Connect the USB device to the J31 connector.

		- Full-Speed (Default for EK-RA6M5, EK-RA8M1):
		  	+ Set jumper J12 to pins 1-2.
			+ Remove the jumper from J15.
			+ Connect the USB device to the J11 connector.

	For MCK-RA8T1:
		- Full-Speed:
			+ Set jumper JP9 to pins 1-2.
			+ Remove the jumper from JP10.
			+ Connect the USB device to the CN14 connector.

	For EK-RA8D2, EK-RA8P1:
		- High-Speed (Default):
			+ Connect the USB device to the J7 connector.

		- Full-Speed:
			+ Connect the USB device to the J11 connector.

	For MCK-RA8T2:
		- Full-Speed
			+ Set jumper JP6 to pins 1-2.
			+ Remove jumper JP7 pins.
			+ Connect the USB device to the CN13 connector.

Note:
1) To change USB speed mode, please refer to the Special Topic section in "usb_multi_host_notes.md".

2) For HMSC operation:
   a. Format the USB drive with the FAT16/FAT32 file system before performing any operation.
      Note: Due to limitations in RAM size on the MCU, it is unable to format the USB drive (FAT16 or FAT32)
            when testing with the usb_composite EP.
   b. Data written can also be manually verified in file ra_usb.txt.
   c. The user is expected to execute the "Safely eject" option before removing the USB device;
      otherwise, further file operations may fail and USB data may be corrupted.
   d. If the USB device is removed without using the "Safely eject" option, the user is recommended to perform
      "Safely eject" and re-initialize the USB device. This helps ensure that USB operations do not fail after
      an unexpected removal.

3) For CDC operation: The user is expected to enter data not exceeding 64 bytes in size.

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
