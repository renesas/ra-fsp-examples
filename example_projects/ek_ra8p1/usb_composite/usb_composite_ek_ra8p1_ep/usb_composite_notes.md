# Introduction #
The example project demonstrates the basic functionality of USB Composite on Renesas RA MCUs based on Renesas FSP using FreeRTOS. The MCU is configured as a CDC device as well as a Mass Storage device. Tera Term is used to communicate with the CDC interface of the MCU, and the data written in Tera Term is echoed back by the RA board. At the same time, the user can read/write data from/to the Mass Storage device using the host machine. When the host sets or changes the control line state, the on-board LED will be toggled. Information and error messages will be printed on the terminal.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects.

## Required Resources ##
To build and run the USB Composite example project, the following resources are needed.

### Software ###
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e2 studio: Version 2026-10.1
* Terminal Console Application: Tera Term or a similar application
* LLVM Embedded Toolchain for ARM: Version 22.1.0

Refer to the software required section in [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for more information.

### Hardware ###
* Supported RA boards: EK-RA4L1, EK-RA4M2, EK-RA4M3, EK-RA6M1, EK-RA6M2, EK-RA6M3, EK-RA6M3G, EK-RA6M4, EK-RA6M5, EK-RA8D1, EK-RA8D2, EK-RA8E2, EK-RA8M1, EK-RA8M2, EK-RA8P1, EK-RA8T2, MCK-RA8T1, MCK-RA8T2.
    * 1 x Renesas RA board.
    * 1 x USB cable for programming and debugging (USB cable type varies by board model).
    * 1 x USB cable for USB communication between the RA board and the host PC (USB cable type varies by board model).
    * 1 x Host PC with at least 2 available USB ports (1 for debugging and 1 for the COM port).

### Hardware Connections ###
* Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and debugging.

* For EK-RA6M1, EK-RA6M2 (Full-Speed):
    * Connect the USB Full-Speed port (J9) of the RA board to the host PC using the appropriate USB cable.

* For EK-RA4M2, EK-RA4M3, EK-RA6M4, EK-RA6M3, EK-RA6M3G, EK-RA6M5, EK-RA8M1, EK-RA8D1 (Full-Speed):
    * Jumper J12: Connect pins 2-3.
    * Connect jumper J15 pins.
    * Connect the USB Full-Speed port (J11) of the RA board to the host PC using the appropriate USB cable.

* For MCK-RA8T1 (Full-Speed):
    * Jumper JP9: Connect pins 2-3.
    * Connect jumper JP10 pins.
    * Connect the USB Full-Speed port (CN14) of the RA board to the host PC using the appropriate USB cable.

* For EK-RA4L1 (Full-Speed):
    * Turn ON S4-4 to select USB device mode.
    * Set J17 jumper to pins 2-3 and set J7 jumper to use P407 for USBFS VBUS.
    * Connect the USB Full-Speed port (J11) of the RA board to the host PC using the appropriate USB cable.

* For EK-RA8E2, EK-RA8P1, EK-RA8D2, EK-RA8M2, EK-RA8T2 (Full-Speed):
    * Note: For EK-RA8M2, the user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
    * Note: For EK-RA8T2, the user must set the configuration switches (SW6 and SW4) as below to use the on-board debug functionality.

        | SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |
        |-------|-------|-------|-------|-------|-------|-------|-------|-------|--------|
        |  OFF  |  OFF  |  OFF  |  OFF  |  ON   |  OFF  |  ON   |  ON   |  ON   |   ON   |

        | SW4-1 | SW4-2 | SW4-3 | SW4-4 | SW4-5 | SW4-6 | SW4-7 | SW4-8 |
        |-------|-------|-------|-------|-------|-------|-------|-------|
        |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |

    * Connect the USB Full-Speed port (J11) of the RA board to the host PC using the appropriate USB cable.

* For MCK-RA8T2 (Full-Speed):
    * Jumper JP6: Connect pins 2-3.
    * Connect jumper JP7 pins.
    * Connect the USB Full-Speed port (CN18) of the RA board to the host PC using the appropriate USB cable.

* For EK-RA6M3, EK-RA6M3G (High-Speed):
    * Jumper J7: Connect pins 2-3.
    * Connect jumper J17 pins.
    * Connect the USB High-Speed port (J6) of the RA board to the host PC using the appropriate USB cable.

* For EK-RA6M5, EK-RA8M1, EK-RA8D1 (High-Speed):
    * For EK-RA8D1, the user needs to turn OFF SW1-6 to use USB HS.
    * Jumper J7: Connect pins 2-3.
    * Connect jumper J17 pins.
    * Connect the USB High-Speed port (J31) of the RA board to the host PC using the appropriate USB cable.

* For EK-RA8P1, EK-RA8D2, EK-RA8M2 (High-Speed):
    * Note: For EK-RA8M2, the user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
    * Connect the USB High-Speed port (J7) of the RA board to the host PC using the appropriate USB cable.

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/).
* [FSP Known Issues](https://github.com/renesas/fsp/issues).

# Project Notes #
## System Level Block Diagram ##
![usb_composite_hld](images/usb_composite_hld.jpg "USB Composite Block Diagram")

## FSP Modules Used ##
List of all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage  | Searchable Keyword (using New Stack > Search) |
|-------------|-----------------------------------------------|-----------------------------------------------|
| USB composite | USB composite device works as a USB Peripheral by combining two peripheral device classes and r_usb_basic module. | r_usb_composite |

## Module Configuration Notes ##
This section describes FSP Configurator properties which are important or different from those selected by default.

**Note: The configuration shown in this document is based on the original target board (e.g., EK-RA8P1). Some settings may differ on other supported boards due to hardware differences.**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > Composite Thread > Properties > Settings > Property > Thread > Stack size (bytes) | 1024 | 2048 | This is changed to handle its worst-case function call nesting and local variable usage. |
| configuration.xml > Stacks > Threads > Composite Thread > Properties > Settings > Property > Common > Memory Allocation > Support Dynamic Allocation | Disabled | Enabled | RTOS objects can be created using RAM that is automatically allocated from the FreeRTOS heap. |
| configuration.xml > Stacks > Threads > Composite Thread > Properties > Settings > Property > Common > Memory Allocation > Total Heap Size | 1024 | 10000 | This is changed because Dynamic Allocation support is enabled, so the application makes use of the amount of RAM available in the FreeRTOS heap. |
| configuration.xml > Stacks > Threads > Composite Thread > g_basic USB (r_usb_basic) > Properties > Settings > Property > Common > DMA/DTC Support | DMA Disabled | DMA Enabled | DMAC is used to handle the USB data transfer to offload MCU usage. |
| configuration.xml > Stacks > Threads > Composite Thread > g_basic USB (r_usb_basic) > Properties > Settings > Property > Module g_basic USB (r_usb_basic) > USB Callback | NULL | usb_composite_callback | As an RTOS is used, the callback function is set to notify the user about the occurrence of USB events. |

### Configuration Properties for using USB Full-Speed ###
By default, the EP runs in Full-Speed mode, except for EK-RA6M3, EK-RA6M3G and EK-RA8M1 boards.

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > Composite Thread > g_basic USB (r_usb_basic) > Properties > Settings > Property > Module g_basic USB (r_usb_basic) > USB Speed | Full Speed | Full Speed | USB Speed is configured as Full Speed. |
| configuration.xml > Stacks > Threads > Composite Thread > g_basic USB (r_usb_basic) > Properties > Settings > Property > Module g_basic USB (r_usb_basic) > USB Module Number | USB_IP0 Port | USB_IP0 Port | This property is used to specify USB module number to be used as per configured USB speed. |
| configuration.xml > Stacks > Threads > Composite Thread > g_transfer0 Transfer (r_dmac) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Transfer Size | 2 Bytes | 2 Bytes | The transfer size of DMA for Full Speed requires 2 Bytes. |
| configuration.xml > Stacks > Threads > Composite Thread > g_transfer0 Transfer (r_dmac) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Activation Source | No ELC Trigger | USBFS FIFO 1 (DMA/DTC transfer request 1) | This is an event trigger for DMA transfer 0 instance for destination pointer address. |
| configuration.xml > Stacks > Threads > Composite Thread > g_transfer1 Transfer (r_dmac) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Transfer Size | 2 Bytes | 2 Bytes | The transfer size of DMA for Full Speed requires 2 Bytes. |
| configuration.xml > Stacks > Threads > Composite Thread > g_transfer1 Transfer (r_dmac) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Activation Source | No ELC Trigger | USBFS FIFO 0 (DMA/DTC transfer request 0) | This is an event trigger for DMA transfer 1 instance for source pointer address. |

### Configuration Properties for using USB High-Speed ###
|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > Composite Thread > g_basic USB (r_usb_basic) > Properties > Settings > Property > Module g_basic USB (r_usb_basic) > USB Speed | Full Speed | Hi Speed | USB Speed is configured as High Speed. |
| configuration.xml > Stacks > Threads > Composite Thread > g_basic USB (r_usb_basic) > Properties > Settings > Property > Module g_basic USB (r_usb_basic) > USB Module Number | USB_IP0 Port | USB_IP1 Port | This property is used to specify USB module number to be used as per configured USB speed. |
| configuration.xml > Stacks > Threads > Composite Thread > g_transfer0 Transfer (r_dmac) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Transfer Size | 2 Bytes | 4 Bytes | The transfer size of DMA for High Speed requires 4 Bytes. |
| configuration.xml > Stacks > Threads > Composite Thread > g_transfer0 Transfer (r_dmac) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Activation Source | No ELC Trigger | USBHS FIFO 1 (DMA transfer request 1) | This is an event trigger for DMA transfer 0 instance for destination pointer address. |
| configuration.xml > Stacks > Threads > Composite Thread > g_transfer1 Transfer (r_dmac) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Transfer Size | 2 Bytes | 4 Bytes | The transfer size of DMA for High Speed requires 4 Bytes. |
| configuration.xml > Stacks > Threads > Composite Thread > g_transfer1 Transfer (r_dmac) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Activation Source | No ELC Trigger | USBHS FIFO 0 (DMA transfer request 0) | This is an event trigger for DMA transfer 1 instance for source pointer address. |

## API Usage ##
The table below lists the FSP provided API used at the application layer by this example project.

| API Name    | Usage                                                                          |
|-------------|--------------------------------------------------------------------------------|
| R_USB_Open | This API is used to open the USB module. |
| R_USB_Read | This API is used to read data from Tera Term when the USB write complete event occurs. |
| R_USB_Write | This API is used to write back the data read from the MCU to Tera Term when the USB read complete event occurs. |
| R_USB_PeriControlDataGet | This API is used to get the class request, when the USB class request type is USB_PCDC_SET_LINE_CODING. |
| R_USB_PeriControlDataSet | This API is used to set the class request, when the USB class request type is USB_PCDC_GET_LINE_CODING. |
| R_USB_PeriControlStatusSet | This API is used to set the USB status as ACK response, when the USB class request type is USB_PCDC_SET_CONTROL_LINE_STATE. |
| R_USB_Close | This API is used to close the opened USB instance when any failure occurs. |
| R_IOPORT_PinRead | This API is used to read the LED pin state, when the USB class request type is USB_PCDC_SET_CONTROL_LINE_STATE. |
| R_IOPORT_PinWrite | This API is used to toggle the LED pin state, when the USB class request type is USB_PCDC_SET_CONTROL_LINE_STATE. |

## Verifying Operation ##
1. Import, generate, and build the example project.
2. Before running the example project, set up hardware connection properly as mentioned in [Hardware Connections](#hardware-connections) section.
3. Open a serial terminal application (e.g., Tera Term) to view output logs and configure the settings as shown below:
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
5. Check the device enumeration in **Device Manager**.
6. Open another Tera Term for the USB CDC interface:
    * Select the COM port of the USB CDC device.
    * To echo back characters typed in Tera Term, the user needs to enable it through:
        * [Setup] -> [Terminal...] -> Check [Local echo].
    * Set parameters of the serial port: Speed, Data, Parity, Stop bits through [Setup] -> [Serial port...].
    * Type input to execute write and read operations.

**Note:**
* On some PCs, the USB Mass Storage Device may not be recognized due to restricted access permissions for external devices.
* The usb_composite example project does not function correctly on PCs with CrowdStrike security software installed.

The images below show the EP operation:

* The output on the serial terminal:

![usb_composite_ep_info](images/usb_composite_ep_info.jpg "EP Information")

![usb_composite_ep_operation](images/usb_composite_ep_operation.jpg "EP Operation")

* The device enumeration:

**Note:** Ensure that the USB Mass Storage Device appears as a recognized disk (e.g., SAMPLE (E:)) on the host PC before checking its device enumeration. If the user runs the EP on a PC with full permissions, they will be able to perform any file operations.

![usb_mass_storage_disk](images/usb_mass_storage_disk.jpg "USB Mass Storage disk")

![usb_mass_storage](images/PID_VID_Composite_PMSC.jpg "Mass Storage device")

![usb_composite_image](images/PID_VID_Composite_PCDC.jpg "CDC device")

* The output on Tera Term of the USB CDC interface:

![usb_composite_serial_output](images/usb_composite_serial_log.jpg "USB Composite serial log")

* Write and read operations:

![usb_composite_write_and_read_operations](images/usb_composite_write_and_read_operations.jpg "Write and read operations log")

* USB disconnect and reconnect behaviour:

![usb_disconnect_and_reconnect_behaviour](images/usb_disconnect_and_reconnect_behaviour.jpg "USB disconnect and reconnect behaviour")

* Note: If the user runs the example project on a PC with full permissions, they need to close Tera Term and eject the USB disk before removing the peripheral USB cable.

## Special Topics ##
### Developing Descriptor ###
Refer to the **Descriptor** section of [usb_composite_descriptor](https://renesas.github.io/fsp/group___u_s_b___c_o_m_p_o_s_i_t_e.html) for developing a descriptor. The user can take the template file of the required USB combination from the path mentioned in the above link and use it in the source folder by removing the .template file extension.

### Pipe Selection ###
* For Bulk In/Out transfers, USB Pipe 1 to USB Pipe 5 can be used for both usb_pcdc and usb_pmsc operations. The ability of a Pipe to support a USB transfer can be found in the MCU Group User's Manual: Hardware.  
    **Note:** The XML configurator will throw an error when the same pipes are selected for usb_pcdc and usb_pmsc. Hence, it is recommended to select different pipes for usb_pcdc and usb_pmsc.
* For Interrupt, USB Pipe 6 to USB Pipe 9 can be used for usb_pcdc operation.
