# Introduction #
The example project demonstrates the basic functionality of USBX Host CDC ACM on Renesas RA MCUs based on Renesas FSP using Azure RTOS. Board 1 acts as a USB host running the USBX HCDC ACM example project, while Board 2 acts as a USB peripheral running the USBX PCDC ACM example project. The two boards are connected using an OTG USB cable. The host sends data to the device, which echoes the data back to the host. The status of the example project is displayed on the terminal.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects.

## Required Resources ## 
To build and run the USBX HCDC ACM example project, the following resources are needed.

### Software ###
1. Refer to the software required section in [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf).

### Hardware ###
* Supported RA boards: EK-RA4M2, EK-RA4M3, EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA8M1, EK-RA8D1, MCK-RA8T1, EK-RA4L1, EK-RA8E2, EK-RA8P1, EK-RA8D2, EK-RA8M2, MCK-RA8T2.
  * 2 x Renesas RA boards.
    * 1 x RA board running the USBX HCDC ACM example project (Board 1).
    * 1 x RA board running the USBX PCDC ACM example project (Board 2).
  * 3 x USB cables (USB cable type varies by board model).
    * 2 x USB cables for programming and debugging.
    * 1 x USB cable for USB communication between Board 1 and Board 2.
  * 1 x OTG cable used with the USB communication cable between Board 1 and Board 2 (OTG cable type varies by board model).

### Hardware Connections ###
* Connect the USB debug ports of Board 1 and Board 2 to the host PC using the appropriate USB cables for EP programming and debugging.

* Connect Board 1, running the USBX HCDC ACM example project, to Board 2, running the USBX PCDC ACM example project, using the appropriate OTG cable and USB communication cable.

* For EK-RA4M2, EK-RA4M3, EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA8M1, EK-RA8D1 (Full-Speed):
  * Jumper J12 placement is pins 1-2.
  * Remove jumper J15 pins.
  * Connect the Full-Speed port (J11) of Board 1 to Board 2 using the appropriate OTG cable.

* For MCK-RA8T1 (Full-Speed):
  * Jumper JP9 placement is pins 1-2.
  * Remove jumper J10 pins.
  * Connect the Full-Speed port (CN14) of Board 1 to Board 2 using the appropriate OTG cable.

* For EK-RA4L1 (Full-Speed):
  * The user must turn OFF S4-4 to select USB Host Controller mode.
  * Set J17 jumper to pins 2-3, Set J7 jumper to use P407 for USBFS VBUS.
  * Connect the Full-Speed port (J11) of Board 1 to Board 2 using the appropriate OTG cable.

* For EK-RA8E2, EK-RA8P1, EK-RA8D2, EK-RA8M2 (Full-Speed):
  * Note: For EK-RA8M2, the user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
  * Connect the Full-Speed port (J11) of Board 1 to Board 2 using the appropriate OTG cable.

* For MCK-RA8T2 (Full-Speed):
  * Jumper JP6 placement is pins 1-2.
  * Remove jumper JP7 pins.
  * Connect the Full-Speed port (CN18) of Board 1 to Board 2 using the appropriate OTG cable.

* For EK-RA6M3 (High-Speed):
  * Jumper J7: Connect pins 1-2.
  * Remove jumper J17 pins.
  * Connect the High-Speed port (J6) of Board 1 to Board 2 using the appropriate OTG cable.

* For EK-RA8D2, EK-RA8M2 (High-Speed):
  * Note: For EK-RA8M2, the user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
  * Connect the High-Speed port (J7) of Board 1 to Board 2 using the appropriate OTG cable.

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
* [Microsoft Azure USBX Host Class API ](https://docs.microsoft.com/en-us/azure/rtos/usbx/usbx-host-stack-5)
* [FSP Known Issues](https://github.com/renesas/fsp/issues)
* [USBX HCDC Limitation](https://renesas.github.io/fsp/group___u_s_b_x.html?pos=151,4,246,4,311,7,398,4,413,4,1546,4,1665,4,5295,4)

# Project Notes #

## System Level Block Diagram ##
High level block diagram
 
![usbx_hcdc_acm_hld](images/usbx_hcdc_acm_hld.jpg "High Level Block Diagram")

Data transfer flow diagram
 
![usbx_hcdc_acm_flow_diagram](images/usbx_hcdc_acm_flow_diagram.jpg "USBX HCDC ACM Flow Diagram")

## FSP Modules Used ##
List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage | Searchable Keyword  |
|-------------|-----------------------------------------------|-----------------------------------------------|
|USBX HCDC | USBX HCDC is used for data transfer to and from a CDC peripheral device. | HCDC |
|USB Basic Driver | USB driver operates in combination with the device class drivers provided by Renesas to form a complete USB stack. | r_usb_basic |
|DMAC Transfer | DMAC is used to transfer the usb data for faster rate without using the CPU.  | r_dmac |

## Module Configuration Notes ##
This section describes FSP Configurator properties which are important or different from those selected by default.

**Note: The configuration shown in this document is based on the original target board (e.g., EK-RA8P1). Some settings may differ on other supported boards due to hardware differences.**

**Common Configuration Properties**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > Properties > Settings > Property > Common > Timer > Timer Ticks Per Second | 100 | 1000 | The default UX_PERIODIC_RATE ticks should be 1000 indicating 1 tick per millisecond. |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > Properties > Settings > Property > Thread > Priority | 1 | 14 | HCDC ACM thread priority is lowered to allow the other USB operations at faster rate. |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Common > DMA/DTC Support | DMA Disabled | DMA Enabled | DMA is enabled for faster data processing. |
| configuration.xml > Stacks > Threads > Terminal Thread > Terminal Thread Stacks > Properties > Settings > Property > Thread > Priority | 1 | 15 | Terminal thread priority is lowered to allow the USBX HCDC ACM data process at the fastest rate possible. |

**Configuration Properties for USB Speed as Full-Speed - For boards that support Full-Speed**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Speed | Full Speed | Full Speed | This property is used to configure USB speed. |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Module Number | USB_IP0_Port | USB_IP0_Port | This property is used to specify USB module number to be used as per configured USB speed. |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Transfer Size | 2 Bytes | 2 Bytes | This is used to select DMAC transfer size for Full-Speed. |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Activation Source | No ELC Trigger | USBFS FIFO 1 (DMA/DTC transfer request 1) | This is an event trigger for DMA transfer 0 instance for destination pointer address. |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Transfer Size | 2 Bytes | 2 Bytes | This is used to select DMAC transfer size for Full-Speed. |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Activation Source | No ELC Trigger | USBFS FIFO 0 (DMA/DTC transfer request 0) | This is an event trigger for DMA transfer 1 instance for source pointer address. |

**Configuration Properties for USB Speed as High-Speed - For boards that support High-Speed**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Speed | Full Speed | Hi Speed | This property is used to configure USB speed. |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Module Number | USB_IP0_Port | USB_IP1_Port | This property is used to specify USB module number to be used as per configured USB speed. |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Transfer Size | 2 Bytes | 4 Bytes | This is used to select DMAC transfer size for High-Speed. |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Activation Source | No ELC Trigger | USBHS FIFO 1 (DMA transfer request 1) | This is an event trigger for DMA transfer 0 instance for destination pointer address. |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Activation Source | No ELC Trigger | USBHS FIFO 0 (DMA transfer request 0) | This is an event trigger for DMA transfer 1 instance for source pointer address. |
| configuration.xml > Stacks > Threads > HCDC ACM Thread > HCDC ACM Thread Stacks > g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Transfer Size | 2 Bytes | 4 Bytes | This is used to select DMAC transfer size for High-Speed. |

## API Usage ##
The table below lists the FSP provided APIs used at the application layer by this example project.

| API Name | Usage |
|----------|-------|
| ux_system_initialize | This API is used to initialize the USBX system. |
| ux_system_uninitialize | This API is used to uninitialize the USBX system. |
| ux_host_stack_initialize | This API is used to initialize the USBX host stack. |
| ux_host_stack_uninitialize | This API is used to uninitialize the USBX host stack. |
| ux_host_class_cdc_acm_write | This API is used to write data to a CDC ACM device. |
| ux_host_class_cdc_acm_read | This API is used to read data from a CDC ACM device. |
| R_USB_Open | This API is used to open the USB basic driver. |
| R_USB_Close | This API is used to close the USB basic driver. |

**Callback:**  
The ux_host_usr_event_notification callback function is called to identify the USB events and perform operation as per the received events. Also, there are only two events available in the EP, they are used to signal the HCDC that USB communication can be started.
1. When the event UX_FSP_DEVICE_INSERTION is received the USBX_HCDC checks for the CDC class interface and sets the event flag to perform USBX_HCDC operations (e.g., write/read).
2. When the event UX_FSP_DEVICE_REMOVAL is received the USBX_HCDC will clear the event flag and wait for USB_INSERTION event.

## Verifying Operation ## 
1. Import, generate, and build the USBX HCDC ACM and USBX PCDC ACM EPs.
2. Set up the hardware connections as described in the [Hardware Connections](#hardware-connections) section.
3. Flash the USBX HCDC ACM EP onto Board 1 and the USBX PCDC ACM EP onto Board 2.
4. Open a serial terminal application (e.g., Tera Term) and connect to Board 1 to view the output log, configure the settings as shown below:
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

**Note:** Both USBX HCDC ACM and USBX PCDC ACM EPs must operate at either High-Speed or Full-Speed to function correctly.

**The images below showcase the output**

**Note: Execution results may vary depending on the supported features and hardware capabilities of each board. The following example shows the execution output on the EK-RA8P1 board:**

![usbx_hcdc_acm_operation](images/usbx_hcdc_acm_operation.jpg "USBX HCDC ACM Operation")

## Special Topics ##
* How to switch between USB FS and HS on MCUs supporting both USB speeds:
  * Select the **USB Speed** and **USB Module Number** based on the desired USB speed.
  * When using DMAC, select the **Transfer Size** and **Activation Source** based on the desired USB speed.

For Full-Speed:

![usbfs_g_basic0](images/usbfs_g_basic0.jpg "USBFS g_basic0")

![usbfs_g_transfer0](images/usbfs_g_transfer0.jpg "USBFS g_transfer0")

![usbfs_g_transfer1](images/usbfs_g_transfer1.jpg "USBFS g_transfer1")

For High-Speed:

![usbhs_g_basic0](images/usbhs_g_basic0.jpg "USBHS g_basic0")

![usbhs_g_transfer0](images/usbhs_g_transfer0.jpg "USBHS g_transfer0")

![usbhs_g_transfer1](images/usbhs_g_transfer1.jpg "USBHS g_transfer1")
