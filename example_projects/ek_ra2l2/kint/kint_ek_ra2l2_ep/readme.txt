/**********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions
**********************************************************************************************************************/

1. Project Overview:
	The example project demonstrates the typical use of the KINT HAL module APIs using matrix keypad for 4 keys
	(2x2) (row, column). It utilizes two key matrix channel masks (KINT pins) and two GPIOs which will be connected
	to keypad's columns and rows respectively. On press of each key (one at a time), row and column information for
	the key pressed will be displayed on the serial terminal.

2. Hardware Requirements:
	Supported RA boards: EK-RA2A1, EK-RA2E1, EK-RA2E2, EK-RA2L1, EK-RA2L2, EK-RA4M1, EK-RA4W1, EK-RA6M1,
	                     EK-RA6M2, EK-RA6M3, EK-RA6M3G, FPB-RA2E3, FPB-RA2T1, MCK-RA6T2, RSSK-RA6T1.
	1 x Renesas RA board.
	1 x USB cable for programming and debugging (USB cable type varies by board model).
	1 x 4x4 Matrix Membrane Keypad (Optional. e.g., https://www.digikey.sg/en/products/detail/parallax-inc/27899/3523678)
	2 x Resistors (4.7 kΩ).
	1 x Breadboard.
	Some jumper wires to connect.

3. Hardware connections settings for the project: 
	For EK-RA6M3, EK-RA6M3G, EK-RA6M2, EK-RA6M1, EK-RA4M1, EK-RA4W1, EK-RA2L1, EK-RA2E1:
		1) KINT pin (P106) -> Any column pin of keypad.
		2) KINT pin (P107) -> Any column different from above pin of keypad.
		3) GPIO     (P101) -> Any row pin of keypad.
		4) GPIO     (P102) -> Any other row pin of keypad.
        
	For RSSK-RA6T1:
		1) KINT pin (P100) -> Any column pin of keypad.
		2) KINT pin (P103) -> Any column different from above pin of keypad.
		3) GPIO     (P101) -> Any row pin of keypad.
		4) GPIO     (P102) -> Any other row pin of keypad.

	For EK-RA2A1:
		1) KINT pin (P304) -> Any column pin of keypad.
		2) KINT pin (P303) -> Any column different from above pin of keypad.
		3) GPIO     (P301) -> Any row pin of keypad.
		4) GPIO     (P302) -> Any other row pin of keypad.

	For EK-RA2E2:
		1) KINT pin (P110) -> Any column pin of keypad.
		2) KINT pin (P109) -> Any column different from above pin of keypad.
		3) GPIO     (P111) -> Any row pin of keypad.
		4) GPIO     (P112) -> Any other row pin of keypad.

	For MCK-RA6T2:
		1) KINT pin (PA08) (CN7:33) -> Any column pin of keypad.
		2) KINT pin (PA09) (CN7:31) -> Any column different from above pin of keypad.
		3) GPIO     (PA10) (CN6:3)  -> Any row pin of keypad.
		4) GPIO     (PA11) (CN6:1)  -> Any other row pin of keypad.

	For FPB-RA2E3:
		1) KINT pin (P100) -> Any column pin of keypad.
		2) KINT pin (P101) -> Any column different from above pin of keypad.
		3) GPIO     (P102) -> Any row pin of keypad.
		4) GPIO     (P103) -> Any other row pin of keypad.

	For EK-RA2L2:
		1) KINT pin (P103) (J2:36) -> Any column pin of keypad.
		2) KINT pin (P106) (J2:33) -> Any column different from above pin of keypad.
		3) GPIO     (P101) (J2:38) -> Any row pin of keypad.
		4) GPIO     (P102) (J2:37) -> Any other row pin of keypad.

	For FPB-RA2T1:
		1) KINT pin (P100) (J4:12) -> Any column pin of keypad.
		2) KINT pin (P101) (J4:11) -> Any column different from above pin of keypad.
		3) GPIO     (P102) (J4:10) -> Any row pin of keypad.
		4) GPIO     (P103) (J4:9)  -> Any other row pin of keypad.

Note:
1) External pull-down resistors (4.7 kΩ) should be properly connected to KINT pins.

2) The key must be pressed for at least 400 ms for the key event to be generated.

3) If a matrix keypad is not available, use a jumper wire to short any row pin to any KINT pin
   listed above. This generates a key event, which is displayed on the serial terminal.

4) To view output logs on a serial terminal application (e.g., Tera Term), configure the settings as shown below:
	a. To make sure the received data shows properly, the user needs to set:
		[Setup] -> [Terminal...] -> [New-line] -> Select [Receive: CR] & [Transmit: CR].

	b. The configuration parameters of the serial port on the serial terminal application:
		Port: The port is provided by the J-Link On-Board.
		Speed: 115200
		Data: 8 bit
		Parity: none
		Stop bits: 1 bit
		Flow control: none