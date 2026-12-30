# Introduction #
The example project demonstrates the basic functionality of USBX Host Mass Storage Class (HMSC) driver with Azure RTOS and the FileX file system on Renesas RA MCUs based on Renesas FSP. The FileX interface in USBX uses the underlying USBX HMSC driver to perform various file operations on USB storage devices based on user input from the menu. The application status is displayed on the terminal.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects.

## Required Resources ## 
To build and run the USBX HMSC example project, the following resources are needed.

### Software ###
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e2 studio: Version 2026-10.1
* LLVM Embedded Toolchain for ARM: Version 22.1.0
* Terminal Console Application: Tera Term or a similar application

Refer to the software required section in [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf)

### Hardware ###
* Supported RA boards: EK-RA6M4, EK-RA4M2, EK-RA4M3, EK-RA6M3, EK-RA6M5, EK-RA8M1, EK-RA8D1, MCK-RA8T1, EK-RA4L1, EK-RA8E2, EK-RA8P1, EK-RA8D2, EK-RA8M2, EK-RA8T2, MCK-RA8T2.
	* 1 x Renesas RA board.
	* 1 x USB cable for programming and debugging (USB cable type varies by board model).
	* 1 x OTG cable for connection between the RA board and the USB flash drive (OTG cable type varies by board model).
	* 1 x USB flash drive.

### Hardware Connections ###
* Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and debugging.
* For EK-RA4M2, EK-RA4M3, EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA8M1, EK-RA8D1 (Full-Speed):
	* Set jumper J12 to pins 1-2.
	* Remove the jumper from J15.
	* Connect the USB flash drive to the J11 connector using the appropriate OTG cable.

* For MCK-RA8T1 (Full-Speed):
	* Set jumper JP9 to pins 1-2.
	* Remove the jumper from JP10.
	* Connect the USB flash drive to the CN14 connector using the appropriate OTG cable.

* For EK-RA4L1 (Full-Speed):
	* Turn OFF S4-4 to select USB host mode.
	* Set J17 jumper to pins 2-3, set J7 jumper to use P407 for USBFS VBUS.
	* Connect the USB flash drive to the J11 connector using the appropriate OTG cable.

* For EK-RA8E2, EK-RA8P1, EK-RA8D2, EK-RA8M2 (Full-Speed):
	* For EK-RA8M2: The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
	* Connect the USB flash drive to the J11 connector using the appropriate OTG cable.

* For MCK-RA8T2 (Full-Speed):
	* Set jumper JP6 to pins 1-2.
	* Remove the jumper from JP7.
	* Connect the USB flash drive to the CN18 connector using the appropriate OTG cable.

* EK-RA8T2 (Full-Speed):
	* The user must set the configuration switches (SW6 and SW4) as below to use the on-board debug functionality.

	    | SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |
	    |:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:------:|
	    |  OFF  |  OFF  |  OFF  |  OFF  |  ON   |  OFF  |  ON   |  ON   |  ON   |  ON    |

	    | SW4-1 | SW4-2 | SW4-3 | SW4-4 | SW4-5 | SW4-6 | SW4-7 | SW4-8 |
	    |:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|:-----:|
	    |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |  OFF  |

	* Connect the USB flash drive to the J11 connector using the appropriate OTG cable.

* For EK-RA6M3 (High-Speed):
	* Set jumper J7 to pins 1-2.
	* Remove the jumper from J17.
	* Connect the USB flash drive to the J6 connector using the appropriate OTG cable.

* For EK-RA6M5, EK-RA8M1, EK-RA8D1 (High-Speed):
	* For EK-RA8D1, the user needs to turn OFF SW1-6 to use USBHS.
	* Set jumper J7 to pins 1-2.
	* Remove the jumper from J17.
	* Connect the USB flash drive to the J31 connector using the appropriate OTG cable.

* For EK-RA8P1, EK-RA8D2, EK-RA8M2 (High-Speed):
	* For EK-RA8M2: The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
	* Connect the USB flash drive to the J7 connector using the appropriate OTG cable.

**Note:** By default, the USBX HMSC example project runs in High-Speed mode (If the RA board supports High-Speed mode).

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
* [Microsoft Azure USBX Host Class API ](https://docs.microsoft.com/en-us/azure/rtos/usbx/usbx-host-stack-5)
* [FSP Known Issues](https://github.com/renesas/fsp/issues)

# Project Notes #
## System Level Block Diagram ##
High level block diagram of the system is shown below:
 
![usbx_hmsc_hld](images/usbx_hmsc_hld.jpg "High Level Block Diagram")

## FSP Modules Used ##
List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage | Searchable Keyword  |
|-------------|-----------------------------------------------|-----------------------------------------------|
| FileX on USBX | Using FileX with the USBX HMSC driver, the user can perform various file operations and store data on a USB flash drive. | USBX |
| USBX HMSC | This module enables USBX Host Mass Storage Class (HMSC) support on RA devices. When used with a file system, it allows communication with USB storage devices. | HMSC |
| USB Basic Driver | USB driver operates in combination with the device class drivers provided by Renesas to form a complete USB stack. | r_usb_basic |
| DMAC Transfer | DMAC is used to transfer USB data at a faster rate without involving the CPU. | r_dmac |

## Module Configuration Notes ##
This section describes FSP Configurator properties which are important or different from those selected by default.

**Note: The configuration shown in this document is based on the original target board (e.g., EK-RA8P1). Some settings may differ on other supported boards due to hardware differences.**

**Common Configuration Properties**
|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > HMSC Thread > Properties > Settings > Property > Common > Timer > Timer Ticks Per Second | 100 | 1000 | The default UX_PERIODIC_RATE ticks should be 1000 indicating 1 tick per millisecond. |
| configuration.xml > Stacks > Threads > HMSC Thread > Properties > Settings > Property > Thread > Priority | 1 | 14 | The HMSC thread priority is lowered to allow other USB operations to run at a faster rate. |
| configuration.xml > Stacks > Threads > HMSC Thread > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Common > DMA/DTC Support | DMA Disabled | DMA Enabled | DMA is enabled to offload MCU processing and improve the efficiency of data transfers. |
| configuration.xml > Stacks > Threads > Terminal Thread > Properties > Settings > Property > Thread > Priority | 1 | 15 | The Terminal thread priority is lowered to allow USBX HMSC data to be processed at the fastest rate possible. |

**Configuration Properties for USB Speed as High-Speed - For boards that support High-Speed**
|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > HMSC Thread > HMSC Thread Stacks > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Speed | Full-Speed | Hi-Speed | This property is used to configure USB speed. |
| configuration.xml > Stacks > Threads > HMSC Thread > HMSC Thread Stacks > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Module Number | USB_IP0 Port | USB_IP1 Port | This property specifies the USB module number to be used according to the configured USB speed. |
| configuration.xml > Stacks > Threads > HMSC Thread > HMSC Thread Stacks > g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA Transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA Transfer request 1) > Transfer Size | 2 Bytes | 4 Bytes | This is used to select DMAC transfer size. |
| configuration.xml > Stacks > Threads > HMSC Thread > HMSC Thread Stacks > g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA Transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA Transfer request 1) > Activation Source | No ELC Trigger | USBHS FIFO 1 (DMA Transfer request 1) | This is an event trigger for DMA transfer 0 instance for destination pointer address. |
| configuration.xml > Stacks > Threads > HMSC Thread > HMSC Thread Stacks > g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA Transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA Transfer request 0) > Transfer Size | 2 Bytes | 4 Bytes | This is used to select DMAC transfer size. |
| configuration.xml > Stacks > Threads > HMSC Thread > HMSC Thread Stacks > g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA Transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA Transfer request 0) > Activation Source | No ELC Trigger | USBHS FIFO 0 (DMA Transfer request 0) | This is an event trigger for DMA transfer 1 instance for source pointer address. |

**Configuration Properties for USB Speed as Full-Speed - For boards that support Full-Speed**
|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > HMSC Thread > HMSC Thread Stacks > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Speed | Full-Speed | Full-Speed | This property is used to configure USB speed. |
| configuration.xml > Stacks > Threads > HMSC Thread > HMSC Thread Stacks > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Module Number | USB_IP0 Port | USB_IP0 Port | This property specifies the USB module number to be used according to the configured USB speed. |
| configuration.xml > Stacks > Threads > HMSC Thread > HMSC Thread Stacks > g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Transfer Size | 2 Bytes | 2 Bytes | This is used to select DMAC transfer size. |
| configuration.xml > Stacks > Threads > HMSC Thread > HMSC Thread Stacks > g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Activation Source | No ELC Trigger | USBFS FIFO 1 (DMA/DTC transfer request 1) | This is an event trigger for DMA transfer 0 instance for destination pointer address. |
| configuration.xml > Stacks > Threads > HMSC Thread > HMSC Thread Stacks > g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Transfer Size | 2 Bytes | 2 Bytes | This is used to select DMAC transfer size. |
| configuration.xml > Stacks > Threads > HMSC Thread > HMSC Thread Stacks > g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Activation Source | No ELC Trigger | USBFS FIFO 0 (DMA/DTC transfer request 0) | This is an event trigger for DMA transfer 1 instance for source pointer address. |

## API Usage ##
The table below lists the FSP provided APIs used at the application layer by this example project.

| API Name | Usage |
|----------|-------|
| fx_system_initialize | This API is used to initialize the FileX system. |
| fx_system_date_set | This API is used to set the system date. |
| fx_system_time_set | This API is used to set the system time. |
| ux_system_initialize | This API is used to initialize the USBX system. |
| ux_system_uninitialize | This API is used to uninitialize the USBX system. |
| ux_host_stack_initialize | This API is used to initialize the USBX host stack. |
| ux_host_stack_uninitialize | This API is used to uninitialize the USBX host stack. |
| ux_host_stack_class_get | This API is used to retrieve a registered USBX host class. |
| ux_host_stack_class_instance_get | This API is used to retrieve an instance of a USBX host class. |
| R_USB_Open | This API is used to open the USB basic driver. |
| R_USB_Close | This API is used to close the USB basic driver. |
| tx_event_flags_get | This API is used to retrieve USB connection event flags. |
| tx_event_flags_set | This API is used to set USB connection event flags. |
| fx_media_extended_space_available | This API is used to retrieve the available space on the media. |
| fx_media_volume_get | This API is used to retrieve the media volume name. |
| fx_directory_create | This API is used to create a directory on the media. |
| fx_directory_default_set | This API is used to set the default directory of the media. |
| fx_directory_first_full_entry_find | This API is used to retrieve the first directory entry with detailed information. |
| fx_directory_next_full_entry_find | This API is used to retrieve the next directory entry with detailed information. |
| fx_file_create | This API is used to create a file with the specified name. |
| fx_file_open | This API is used to open the specified file for reading or writing. |
| fx_file_close | This API is used to close the specified file. |
| fx_file_truncate | This API is used to truncate a file to the specified size. |
| fx_file_write | This API is used to write data from a buffer to a file. |
| fx_file_read | This API is used to read data from a file into the specified buffer. |
| fx_media_flush | This API is used to flush cached data to the physical media. |
| fx_media_close | This API is used to close the specified media. |

* Callback:
The apl_change_function() callback function handles USB device insertion and removal events and updates the corresponding event flags.
1. When the UX_FSP_DEVICE_INSERTION event is received, the callback verifies the USB Mass Storage Class instance, retrieves the FileX media instance, and sets the EVENT_USB_PLUG_IN flag to notify the application that the USB flash drive is ready for file operations.
2. When the UX_FSP_DEVICE_REMOVAL event is received, the callback clears the media instance and sets the EVENT_USB_PLUG_OUT flag to notify the application that the USB flash drive has been removed.

## Verifying Operation ##
1. Import, generate, and build the example project (EP).
2. Set up hardware connection properly as described in the [Hardware Connections](#hardware-connections) section.
3. Download the EP into the RA board.
4. Open a serial terminal application (e.g., Tera Term) to view output logs, configure the settings as shown below:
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
		* Flow control: none.

**The images below showcase the output**

**Note: Execution results may vary depending on the supported features and hardware capabilities of each board. The following example shows the execution output on the EK-RA8P1 board:**

![ep_info](images/ep_info.jpg "EP Information")

![create_operation](images/create_operation.jpg "Create Operation")

![write_operation](images/write_operation.jpg "Write Operation")

![read_operation](images/read_operation.jpg "Read Operation")

![display_operation](images/display_operation.jpg "Display Operation")

![eject_operation](images/eject_operation.jpg "Eject Operation")

## Special Topics ##
* The user is expected to execute the "Eject" option before removing USB, or else further file operations may fail and USB data may get corrupted.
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
