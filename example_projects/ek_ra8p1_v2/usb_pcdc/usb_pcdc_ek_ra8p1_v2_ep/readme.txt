/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	This Example project demonstrates the functionality of usb_pcdc driver on Renesas RA MCUs using RA boards.
	To run this example project, use the following instructions:

	For EK-RA4M2, EK-RA4M3, EK-RA6M3, EK-RA6M3G, EK-RA6M4, EK-RA6M5, EK-RA8M1, EK-RA8D1, EK-RA4L1:
		1. On power up or RESET, the three user LEDs (blue LED1, green LED2 and red LED3) start blinking at
		   1 Hz frequency and at 90% intensity.
		Note: The debug LED (LED5) will blink or light up orange, this can be ignored for now.
		2. Press the first user button (S1) on the board to change the blinking frequency of the user LEDs.
		   With every press of the first user button (S1), the frequency will switch from 1 Hz to 5 Hz to
		   10 Hz and cycle back.
		3. Press the second user button (S2) on the board to change the intensity of the user LEDs. With every
		   press of the user button (S2), the intensity will switch from 90% to 50% to 10% and cycle back.
		4. On the host PC, open Windows Device Manager. Expand Ports (COM & LPT), locate USB Serial Device
		   (COMxx) and note down the COM port number for reference in the next step.
		5. Open the serial port of the device using Tera Term and press Enter key.
		6. Follow the instructions displayed in the Tera Term window.

	For EK-RA2A1, EK-RA4M1, EK-RA6M1, EK-RA6M2:
		1. On power up or RESET, the user LED (red LED1) start blinking at 1 Hz frequency and at 90% intensity.
		Note: The debug LED (LED2) will blink or light up orange, this can be ignored for now.
		2. Press the first user button (S1) on the board to change the blinking frequency of the user LED.
		   With every press of the first user button (S1), the frequency will switch from 1 Hz to 5 Hz to 10 Hz
		   and cycle back.
		3. On the host PC, open Windows Device Manager. Expand Ports (COM & LPT), locate USB Serial Device
		   (COMxx) and note down the COM port number for reference in the next step.
		4. Open the serial port of the device using Tera Term and press Enter key.
		5. Follow the instructions displayed in the Tera Term window.

	For EK-RA4E2:
		1. On power up or RESET, the two user LEDs (blue LED1, green LED2) start blinking at 1 Hz frequency and
		   at 90% intensity.
		Note: The debug LED (LED6) will blink or light up orange; this can be ignored for now.
		2. Press the first user button (S1) on the board to change the blinking frequency of the user LEDs. 
		   With every press of the first user button (S1), the frequency will switch from 1 Hz to 5 Hz to 10 Hz
		   and cycle back.
		3. Press the second user button (S2) on the board to change the intensity of the user LEDs. With every
		   press of the user button (S2), the intensity will switch from 90% to 50% to 10% and cycle back.
		4. On the host PC, open Windows Device Manager. Expand Ports (COM & LPT), locate USB Serial Device
		   (COMxx) and note down the COM port number for reference in the next step.
		5. Open the serial port of the device using Tera Term and press Enter key.
		6. Follow the instructions displayed in the Tera Term window.

	For EK-RA6E2:
		1. On power up or RESET, the two user LEDs (blue LED1, red LED3) start blinking at 1 Hz frequency and
		   at 90% intensity.
		Note: The debug LED (LED6) will blink or light up orange; this can be ignored for now.
		2. Press the first user button (S1) on the board to change the blinking frequency of the user LEDs.
		   With every press of the first user button (S1), the frequency will switch from 1 Hz to 5 Hz to 10 Hz
		   and cycle back.
		3. Press the second user button (S2) on the board to change the intensity of the user LEDs. With every
		   press of the user button (S2), the intensity will switch from 90% to 50% to 10% and cycle back.
		4. On the host PC, open Windows Device Manager. Expand Ports (COM & LPT), locate USB Serial Device
		   (COMxx) and note down the COM port number for reference in the next step.
		5. Open the serial port of the device using Tera Term and press Enter key.
		6. Follow the instructions displayed in the Tera Term window.

	For MCK-RA8T1:
		1. On power up or RESET, the four user LEDs (LED1, LED2, LED3 and LED4) start blinking at 1 Hz frequency
		   and at 90% intensity.
		Note: The debug LED (LED5) will blink or light up orange, this can be ignored for now.
		2. Press the button BTN1 on the Pmod BTN to change the blinking frequency of the user LEDs.
		   With every press of the button BTN1, the frequency will switch from 1 Hz to 5 Hz to 10 Hz and cycle back.
		3. Press the button BTN3 on the Pmod BTN to change the intensity of the user LEDs. With every press of the
		   button BTN3, the intensity will switch from 90% to 50% to 10% and cycle back.
		4. On the host PC, open Windows Device Manager. Expand Ports (COM & LPT), locate USB Serial Device
		   (COMxx) and note down the COM port number for reference in the next step.
		5. Open the serial port of the device using Tera Term and press Enter key.
		6. Follow the instructions displayed in the Tera Term window.

	For EK-RA8E2, EK-RA8P1, EK-RA8M2, EK-RA8D2, EK-RA8P1 V2:
		1. On power up or RESET, the three user LEDs (blue LED1, green LED2 and red LED3) start blinking at 
		   1 Hz frequency and at 90% intensity.
		Note: The debug LED (LED5) will blink or light up orange, this can be ignored for now.
		2. Press the first user button (SW1) on the board to change the blinking frequency of the user LEDs.
		   With every press of the first user button (SW1), the frequency will switch from 1 Hz to 5 Hz to
		   10 Hz and cycle back.
		3. Press the second user button (SW2) on the board to change the intensity of the user LEDs. With every
		   press of the user button (SW2), the intensity will switch from 90% to 50% to 10% and cycle back.
		4. On the host PC, open Windows Device Manager. Expand Ports (COM & LPT), locate USB Serial Device
		   (COMxx) and note down the COM port number for reference in the next step.
		5. Open the serial port of the device using Tera Term and press Enter key.
		6. Follow the instructions displayed in the Tera Term window.

	For MCK-RA8T2:
		1. On power up or RESET, the four user LEDs (LED2, LED3, LED5 and LED6) start blinking at 1 Hz frequency
		   and at 90% intensity.
		Note: The debug LED (LED13) will blink or light up orange, this can be ignored for now.
		2. Press the button BTN1 on the Pmod BTN to change the blinking frequency of the user LEDs.
		   With every press of the button BTN1, the frequency will switch from 1 Hz to 5 Hz to 10 Hz and cycle back.
		3. Press the button BTN3 on the Pmod BTN to change the intensity of the user LEDs. With every press of the
		   button BTN3, the intensity will switch from 90% to 50% to 10% and cycle back.
		4. On the host PC, open Windows Device Manager. Expand Ports (COM & LPT), locate USB Serial Device
		   (COMxx) and note down the COM port number for reference in the next step.
		5. Open the serial port of the device using Tera Term and press Enter key.
		6. Follow the instructions displayed in the Tera Term window.

2. Software Requirements:
	Renesas Flexible Software Package (FSP): Version 6.7.0
	e2 studio: Version 2026-10.1
	LLVM Embedded Toolchain for ARM: Version 22.1.0
	Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
	1 x Renesas RA board.
	2 x USB cable for programming and debugging (USB cable type varies by board model).
	1 x PC with at least 2 USB ports (1 for debug and 1 for COM port).
	For MCK-RA8T1, MCK-RA8T2:
		1 x Pmod BTN (e.g., https://digilent.com/reference/pmod/pmodbtn/start?srsltid=AfmBOornzbQrn0F3UdOPM6cNKmgSbCNNkBTr9feJCEmGWrlkyIHrmAmb).

4. Hardware Connections:
	For EK-RA4M2, EK-RA4M3, EK-RA6M3, EK-RA6M3G, EK-RA6M4, EK-RA6M5, EK-RA8M1 and EK-RA8D1:
		1. Connect the micro USB end of the micro USB device cable to micro-AB USB (DEBUG USB)
		   port (J10) of the respective board.
		2. Connect the other end of this cable to the USB port of the host PC. Power LED (LED4)
		   on the board lights up white, indicating that the connected board is powered on.
		3. Connect the micro USB end of the micro USB device cable to micro-AB USB Full Speed
		   port (J11) of the board. Connect the other end of this cable to USB port of the host PC.
		4. Jumper J12 placement is pins 2-3.
		5. Connect jumper J15 pins.
		Connection on EK-RA6M5:
			1. Connect P103 to P006
			2. Connect P405 to P007
			3. Connect P512 to P008

	For EK-RA4E2, EK-RA6E2:
		1. Connect the micro USB end of the micro USB device cable to micro-AB USB (DEBUG USB)
		   port (J10) of the respective board.
		2. Connect the other end of this cable to the USB port of the host PC. Power LED (LED4)
		   on the board lights up white, indicating that the connected board is powered on.
		3. Connect the micro USB end of the micro USB device cable to micro-AB USB Full Speed
		   port (J11) of the board. Connect the other end of this cable to USB port of the host PC.

	For EK-RA2A1, EK-RA4M1, EK-RA6M1, EK-RA6M2:
		1. Connect the micro USB end of the micro USB device cable to micro-AB USB (DEBUG USB)
		   port (J11) of the respective board.
		2. Connect the other end of this cable to the USB port of the host PC. Power LED (LED2)
		   on the board lights up, indicating that the connected board is powered on.
		3. Connect the micro USB end of the micro USB device cable to micro-AB USB Full Speed
		   port (J9) of the board. Connect the other end of this cable to USB port of the host PC.
		Note: For EK-RA2A1, connect VREFLO (J2) pin to AVSS0 (J2) through jumper wire to get correct
		      display of MCU die temperature.

	For MCK-RA8T1:
		1. Connect the Type-C USB end of the Type-C USB device cable to Type-C USB (DEBUG USB)
		   port (CN11) of the respective board.
		2. Connect the other end of this cable to the USB port of the host PC. Power LED (LED6)
		   on the board lights up, indicating that the connected board is powered on.
		3. Connect the Type-C USB end of the Type-C USB device cable to Type-C USB Full Speed
		   port (CN14) of the board. Connect the other end of this cable to USB port of the host PC.
		4. Jumper JP9 placement is pins 2-3.
		5. Connect jumper JP10 pins.
		Connection on MCK-RA8T1:
			1. Connect PA14 (CN2:19) to P112 (CN2:1)
			2. Connect P606 (CN4:18) to P410 (CN1:27)
			3. Connect Pmod BTN (J1:1) to Pmod (CN6:1)

	For EK-RA4L1, EK-RA8E2, EK-RA8P1, EK-RA8D2, EK-RA8M2, EK-RA8P1 V2:
		1. Connect the Type-C USB end of the Type-C USB device cable to Type-C USB (DEBUG USB)
		   port (J10) of the respective board.
		2. Connect the other end of this cable to the USB port of the host PC. Power LED (LED4)
		   on the board lights up, indicating that the connected board is powered on.
		3. Connect the Type-C USB end of the Type-C USB device cable to Type-C USB Full Speed
		   port (J11) of the board. Connect the other end of this cable to USB port of the host PC.
		Note:
		For EK-RA4L1: The user must turn ON S4-4 to select USB device mode. Set J17 jumper to pins 2-3,
		set J7 jumper to use P407 for USBFS VBUS.

		For EK-RA8M2: The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3,
		and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.

		For EK-RA8P1 V2: The user must set the configuration switches (SW6) as below to use the on-board
		debug functionality.
			+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+
			| SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |
			+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+
			|  OFF  |  OFF  |  OFF  |  OFF  |  ON   |  OFF  |  ON   |  ON   |  ON   |   ON   |
			+-------+-------+-------+-------+-------+-------+-------+-------+-------+--------+

	For MCK-RA8T2:
		1. Connect the Type-C USB end of the Type-C USB device cable to Type-C USB (DEBUG USB)
		   port (CN13) of the respective board.
		2. Connect the other end of this cable to the USB port of the host PC. Power LED (LED13)
		   on the board lights up, indicating that the connected board is powered on.
		3. Connect the Type-C USB end of the Type-C USB device cable to Type-C USB Full Speed
		   port (CN18) of the board. Connect the other end of this cable to USB port of the host PC.
		4. Jumper JP6 placement is pins 2-3.
		5. Connect jumper JP7 pins.
		6. Connect the Pmod BTN (J1) to the Pmod 2A (CN5) on the RA board. Please carefully align pin 1
		   on the Pmod BTN with pin 1 on the Pmod 2A.
