# Audio Playback PWM

This example project demonstrates Audio Playback with PWM module's functionality. It uses ADPCM module to decode the PCM data. The Decoded PCM data is in signed 16-bit format. The application converts this signed PCM data into unsigned PCM data and provides the converted unsigned data to the audio playback with PWM module. The converted unsigned data is provided as input and output is generated as PWM signal. Error and info messages will be printed on the terminal.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects.

## Required Resources ##
To build and run the Audio Playback PWM example project, the following resources are needed.

### Software ###
1. Refer to the software required section in [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf)  

### Hardware ###
* Supported RA boards: EK-RA2A1, EK-RA2L1, EK-RA4M1, EK-RA4M2, EK-RA4M3, EK-RA4W1, EK-RA6M1, EK-RA6M2, EK-RA6M3, EK-RA6M4, RSSK-RA6T1, EK-RA6M5, FPB-RA4E1, FPB-RA6E1, MCK-RA6T2, EK-RA4E2, EK-RA6E2, MCK-RA4T1, MCK-RA6T3, EK-RA8M1, EK-RA8D1, MCK-RA8T1, EK-RA2A2, FPB-RA8E1, EK-RA4L1, EK-RA8E2, EK-RA8P1, EK-RA4C1, MCK-RA8T2, EK-RA8D2, EK-RA8M2, FPB-RA4E2, FPB-RA6E2.
    * 1 x Renesas RA board.
    * 1 x USB cable for programming and debugging (USB cable type varies by board model).
    * 1 x Pmod AMP2 (e.g., https://digilent.com/reference/pmod/pmodamp2/).
    * 1 x Wired headset with 3.5mm audio jack.
    * Some jumper wires.

### Hardware Connections ###
* Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and debugging.
* Connect the RA board to Pmod AMP2 as shown below:

 |EK-RA2A1                       |     Pmod AMP2     |
 | :---------------------------: | :---------------: |
 | PWM_OUTPUT_PIN P109           |  AIN (Pin 1)     |
 | VCC -- (via 22k ohms resistor) | ~SHUTDOWN (Pin 4) | 
 | VCC                           |  VCC (Pin 6)      |
 | GND                           |  GAIN (Pin 2)      |
 | GND                           |  GND (Pin 5)      |


 | EK-RA2L1                     |  Pmod AMP2         |
 | :--------------------------: | :----------------: |
 | PWM_OUTPUT_PIN P111         |  AIN (Pin 1)      | 
 | VCC -- (via 22k ohms resistor)| ~SHUTDOWN (Pin 4)  | 
 | VCC                          |  VCC (Pin 6)       |  
 | GND                          |  GAIN (Pin 2)       | 
 | GND                          |  GND (Pin 5)       | 


 | EK-RA4M1, EK-RA6M1<br>EK-RA6M5, RSSK-RA6T1<br>FPB-RA4E1, FPB-RA6E1<br>EK-RA4E2, EK-RA6E2<br>MCK-RA4T1, MCK-RA6T3<br>FPB-RA4E2, FPB-RA462 | Pmod AMP2 |
 | :---------------------------------------------------------------------------------------------: | :--------: |
 | PWM_OUTPUT_PIN P500         |  AIN (Pin 1)    |  
 | VCC -- (via 22k ohms resistor)| ~SHUTDOWN (Pin 4)|  
 | VCC                          |  VCC (Pin 6)     |
 | GND                          |  GAIN (Pin 2)     |
 | GND                          |  GND (Pin 5)     |


 | EK-RA4M2, EK-RA6M3               |  Pmod AMP2        |
 | :--------------------------:    | :--------:        |
 | PWM_OUTPUT_PIN P107            |  AIN (Pin 1)     |
 | VCC -- (via 22k ohms resistor)   | ~SHUTDOWN (Pin 4) |
 | VCC                             |  VCC (Pin 6)      |
 | GND                             |  GAIN (Pin 2)      |
 | GND                             |  GND (Pin 5)      |


|	EK-RA4W1                     |    Pmod AMP2    |
| :--------------------------: | :--------: |
|	PWM_OUTPUT_PIN P501         |  AIN (Pin 1)  |
|	VCC -- (via 22k ohms resistor)| ~SHUTDOWN (Pin 4)  |
|	VCC                          |  VCC (Pin 6)  |
|	GND                          |  GAIN (Pin 2)  |
|	GND                          |  GND (Pin 5)  |


|	EK-RA4M3, EK-RA6M2<br>EK-RA6M4, EK-RA8M1<br>EK-RA8D1|        Pmod AMP2|                     
| :--------------------------: | :--------: |
|	PWM_OUTPUT_PIN P713       |  AIN (Pin 1)  |
|	VCC -- (via 22k ohms resistor)| ~SHUTDOWN (Pin 4)  |
|	VCC                        |  VCC (Pin 6)  |
|	GND                        |  GAIN (Pin 2)  |
|	GND                        |  GND (Pin 5)  |


|	MCK-RA6T2                    |     Pmod AMP2|
| :--------------------------: | :--------: |
|	PWM_OUTPUT_PIN <br>PB04 (CN4:29) |  AIN  (Pin 1)  |
|	VCC --(via 22k ohms resistor)| ~SHUTDOWN (Pin 4)  |
|	VCC                          |  VCC (Pin 6)  |
|	GND                          |  GAIN (Pin 2)  |
|	GND                          |  GND (Pin 5)  |


|	MCK-RA8T1				             |              Pmod AMP2|
| :--------------------------: | :--------: |
|	PWM_OUTPUT_PIN <br>P411 (CN6:9)          |  AIN (Pin 1)  |
|	VCC --(via 22k ohms resistor) <br> (CN3:23)| ~SHUTDOWN (Pin 4)  |
|	VCC (CN3:24)                          |  VCC (Pin 6)  |
|	GND (CN3:32)                          |  GAIN (Pin 2)  |
|	GND (CN3:34)                          |  GND (Pin 5)  |


|	EK-RA2A2                     |    Pmod AMP2|
| :--------------------------: | :--------: |
|	PWM_OUTPUT_PIN <br>P503 (J1:3)  |  AIN  (Pin 1)  |
|	VCC -- (via 22k ohms resistor)| ~SHUTDOWN (Pin 4)  |
|	VCC                          |  VCC (Pin 6)  |
|	GND                          |  GAIN (Pin 2)  |
|	GND                          |  GND (Pin 5) |

 | FPB-RA8E1                       |  Pmod AMP2        |
 | :--------------------------:    | :--------:        |
 | PWM_OUTPUT_PIN<br>P107 (J1:49)  |  AIN (Pin 1)     |
 | VCC -- (via 22k ohms resistor)   | ~SHUTDOWN (Pin 4) |
 | VCC                             |  VCC (Pin 6)      |
 | GND                             |  GAIN (Pin 2)      |
 | GND                             |  GND (Pin 5)      |

 | EK-RA4L1                        |  Pmod AMP2        |
 | :--------------------------:    | :--------:        |
 | PWM_OUTPUT_PIN<br>P107 (J2:49)  |  AIN (Pin 1)     |
 | VCC -- (via 22k ohms resistor)   | ~SHUTDOWN (Pin 4) |
 | VCC                             |  VCC (Pin 6)      |
 | GND                             |  GAIN (Pin 2)      |
 | GND                             |  GND (Pin 5)      |

 | EK-RA8E2                        |  Pmod AMP2        |
 | :--------------------------:    | :--------:        |
 | PWM_OUTPUT_PIN<br>P107 (J3:21)  |  AIN  (Pin 1)     |
 | VCC -- (via 22k ohms resistor)   | ~SHUTDOWN (Pin 4) |
 | VCC                             |  VCC (Pin 6)      |
 | GND                             |  GAIN (Pin 2)      |
 | GND                             |  GND (Pin 5)      |

 | EK-RA8P1, EK-RA8D2              |  Pmod AMP2        |
 | :--------------------------:    | :--------:        |
 | PWM_OUTPUT_PIN<br>P713 (J1:35)  |  AIN  (Pin 1)     |
 | VCC -- (via 22k ohms resistor)   | ~SHUTDOWN (Pin 4) |
 | VCC                             |  VCC (Pin 6)      |
 | GND                             |  GAIN (Pin 2)      |
 | GND                             |  GND (Pin 5)      |

 | EK-RA4C1                        |  Pmod AMP2        |
 | :--------------------------:    | :--------:        |
 | PWM_OUTPUT_PIN<br>P107 (J2:47)  |  AIN  (Pin 1)     |
 | VCC -- (via 22k ohms resistor)   | ~SHUTDOWN (Pin 4) |
 | VCC                             |  VCC (Pin 6)      |
 | GND                             |  GAIN (Pin 2)      |
 | GND                             |  GND (Pin 5)      |

For EK-RA4C1: The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3 and turn OFF SW4-4 to use the on-board debug functionality.

 | MCK-RA8T2                        |  Pmod AMP2        |
 | :--------------------------:    | :--------:        |
 | PWM_OUTPUT_PIN<br>P800 (CN4:11)  |  AIN  (Pin 1)     |
 | VCC -- (via 22k ohms resistor) <br> (CN3:23)  | ~SHUTDOWN (Pin 4) |
 | VCC (CN3:24)                     |  VCC (Pin 6)      |
 | GND (CN4:31)                     |  GAIN (Pin 2)      |
 | GND (CN4:32)                     |  GND (Pin 5)      |

 | EK-RA8M2                        |  Pmod AMP2        |
 | :--------------------------:    | :--------:        |
 | PWM_OUTPUT_PIN<br>P713 (J2:4)   |  AIN  (Pin 1)     |
 | VCC -- (via 22k ohms resistor)   | ~SHUTDOWN (Pin 4) |
 | VCC                              |  VCC (Pin 6)      |
 | GND                             |  GAIN (Pin 2)      |
 | GND                             |  GND (Pin 5)      |

 For EK-RA8M2: The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
* [FSP Known Issues](https://github.com/renesas/fsp/issues)

# Project Notes #
## System Level Block Diagram ##
High level block diagram of the system is shown below:

![block_diagram](images/block_diagram.jpg "High Level Block Diagram")

## FSP Modules Used ##
List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage | Searchable Keyword |
|-------------|-----------------------------------------------|-----------------------------------------------|
| Audio Playback PWM Driver | The Audio Playback with PWM middleware is used to play audio streams at user selected playback rate using PWM hardware on AGT timers. | Audio Playback PWM |
| ADPCM Decoder | The ADPCM Audio Decoder is used to decode 4-bit ADPCM input data into 16-bit PCM output data. | ADPCM Decoder |
| DTC | DTC is used to transfer the audio data at faster rate without using the CPU. | r_dtc |
| AGT | AGT is used to perform PWM mode operation. | r_agt |

## Module Configuration Notes ##
This section describes FSP Configurator properties which are important or different from those selected by default.

Note: The configuration shown in this document is based on the original target board (e.g., MCK-RA8T2). Some settings may differ on other supported boards due to hardware differences.

**Configuration Properties for using Audio Playback PWM**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > g_rm_audio_playback Audio Playback PWM (rm_audio_playback_pwm) > Properties > Settings > Property > Module g_rm_audio_playback Audio Playback PWM (rm_audio_playback_pwm) > General > Playback Speed (Hz) | 44100 | 16000 | Playback speed is set to 16KHz to match the sampling rate used to encode data used as input for playback. |

**Configuration Properties for using AGT**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > g_timer0 Timer, Low-Power (r_agt) > Properties > Settings > Property > Common > Pin Output Support | Disabled | Enabled | Configures AGT pin for output. |
| configuration.xml > Stacks > g_timer0 Timer, Low-Power (r_agt) > Properties > Settings > Property > Module g_timer0 Timer, Low-Power (r_agt) > Output > AGTOA Output | Disabled | Start Level High | Configures AGTOA for output. |
| configuration.xml > Stacks > g_timer0 Timer, Low-Power (r_agt) > Properties > Settings > Property > Module g_timer0 Timer, Low-Power (r_agt) > Interrupts > Underflow Interrupt Priority | Disabled | Priority 12 |Priority set for optimum functioning of MCU. |

**Configuration Properties for using DTC**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > g_transfer0 Transfer (r_dtc) > Properties > Settings > Property > Module g_transfer0 (r_dtc) > Activation Source | Disabled | AGTx INT (AGT interrupt) | This is enabled to interrupt CPU and notify application that all audio samples have been output. |

The table below lists the FSP provided API used at the application layer by this example project.

| API Name    | Usage                                                                          |
|-------------|--------------------------------------------------------------------------------|
| RM_ADPCM_DECODER_Open | This API is used to initialize ADPCM audio decoder device. |
| RM_ADPCM_DECODER_Close | This API is used to close the ADPCM decoder device. |
| RM_ADPCM_DECODER_Decode | This API is used to decode 4bit ADPCM data to 16bit PCM data. |
| RM_AUDIO_PLAYBACK_PWM_Open | This API is used to open and configure the Audio Playback with PWM driver. |
| RM_AUDIO_PLAYBACK_PWM_Close | This API is used to close the module driver. |
| RM_AUDIO_PLAYBACK_PWM_Start | This API is used to start the audio playback PWM module. |
| RM_AUDIO_PLAYBACK_PWM_Play | This API is used to play a single audio buffer by input samples. |
| RM_AUDIO_PLAYBACK_PWM_Stop | This API is used to stop the audio playback PWM module. |

* Callback:  
g_rm_audio_playback_callback function is called to identify the audio playback events and perform operation as per the received events. Also, there is only one event available in the EP, which is used to signal when the audio play is complete.
1. When an event AUDIO_PLAYBACK_EVENT_PLAYBACK_COMPLETE is received the audio playback application sets the playback started and completed flag.

## Verifying Operation ##
1. Before running the example project, make sure [Hardware Connections](#hardware-connections) are completed.
2. Import, generate and build the example project.
3. Now open a serial terminal application (e.g., Tera Term) and perform operation as per menu option.
	* To make sure the received data shows properly, the user needs to set:
		* [Setup] -> [Terminal...] -> [New-line] -> Select [Receive: CR] & [Transmit: CR].

	* To echo back characters typed in Tera Term, the user needs to enable it through:
		* [Setup] -> [Terminal...] -> Check [Local echo].

	* The configuration parameters of the serial port on the serial terminal application:
		* Port: The port is provided by the J-Link On-Board.
		* Speed: 115200
		* Data: 8 bit
		* Parity: none
		* Stop bits: 1 bit
		* Flow control: none
4. Debug or flash the EP to the RA board.  
5. Hear the audio playback sound using the wired headset after selecting play audio from menu option.

The images below showcase the output on the terminal for Audio Playback:

![audio_playback_pwm_menu](images/audio_playback_pwm_menu.jpg "The EP menu")


![audio_playback_pwm_operation](images/audio_playback_pwm_operation.jpg "The EP operation")

**Note:** The user is expected to enter data not exceeding 15 bytes in size. Operation is not guaranteed for any user input value other than integer (e.g., float, char, special character) through the terminal.

## Special Topics ##
### Input Data ###
1. Get a 16Khz wav file.
2. Encode the wav file into ADPCM data using [online wav to ADPCM converter tool](https://convertio.co).
3. With #2 step encoded ADPCM binary data will be generated.
4. This binary data can be converted into hex data format (.txt file) using [online bin-to-hex converter tool](http://tomeko.net/online_tools/file_to_hex.php?lang=en).
5. For the example project the converted ADPCM data from #4 is stored in the audio_playback_pwm_ep.c file.
