# Introduction #
The example project demonstrates the configuration of the DAC, AGT, and DTC to generate a continuous sinusoidal signal. The user will define the samples per period and frequency in Hz of the desired output wave via the terminal. The samples per period are used to compute and store one period of the sinusoidal in a lookup table (LUT), and the frequency is used to set the AGT period to the appropriate sampling rate. The AGT generates an interrupt that triggers the DTC to transfer the next value of the LUT to the DADR0 register. The output sinusoidal wave will oscillate between the minimum and maximum DAC values at the user-specified samples per period and frequency.

For MCK-RA8T1: The AGT generates an interrupt which triggers the DTC to transfer the next value of the LUT to the DADR1 register.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects and [readme.txt](./readme.txt) for specifics of the operation.

## Required Resources ##
To build and run the DAC AGT Periodic Signal Generator example project, the following resources are needed.

### Software ###
Refer to software requirements mentioned in [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf).

### Hardware ###
* Supported RA boards: EK-RA2A1, EK-RA2L1, EK-RA4M2, EK-RA6M4, EK-RA4E2, EK-RA6E2, MCK-RA4T1, MCK-RA6T3, EK-RA8M1, EK-RA8D1, MCK-RA8T1, FPB-RA8E1, EK-RA4L1, EK-RA8E2, EK-RA8P1, EK-RA8D2, EK-RA8M2, MCK-RA8T2, EK-RA8P1 V2, FPB-RA4E2, FPB-RA6E2.
  * 1 x Renesas RA board.
  * 1 x USB cable for programming and debugging (USB cable type varies by board model).
  * Optional hardware to view waveform: Oscilloscope and probes.

### Hardware Connections ###
* Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and debugging.
* Optional: To capture the output signal from the DAC, set up the connection as shown below:
  * Connect oscilloscope probes to the DAC output and GND pin.
  * For EK-RA2L1, EK-RA4M2, EK-RA6M4, EK-RA4E2, EK-RA6E2, MCK-RA4T1, MCK-RA6T3, EK-RA8M1, EK-RA8D1:
    * P014 is DA0 output.
  * For EK-RA2A1:
    * P500 is DA12_0 output.
  * For MCK-RA8T1:
    * P015 (CN1:13) is DA12_1 output.
  * For FPB-RA8E1:
    * P014 (J1:34) is DA0 output.
  * For EK-RA4L1:
    * P004 (J1:7) is DA0 output.
  * For EK-RA8E2:
    * P014 (J17:2) is DA0 output.
  *	For EK-RA8P1, EK-RA8D2:
    *	P014 (J2:4) is DA0 output.
  * For EK-RA8M2:
    * The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
    * P014 (J3:20) is DA0 output.
  * For MCK-RA8T2:
    * P014 (CN2:28) is DA0 output.
  * EK-RA8P1 V2:
    * The user must set the configuration switches (SW6) as below to use the on-board debug functionality.
      
      | SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |
      |:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:------:|
      |  OFF  |  OFF  |  OFF  |  OFF  |  ON   |  OFF  |  ON   |  ON   |  ON   |   ON   |

    * P014 (J3:22) is DA0 output.
  * For FPB-RA4E2:
    * P014 (J4:21) is DA0 output.
  * For FPB-RA6E2:
    * P014 (J4:21) is DA0 output.

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
- [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
- [FSP Known Issues](https://github.com/renesas/fsp/issues)

# Project Notes # 
![dac agt block diagram](./images/dac_agt_periodic_signal_generator_bd.png "DAC AGT Periodic Signal Generator Block Diagram")

## FSP Modules Used ##
List of all the various modules that are used in this example project. Refer to the FSP User's Manual for further details on each module listed below.

| Module Name | Usage  | Searchable Keyword (using New Stack > Search) |
|-------------|-----------------------------------------------|-----------------------------------------------|
| DAC | DAC is used to generate the output sinusoid signal. | DAC |
| AGT | AGT is used to trigger the DTC transfer. | AGT | 
| DTC | DTC is used to transfer values from the look up table to the DAC data register. | DTC |  

## Module Configuration Notes ##
This section describes FSP Configurator properties that are important or different from those selected by default. 

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > g_timer0 Timer, Low-Power (r_agt) > Properties > Settings > Property > Module g_timer0 Timer, Low-Power (r_agt) > Interrupts > Underflow Interrupt Priority | Disabled | Priority 1 | This configures the AGT to interrupt with priority 1 when the counter underflow. |
| configuration.xml > Stacks > g_transfer0 Transfer (r_dtc) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dtc) > Mode | Normal | Repeat | This configures the DTC transfer address to return to the start of the look up table after the number of data transfers reaches the specified repeat size. |
| configuration.xml > Stacks > g_transfer0 Transfer (r_dtc) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dtc) > Source Address Mode | Fixed | Incremented | This configures the DTC's source address to increment to the next value in the look up table after each transfer is completed. |
| configuration.xml > Stacks > g_transfer0 Transfer (r_dtc) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dtc) > Activation Source | Disabled | AGT0 INT (AGT interrupt) | This configures the AGT interrupt to activate the DTC transfer, triggering the transfer of a value in the look up table to the DAC data register. |

## API Usage ##
The table below lists the FSP provided API used at the application layer by this example project.

| API Name    | Usage                                                                          |
|-------------|--------------------------------------------------------------------------------|
| R_DAC_B_Open | This API is used to initialize the DAC channel. |
| R_DAC_B_Start | This API is used to start the D/A conversion output. |
| R_AGT_Open | This API is used to initialize the AGT module instance. |
| R_AGT_PeriodSet | This API is used to update the number of counts in the AGT period. |
| R_AGT_Start | This API is used to start the AGT timer. |
| R_DTC_Open | This API is used to initialize the DTC module and configures the DTC vector table. |
| R_DTC_Reconfigure | This API is used to reconfigure the DTC data transfer destination, source, and length. |
| R_FSP_SystemClockHzGet | This API is used to get the frequency of the clock operating the AGT counts. |

## Verifying Operation ##
1. Import, build and debug the EP (see section Starting Development of **FSP User Manual**). Before running the example project, set up the hardware connection properly mentioned in [Hardware Connections](#hardware-connections) section.
2. Open the terminal to set the desired specifications for the output wave.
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

The EP operation:

![dac_agt_periodic_signal_generator_operation](./images/dac_agt_periodic_signal_generator_operation.png "DAC AGT Periodic Signal Generator Operation")

## Special Topics ##

### Generating Different Periodic Signals ###
This program generates a continuous output signal by repeatedly iterating through one period of the sine function in a lookup table. The user can generate additional periodic signals with this program by replacing the sine function with other periodic functions in the code section for calculating the lookup table.

**E.g., Triangle Wave:**

To edit the program to generate a triangle wave, replace the code in **generate_lut()** function of **periodic_signal_generator_ep.c** file with the following code:

```c
        int duty_cycle = 50;
        int cutoff = (input_spp) * (duty_cycle / 100);
        uint16_t b = (uint16_t)(4095 + (4095 / (input_spp - cutoff)) * cutoff);
        uint16_t m1 = (uint16_t)(4095 / cutoff);
        uint16_t m2 = (uint16_t)(-4095 / (input_spp - cutoff));

        for (int i = 0; i < cutoff; ++i )
        {
            look_up_table[i] = (uint16_t)(m1 * i);
        }

        for (int i = cutoff; i < input_spp; ++i)
        {
            look_up_table[i] = (uint16_t)(m2 * i + b);
        }
```
