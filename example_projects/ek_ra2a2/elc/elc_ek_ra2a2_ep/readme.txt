/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	This example project demonstrates the basic usage of ELC driver. ELC Software Event, GPT channel X and GPT channel
	Y events are linked using ELC. The start source for GPT channel X and GPT channel Y is ELC Software Event, and the
	stop source for GPT channel Y is GPT channel X counter overflow. GPT channel X runs in One-Shot mode, and GPT
	channel Y runs in Saw-wave PWM mode. On giving a valid terminal input, an ELC Software Event is generated that
	triggers LED blinking. LED stops blinking after 5 seconds when GPT channel X expires.

	For FPB-RA0E1, FPB-RA0E2, FPB-RA0L1:
	This example project demonstrates the basic usage of ELC driver. ELC Software Event, TAU channel X and TAU channel
	Y events are linked using ELC. The start source for TAU channel Y is ELC Software Event and start source for TAU
	channel X is end of counter TAU channel Y. TAU channel Y runs in Delay Counter mode, and TAU channel X runs in
	One-Shot Pulse Output mode. On giving a valid terminal input, an ELC Software Event is generated that turns ON
	LED1 after 1 second. LED1 turns ON for 2 seconds until request pulse width expires.

	Note: Channels X and Y are specific to each board.

2. Hardware Requirements:
	Supported RA boards: EK-RA2A1, EK-RA2A2, EK-RA2E1, EK-RA2E2, EK-RA2L1, EK-RA2L2, EK-RA4C1, EK-RA4E2,
	                     EK-RA4L1, EK-RA4M1, EK-RA4M2, EK-RA4M3, EK-RA4W1, EK-RA6E2, EK-RA6M1, EK-RA6M2,
	                     EK-RA6M3, EK-RA6M3G, EK-RA6M4, EK-RA6M5, EK-RA8D1, EK-RA8D2, EK-RA8E2, EK-RA8M1,
	                     EK-RA8M2, EK-RA8P1, FPB-RA0E1, FPB-RA0E2, FPB-RA0L1, FPB-RA2E3, FPB-RA2T1, FPB-RA4E1,
	                     FPB-RA6E1, FPB-RA8E1, MCK-RA4T1, MCK-RA6T2, MCK-RA6T3, MCK-RA8T1, MCK-RA8T2, RSSK-RA6T1,
	                     FPB-RA4E2, FPB-RA6E2.
	1 x Renesas RA board.
	1 x USB cable for programming and debugging (USB cable type varies by board model).

3. Hardware Connections:
	Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming
	and debugging.

	For EK-RA2L1:
		Connect P414 (J1:4) to P505 (J3:6).

	For EK-RA2E1:
		Connect P212 to P913 (LED3).

	For EK-RA6M5:
		Connect P414 (J1:32) to P006 (J4:28).

	For FPB-RA4E1:
		Connect P104 (J4:21) to P407 (J3:25) (LED2).

	For FPB-RA2E3:
		The user must close E25, E28, E46, E47 to use J-Link OB VCOM for serial terminal (UART).
		Connect P102 (J4:10) to P213 (J3:7) (LED1).

	For EK-RA2A2:
		Connect P105 (J4:16) to P307 (J3:16) (LED1).

	For FPB-RA0E1:
		Connect P213 (J1:5) to P008 (J2:30) (LED1).

	For FPB-RA0E2:
		To use P103 for LED1, the user must close E28.
		Connect P104 (J2:12) to P103 (J2:13) (LED1).

	For EK-RA2L2:
		Connect P500 (J3:3) to P204 (J2:17) (LED1).

	For FPB-RA2T1:
		The user must Close E8, E15 and Cut E10 to use P213 for LED1.

	For EK-RA4C1:
		The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3 and turn OFF SW4-4 to use
		the on-board debug functionality.

	For FPB-RA0L1:
		The user must place jumper J9 on pins 1-2 to use the on-board debug functionality.
		To use P002 for LED1, the user must close E20.
		Connect P409 (J1:10) to P002 (J2:22) (LED1).

	For EK-RA8M2:
		The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4,
		5-6, 7-8 to use the on-board debug functionality.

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
