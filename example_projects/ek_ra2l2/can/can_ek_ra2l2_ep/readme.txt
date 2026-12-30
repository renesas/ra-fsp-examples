/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project demonstrates the basic functionality of the CAN module on Renesas RA MCUs using two RA
	boards. Pressing any key on the terminal triggers data transmission from Board 1 to Board 2. On reception,
	Board 2 displays the received data on the terminal and then transmits the framed data back to Board 1. On
	successful transmission, Board 1 prints the data on the terminal.

2. Software Requirements:
	Renesas Flexible Software Package (FSP): Version 6.7.0
	e2 studio: Version 2026-10.1
	LLVM Embedded Toolchain for ARM: Version 22.1.0
	Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
	Supported RA boards: EK-RA2A1, EK-RA4M1, EK-RA4M2, EK-RA4M3, EK-RA2L1, EK-RA6M1, EK-RA6M2, EK-RA6M3, EK-RA6M3G,
			     EK-RA6M4, FPB-RA4E1, FPB-RA6E1, RSSK-RA6T1, EK-RA2L2.
	2 x Renesas RA boards.
	2 x USB cables for programming and debugging (USB cable type varies by board model).
	Some jumper wires.
	Additional Requirement (except for EK-RA2L2, which includes an onboard CAN transceiver):
		2 x CAN transceiver boards (Waveshare SN65HVD230).

4. Hardware Connections:
	Connect the USB debug ports of Board 1 and Board 2 to the host PC using the appropriate USB cables for EP
	programming and debugging.

	For EK-RA2L2:
		Use onboard CAN Transceiver:
			To use CAN, short-circuit pins 3-4 of J40 and J41.
			J32:1 of Board 1 to J32:1 of Board 2
			J32:2 of Board 1 to J32:2 of Board 2
			J32:3 of Board 1 to J32:3 of Board 2

	For EK-RA2A1, EK-RA4M1, EK-RA4M2, EK-RA4M3, EK-RA2L1, EK-RA6M1, EK-RA6M2, EK-RA6M3, EK-RA6M3G, EK-RA6M4,
	    FPB-RA4E1, FPB-RA6E1, RSSK-RA6T1:
		Use External Hardware: Waveshare SN65HVD230 (CAN transceiver boards)
		CAN Transceiver Board 1:
			CANL: Transceiver Board 2 (CANL)
			CANH: Transceiver Board 2 (CANH)
			CTX:  P401 (RA Board 1)
			CRX:  P402 (RA Board 1)
			3.3V: VCC (RA Board 1)
			GND:  VSS/GND (RA Board 1)

		CAN Transceiver Board 2:
			CANL: Transceiver Board 1 (CANL)
			CANH: Transceiver Board 1 (CANH)
			CTX:  P401 (RA Board 2)
			CRX:  P402 (RA Board 2)
			3.3V: VCC (RA Board 2)
			GND:  VSS/GND (RA Board 2)

		For EK-RA2L1 soldering of E7 and E11 bridge is required to enable 20MHz crystal.

		Note:
			1. On EK-RA4M2, FPB-RA4E1, FPB-RA6E1, and EK-RA2L1: Configured channel 0 with pins CTX: P103
			   and CRX: P102.
			2. On EK-RA4M3: Configured channel 1 with pins CTX: P609 and CRX: P610.
			3. On EK-RA2A1: Configured channel 0 with pins CTX: P304 and CRX: P303.

Note:
1) The user should update the WAIT_TIME macro in can_ep.h based on the MCU's ICLK frequency,
   as it varies across MCU series.

2) The example project supports only a fixed baud rate. Dynamic baud rate changes are not supported.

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
