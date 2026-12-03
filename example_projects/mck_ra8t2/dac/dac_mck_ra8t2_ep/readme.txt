/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The project initializes and demonstrates DAC module on Renesas RA MCUs using ADC.
	The user can enter DAC value within valid range (1-4095) and the converted output
	is given as input to ADC. ADC output value is printed on the terminal.

2. Hardware Requirements:
	Supported RA boards: EK-RA2A1, EK-RA2L1, EK-RA4E2, EK-RA4L1, EK-RA4M1, EK-RA4M2, EK-RA4M3, EK-RA4W1, EK-RA6E2,
	                     EK-RA6M1, EK-RA6M2, EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA8D1, EK-RA8D2, EK-RA8E2, EK-RA8M1,
	                     EK-RA8M2, EK-RA8P1, FPB-RA4E1, FPB-RA6E1, FPB-RA8E1, MCK-RA4T1, MCK-RA6T2, MCK-RA6T3,
	                     MCK-RA8T1, MCK-RA8T2, RSSK-RA6T1, FPB-RA4E2, FPB-RA6E2, EK-RA8P1 V2.
	1 x Renesas RA board.
	1 x USB cable for programming and debugging (USB cable type varies by board model).
	1 x Jumper wire (For EK-RA2A1: 2 x Jumper wires).

3. Hardware Connections:
	Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and
	debugging.

	For EK-RA6M1, EK-RA2L1, EK-RA6M5, EK-RA6M4, EK-RA6M3, EK-RA4M1, EK-RA4M3, FPB-RA4E1, FPB-RA6E1,
	    EK-RA4M2, EK-RA6M2, EK-RA4E2, EK-RA6E2:
		Connect P014 (DAC Output) to P000 (ADC Channel 0).

	For EK-RA2A1:
		Connect P500 (DAC Output) to P501 (ADC Channel 1).
		Connect AVSS0 (J2:36) to VREFL0 (J2:34) using a jumper wire.

	For MCK-RA6T2:
		Connect PA06 (CN4:3) (DAC Output) to PA00 (CN4:9) (ADC Channel 0).

	For EK-RA4W1:
		Connect P014 (DAC Output) to P004 (ADC Channel 4).

	For MCK-RA4T1, MCK-RA6T3:
		Connect P014 (CN2:12) to P000 (CN2:5) (ADC Channel 0).

	For EK-RA8M1, EK-RA8D1:
		Connect P014 (DAC Output) to P004 (ADC Channel 0).

	For MCK-RA8T1:
		Connect P014 (CN1:17) (DAC Output) to P006 (CN1:9) (ADC Channel 2).

	For FPB-RA8E1:
		The user must open jumpers J6 and J9 to use the on-board debug functionality.
		Connect P014 (J1:34) (DAC Output) to P004 (J1:20) (ADC Channel 0).

	For EK-RA4L1:
		Connect P004 (J1:7) (DAC Output) to P003 (J1:6) (ADC Channel 1).

	For EK-RA8E2:
		Connect P014 (J17:2) (DAC Output) to P004 (J4:12) (ADC Channel 0).

	For EK-RA8P1, EK-RA8D2:
		Connect P014 (J2:4) (DAC Output) to P001 (J2:11) (ADC Channel 1).

	For MCK-RA8T2:
		Connect P014 (CN2:28) (DAC Output) to P002 (CN3:5) (ADC Channel 2).

	For EK-RA8M2:
		The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2,
		3-4, 5-6, 7-8 to use the on-board debug functionality.
		Connect P014 (J3:20) (DAC Output) to P001 (J4:10) (ADC Channel 1).

	For FPB-RA4E2, FPB-RA6E2:
		Connect P014 (J4:21) (DAC Output) to P000 (J4:32) (ADC Channel 0).

	For EK-RA8P1 V2:
		The user must set the configuration switches (SW6) as below to use the on-board
		debug functionality.
		+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+
		| SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |
		+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+
		|  OFF  |  OFF  |  OFF  |  OFF  |  ON   |  OFF  |  ON   |  ON   |  ON   |   ON   |
		+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+
		Connect P014 (J3:22) (DAC Output) to P001 (J3:14) (ADC Channel 1).

Note:
1) The user is expected to enter data not exceeding 15 bytes in size.
   Operation is not guaranteed for any user input value other than integer (e.g., char, float, special char)
   through the terminal.
   Example: Only the integer part of float values will be processed.

2) For DAC input as 0, ADC output will not be 0 because of offset correction value. Hence, 0 is not considered
   in the valid range.

3) ADC output is in 12-bit/16-bit range.

4) For RSSK-RA6T1 Board, the ADC value would be approx. Half of DAC value because there is resistive circuit
   connected between CNB -> Pin 5 and P000 of MCU.

5) To view output logs on a serial terminal application (e.g., Tera Term), configure the settings as shown below:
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
