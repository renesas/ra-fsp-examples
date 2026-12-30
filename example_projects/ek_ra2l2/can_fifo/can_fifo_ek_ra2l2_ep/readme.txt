/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project demonstrates the basic functionalities of CAN running with FIFO support on Renesas RA MCUs
	using two RA boards. On Board 1, press any key on the terminal to send a remote frame to Board 2 to request
	data. When receiving a remote frame, Board 2 will send four messages back-to-back to Board 1. Board 1 receives
	the data and displays it on the terminal. On successful comparison of the data, Board 1 will transmit a data
	frame to Board 2 as an acknowledgment. Error messages and information will be printed on the terminal.

2. Software Requirements:
	Renesas Flexible Software Package (FSP): Version 6.7.0
	e2 studio: Version 2026-10.1
	LLVM Embedded Toolchain for ARM: Version 22.1.0
	Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
	Supported RA boards: EK-RA2A1, EK-RA2L1, FPB-RA6E1, FPB-RA4E1, EK-RA4M1, EK-RA4M2, EK-RA4M3, EK-RA6M1, EK-RA6M2,
	                     EK-RA6M3, EK-RA6M3G, EK-RA6M4, RSSK-RA6T1, EK-RA2L2.
	2 x Renesas RA boards.
	2 x USB cables for programming and debugging (USB cable type varies by board model).
	Some jumper wires.
	Additional Requirement (except for EK-RA2L2, which includes an onboard CAN transceiver):
		2 x CAN transceiver boards (Waveshare SN65HVD230).

4. Hardware Connections:
	Connect the USB debug ports of Board 1 and Board 2 to the host PC using the appropriate USB cables for EP
	programming and debugging.

	For EK-RA2A1:
		Board 1          CAN Transceiver (Board 1)        CAN Transceiver (Board 2)         Board 2
		------------------------------------------------------------------------------------------------
					       CANL   <---------------->  CANL
					       CANH   <---------------->  CANH
		3.3V       <---------------->  3.3V                       3.3V  <---------------->  3.3V
		GND        <---------------->  GND                        GND   <---------------->  GND
		CRX0 P303  <---------------->  CRX                        CRX   <---------------->  CRX0 P303
		CTX0 P304  <---------------->  CTX                        CTX   <---------------->  CTX0 P304

	For EK-RA2L1, EK-RA4M2, FPB-RA6E1, FPB-RA4E1:
		Board 1          CAN Transceiver (Board 1)        CAN Transceiver (Board 2)         Board 2
		------------------------------------------------------------------------------------------------
					       CANL   <---------------->  CANL
					       CANH   <---------------->  CANH
		3.3V       <---------------->  3.3V                       3.3V  <---------------->  3.3V
		GND        <---------------->  GND                        GND   <---------------->  GND
		CRX0 P102  <---------------->  CRX                        CRX   <---------------->  CRX0 P102
		CTX0 P103  <---------------->  CTX                        CTX   <---------------->  CTX0 P103

	For EK-RA4M1, EK-RA6M1, EK-RA6M2, EK-RA6M3, EK-RA6M3G, EK-RA6M4, RSSK-RA6T1:
		Note: For RSSK-RA6T1, 3.3V (CN6:3), GND (CN6:4), CRX0 P402 (CN6:2) and CTX0 P401 (CN6:1).

		Board 1          CAN Transceiver (Board 1)        CAN Transceiver (Board 2)         Board 2
		------------------------------------------------------------------------------------------------
					       CANL   <---------------->  CANL
					       CANH   <---------------->  CANH
		3.3V       <---------------->  3.3V                       3.3V  <---------------->  3.3V
		GND        <---------------->  GND                        GND   <---------------->  GND
		CRX0 P402  <---------------->  CRX                        CRX   <---------------->  CRX0 P402
		CTX0 P401  <---------------->  CTX                        CTX   <---------------->  CTX0 P401

	For EK-RA4M3:
		Board 1          CAN Transceiver (Board 1)        CAN Transceiver (Board 2)         Board 2
		------------------------------------------------------------------------------------------------
					       CANL   <---------------->  CANL
					       CANH   <---------------->  CANH
		3.3V       <---------------->  3.3V                       3.3V  <---------------->  3.3V
		GND        <---------------->  GND                        GND   <---------------->  GND
		CRX1 P610  <---------------->  CRX                        CRX   <---------------->  CRX1 P610
		CTX1 P609  <---------------->  CTX                        CTX   <---------------->  CTX1 P609

	For EK-RA2L2:
		To use CAN, short-circuit pins 3-4 of J40 and J41.
		Board 1                   Board 2
		----------------------------------
		J32:1   <-------------->  J32:1
		J32:2   <-------------->  J32:2
		J32:3   <-------------->  J32:3

Note:
1) To view output logs on a serial terminal application (e.g., Tera Term), configure the settings as shown below:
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
