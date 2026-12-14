# SCI I2C Master PMOD ACL  #
The example project demonstrates the typical use of the SCI I2C Master HAL module APIs. The project initializes SCI I2C Master module with the standard rate and interfaces with Pmod ACL for ADXL345. On power up, after initializing and configuring the sensor, the RA MCU will read the axis acceleration data from the sensor and display it on the terminal every time new data is detected by an external interrupt.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects and [readme.txt](./readme.txt) for specifics of operation.

## Required Resources ##
To build and run the SCI I2C Master example project, the following resources are needed.

### Software ###
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e2 studio: Version 2026-10.1
* LLVM Embedded Toolchain for ARM: Version 22.1.0
* Terminal Console Application: Tera Term or a similar application

### Hardware ###
* Supported RA boards: CK-RA6M5, EK-RA2E2, EK-RA2L2, EK-RA4C1, EK-RA4E2, EK-RA4L1, EK-RA6E2, EK-RA8D2, EK-RA8E2, EK-RA8M2, EK-RA8P1, FPB-RA2T1, FPB-RA8E1, MCK-RA4T1, MCK-RA6T3, MCK-RA8T1, MCK-RA8T2, FPB-RA4E2, FPB-RA6E2, EK-RA8P1 V2.
	* 1 x Renesas RA board.
	* 1 x Pmod ACL (e.g., https://digilent.com/reference/pmod/pmodacl/start).
	* 1 x USB cable for programming and debugging (USB cable type varies by board model).
	* 2 x Resistors (from 1k to 4.7k ohms).
	* Some jumper wires.

### Hardware Connections ###
* Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and debugging.
* Connect the Pmod ACL to the RA board according to the instructions below for each board type:

| Pmod ACL      |  
|:------------------------|
|J2 is used for I2C communication. |   
|J1 is used for SPI communication and interrupt pins. |

| CK-RA6M5                 |        |    Pmod ACL    |
|:------------------------:|:------:|:-------------:|
| IRQ11 P006               | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL3 P706                | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA3 P707                | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin                 | ---->  | GND ( J2 - Pin 3/7 )   |
|  VCC pin                 | ---->  | VCC  ( J2 - Pin 4/8 )  |
 
| EK-RA2E2                 |        |    Pmod ACL    |
|:------------------------:|:------:|:-------------:|
| IRQ4 P102                | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL9 P103                | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA9 P101                | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin                 | ---->  | GND ( J2 - Pin 3/7 )   |
|  VCC pin                 | ---->  | VCC  ( J2 - Pin 4/8 )  |	

| EK-RA4E2 <br> EK-RA6E2   |        |    Pmod ACL    |
|:------------------------:|:------:|:-------------:|
| IRQ6 P409                |---->   | INT1 ( J1 - Pin 8 )    |
| SCL0 P410                | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA0 P411                | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin                 | ---->  | GND ( J2 - Pin 3/7 )   |
|  VCC pin                 | ---->  | VCC  ( J2 - Pin 4/8 )  |		

| MCK-RA4T1 <br> MCK-RA6T3 |        |    Pmod ACL    |
|:------------------------:|:------:|:-------------:|
| IRQ6 P301                | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL9 P110                | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA9 P109                | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin                 | ---->  | GND ( J2 - Pin 3/7 )   |
|  VCC pin                 | ---->  | VCC  ( J2 - Pin 4/8 )  |		

| MCK-RA8T1                |        |    Pmod ACL    |
|:------------------------:|:------:|:-------------:|
| IRQ2 P100 <br> (CN2:7)   | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL9 P113 <br> (CN1:33)  | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA9 P112 <br> (CN2:1)   | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin  <br> (CN1:34)  | ---->  | GND ( J2 - Pin 3/7 )   |
|  VCC pin  <br> (CN1:24)  | ---->  | VCC  ( J2 - Pin 4/8 )  |		

| FPB-RA8E1                |        |    Pmod ACL    |
|:------------------------:|:------:|:-------------:|
| IRQ9 P414 <br> (J4:17)   | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL0 P602 <br> (J3:5)    | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA0 P603 <br> (J3:6)    | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin  <br> (J3:20)   | ---->  | GND  ( J2 - Pin 3/7 )  |
|  VCC pin  <br> (J3:1)    | ---->  | VCC  ( J2 - Pin 4/8 )  |		

| EK-RA4L1                 |        |    Pmod ACL    |
|:------------------------:|:------:|:-------------:|
| IRQ0 P105 <br> (J3:12)   | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL1 P608 <br> (J2:37)   | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA1 P115 <br> (J2:35)   | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin  <br> (J3:25)   | ---->  | GND  ( J2 - Pin 3/7 )  |
|  VCC pin  <br> (J3:1)    | ---->  | VCC  ( J2 - Pin 4/8 )  |	

| EK-RA2L2                 |        |    Pmod ACL    |
|:------------------------:|:------:|:-------------:|
| IRQ3 P004 <br> (J1:3)    | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL0 P100 <br> (J2:39)   | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA0 P101 <br> (J2:38)   | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin  <br> (J2:40)   | ---->  | GND  ( J2 - Pin 3/7 )  |
|  VCC pin  <br> (J2:2)    | ---->  | VCC  ( J2 - Pin 4/8 )  |

| EK-RA8E2                 |        |    Pmod ACL    |
|:------------------------:|:------:|:-------------:|
| IRQ4 P411 <br> (J2:25)   | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL1 P401 <br> (J2:3)    | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA1 P400 <br> (J2:2)    | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin  <br> (J2:39)   | ---->  | GND  ( J2 - Pin 3/7 )  |
|  VCC pin  <br> (J2:1)    | ---->  | VCC  ( J2 - Pin 4/8 )  |

| EK-RA8P1 <br> EK-RA8D2  |        |    Pmod ACL    |
|:-----------------------:|:------:|:-------------:|
| IRQ15 P012 <br> (J2:25) | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL0 P602 <br> (J4:8)   | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA0 P603 <br> (J4:4)   | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin  <br> (J2:39)  | ---->  | GND  ( J2 - Pin 3/7 )  |
|  VCC pin  <br> (J2:40)  | ---->  | VCC  ( J2 - Pin 4/8 )  |

| FPB-RA2T1                |        |    Pmod ACL    |
|:------------------------:|:------:|:-------------:|
| IRQ4 P111 <br> (J4:4)    | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL2 P301 <br> (J3:23)   | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA2 P302 <br> (J3:22)   | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin  <br> (J2:6)    | ---->  | GND  ( J2 - Pin 3/7 )  |
|  VCC pin  <br> (J2:4)    | ---->  | VCC  ( J2 - Pin 4/8 )  |

| EK-RA4C1                 |        |    Pmod ACL    |
|:------------------------:|:------:|:-------------:|
| IRQ15 P513 <br> (J3:12)  | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL1 P608 <br> (J2:37)   | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA1 P115 <br> (J2:35)   | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin  <br> (J2:1)    | ---->  | GND  ( J2 - Pin 3/7 )  |
|  VCC pin  <br> (J1:1)    | ---->  | VCC  ( J2 - Pin 4/8 )  |

For EK-RA4C1: The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3 and turn OFF SW4-4 to use the on-board debug functionality.

| MCK-RA8T2                |        |    Pmod ACL   |
|:------------------------:|:------:|:-------------:|
| IRQ17 P710 <br> (CN6:1)  | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL0 P602 <br> (CN1:31)  | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA0 P603 <br> (CN1:33)  | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin  <br> (CN1:25)  | ---->  | GND  ( J2 - Pin 3/7 )  |
|  VCC pin  <br> (CN1:23)  | ---->  | VCC  ( J2 - Pin 4/8 )  |

| EK-RA8M2                 |        |    Pmod ACL   |
|:------------------------:|:------:|:-------------:|
| IRQ0 P806 <br> (J4:12)   | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL0 P602 <br> (J3:40)   | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA0 P603 <br> (J37:3)   | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin  <br> (J3:39)   | ---->  | GND  ( J2 - Pin 3/7 )  |
|  VCC pin  <br> (J3:1)    | ---->  | VCC  ( J2 - Pin 4/8 )  |

For EK-RA8M2: The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.

| FPB-RA4E2                |        |    Pmod ACL    |
|:------------------------:|:------:|:-------------:|
| IRQ4 P111 <br> (J4:4)    | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL9 P110 <br> (J4:3)    | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA9 P109 <br> (J4:2)    | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin  <br> (J4:8)    | ---->  | GND ( J2 - Pin 3/7 )   |
|  VCC pin  <br> (J4:7)    | ---->  | VCC  ( J2 - Pin 4/8 )  |

| FPB-RA6E2                |        |    Pmod ACL    |
|:------------------------:|:------:|:-------------:|
| IRQ4 P111 <br> (J4:4)    | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL9 P110 <br> (J4:3)    | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA9 P109 <br> (J4:2)    | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin  <br> (J4:8)    | ---->  | GND ( J2 - Pin 3/7 )   |
|  VCC pin  <br> (J4:7)    | ---->  | VCC  ( J2 - Pin 4/8 )  |

For EK-RA8P1 V2: The user must set the configuration switches (SW6) as below to use the on-board debug functionality.

| SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |  
|-------|-------|-------|-------|-------|-------|-------|-------|-------|--------|  
|  OFF  |  OFF  |  OFF  |  OFF  |  ON   |  OFF  |  ON   |  ON   |  ON   |   ON   |  

| EK-RA8P1 V2              |        |    Pmod ACL    |
|:------------------------:|:------:|:-------------:|
| IRQ15 P012 <br> (J4:8)   | ---->  | INT1 ( J1 - Pin 8 )    |
| SCL0  P602 <br> (J17:11) | ---->  | SCL  ( J2 - Pin 1/5 )  |
| SDA0  P603 <br> (J3:25)  | ---->  | SDA  ( J2 - Pin 2/6 )  |
|  GND pin  <br> (J4:21)   | ---->  | GND ( J2 - Pin 3/7 )   |
|  VCC pin  <br> (J4:1)    | ---->  | VCC  ( J2 - Pin 4/8 )  |

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
- [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
- [FSP Known Issues](https://github.com/renesas/fsp/issues)

# Project Notes #

## System Level Block Diagram ##
High level block diagram of the system is as shown below:  
![sci_i2c](images/sci_i2c_hld.png "High Level Block Diagram")

## FSP Modules Used ##
List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage | Searchable Keyword  |
|-------------|-----------------------------------------------|-----------------------------------------------|
| SCI I2C Master | SCI I2C Master is used to communicate with the sensor. | r_sci_i2c/r_sci_b_i2c |
| External IRQ | External IRQ is used to detect sensor data is ready. | r_icu |

## Module Configuration Notes ##
This section describes FSP Configurator properties which are important or different from those selected by default.  
The SCI channel and ICU channel depend on the board type. Refer to the Hardware Connections section for information on how to select the correct channel.

**Configuration Properties for using SCI I2C Master**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
|-----------------------------------------|-------------------|----------------|------------|
| configuration.xml > g_sci_i2c_master I2C Master (r_sci_i2c) > Settings > Property > Common > DTC on Transmission and Reception | Disabled | Enabled | Enable DTC for transmission and reception. |
| configuration.xml > g_sci_i2c_master I2C Master (r_sci_i2c) > Settings > Property > Module g_sci_i2c_master I2C Master (r_sci_i2c) > Channel | 0 | 9 | Use SCI I2C Master Channel 9 to communicate with the sensor. For FPB-RA8E1, use default channel 0. |
| configuration.xml > g_sci_i2c_master I2C Master (r_sci_i2c) > Settings > Property > Module g_sci_i2c_master I2C Master (r_sci_i2c) > Rate | Standard | Standard | Select communication speed with the sensor. |
| configuration.xml > g_sci_i2c_master I2C Master (r_sci_i2c) > Settings > Property > Module g_sci_i2c_master I2C Master (r_sci_i2c) > Slave Address | 0x00 | 0x1D | Specific slave address of the Pmod ACL ADXL345. |
| configuration.xml > g_sci_i2c_master I2C Master (r_sci_i2c) > Settings > Property > Module g_sci_i2c_master I2C Master (r_sci_i2c) > Address Mode | 7-Bit | 7-Bit | Specific address mode of the Pmod ACL ADXL345. |
| configuration.xml > g_sci_i2c_master I2C Master (r_sci_i2c) > Settings > Property > Module g_sci_i2c_master I2C Master (r_sci_i2c) > Callback | sci_i2c_master_callback | sci_i2c_master_callback | It is called from the interrupt service routine (ISR) upon IIC transaction completion reporting the transaction status. |
| configuration.xml > g_sci_i2c_master I2C Master (r_sci_i2c) > Settings > Property > Module g_sci_i2c_master I2C Master (r_sci_i2c) > Interrupt Priority Level | Priority 12 | Priority 12 | Select the SCI I2C master interrupt priority level. |
| configuration.xml > g_sci_i2c_master I2C Master (r_sci_i2c) > Settings > Property > Module g_sci_i2c_master I2C Master (r_sci_i2c) > RX Interrupt Priority Level [Only used when DTC is enabled] | Disabled | Priority 12 | Select the SCI I2C master RX interrupt priority level. |

**Configuration Properties for using External IRQ**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
|-----------------------------------------|-------------------|----------------|------------|
| configuration.xml > g_external_irq External IRQ (r_icu) > Settings > Property > Module g_external_irq External IRQ (r_icu) > Channel | 0 | 4 | Use External IRQ channel 4 to detect sensor data is ready. For FPB-RA8E1, use channel 9. |
| configuration.xml > g_external_irq External IRQ (r_icu) > Settings > Property > Module g_external_irq External IRQ (r_icu) > Trigger | Rising | Rising | Detect data ready by rise edge. |
| configuration.xml > g_external_irq External IRQ (r_icu) > Settings > Property > Module g_external_irq External IRQ (r_icu) > Digital Filtering | Disabled | Enabled | Noise filter. |
| configuration.xml > g_external_irq External IRQ (r_icu) > Settings > Property > Module g_external_irq External IRQ (r_icu) > Callback | NULL | external_irq_callback | It is called from the interrupt service routine (ISR) upon a rising edge is detected on the IRQ pin. |
| configuration.xml > g_external_irq External IRQ (r_icu) > Settings > Property > Module g_external_irq External IRQ (r_icu) > Pin Interrupt Priority | Priority 12 | Priority 12 | Select the External IRQ interrupt priority. |

## API Usage ##
The table below lists the FSP provided API used at the application layer by this example project.
| API Name    | Usage                                                                          |
|-------------|--------------------------------------------------------------------------------|
| R_ICU_ExternalIrqOpen | This API is used to initialize an IRQ input pin for use with the external interrupt interface. |
| R_ICU_ExternalIrqEnable | This API is used to enable external interrupt for specified channel. |
| R_ICU_ExternalIrqClose | This API is used to de-initialize the external interrupt channel. |
| R_SCI_I2C_Open | This API is used to initialize the SCI I2C Master module. |
| R_SCI_I2C_Write | This API is used to perform a write operation to the sensor register. |
| R_SCI_I2C_Read | This API is used to perform a read operation from the sensor register. |
| R_SCI_I2C_Close | This API is used to de-initialize the SCI I2C Master module. |
| R_BSP_SoftwareDelay | This API is used to delay a specified period of time. |

## Verifying Operation ##
1. Import, generate and build the example project.
2. Set up the hardware connection properly metioned in [Hardware Connections](#hardware-connections).
3. Flash or debug the EP.
4. Open a serial terminal application (e.g., Tera Term) to view output, configure the settings as follows: 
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
 
  ![serial_log](images/sci_i2c_serial_log.png "Serial Log")

## Special Topics ##
* The files sci_i2c_ep.c and sci_i2c_ep.h contain the API for initialization, configuration and communication of the Pmod ACL module.
* Some MCUs do not support r_sci_i2c module but can use r_sci_b_i2c module instead.
* For the functioning of the SCI I2C Master:
	* SDA pin and SCL pin must configure output type as n-ch open drain.
	* SDA pin and SCL pin must be connected to external pull-up resistors.
	* The value of the external pull-up resistor depends on the I2C bus speed. In this EP, the I2C bus is configured at standard speed, so the recommended external pull-up resistor value is from 1k to 4.7k ohms.
