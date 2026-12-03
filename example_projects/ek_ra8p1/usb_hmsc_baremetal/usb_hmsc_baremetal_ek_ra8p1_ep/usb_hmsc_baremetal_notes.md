# Introduction #
The example project demonstrates basic functionalities of USB Host Mass Storage Class (HMSC) driver with FreeRTOS+FAT file system using baremetal on Renesas RA MCUs based on Renesas FSP. It uses the underlying block media driver which utilizes USB HMSC driver to perform file operations on the USB storage devices. Information and error messages will be printed on the terminal.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects.

## Required Resources ##
To build and run the example project, the following resources are needed.

### Software ###
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e2 studio: Version 2026-10.1
* LLVM Embedded Toolchain for ARM: Version 22.1.0
* Terminal Console Application: Tera Term or a similar application

Refer to software requirements mentioned in [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf).

### Hardware ###
* Supported RA boards: EK-RA4M2, EK-RA4M3, EK-RA6M3, EK-RA6M3G, EK-RA6M4, EK-RA6M5, EK-RA8D1, EK-RA8M1, MCK-RA8T1, EK-RA4L1, EK-RA8E2, EK-RA8P1, MCK-RA8T2, EK-RA8D2, EK-RA8M2.
  * 1 x Renesas RA board.
  * 1 x USB cable for programming and debugging (USB cable type varies by board model).
  * 1 x OTG cable for connection between the RA board and the USB flash drive (OTG cable type varies by board model).
  * 1 x USB flash drive.

### Hardware Connections ###
* For EK-RA6M3, EK-RA6M3G (High-Speed):
  * Jumper J7: Connect pins 1-2.
  * Remove jumper J17 pins.
  * Connect the USB flash drive to the J6 connector using the appropriate OTG cable.

* For EK-RA8M1, EK-RA6M5, EK-RA8D1 (High-Speed):
  * Jumper J7: Connect pins 1-2.
  * Remove jumper J17 pins.
  * Connect the USB flash drive to the J31 connector using the appropriate OTG cable.

* For EK-RA8P1, EK-RA8D2, EK-RA8M2 (High-Speed):
  * For EK-RA8M2: The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
  * Connect the USB flash drive to the J7 connector using the appropriate OTG cable.
 
* For EK-RA4M2, EK-RA4M3, EK-RA6M3, EK-RA6M3G, EK-RA6M4, EK-RA6M5, EK-RA8D1, EK-RA8M1 (Full-Speed):
  * Jumper J12: Connect pins 1-2.
  * Remove jumper J15 pins.
  * Connect the USB flash drive to the J11 connector using the appropriate OTG cable.

* For MCK-RA8T1 (Full-Speed):
  * Jumper JP9: Connect pins 1-2.
  * Remove jumper JP10 pins.
  * Connect the USB flash drive to the CN14 connector using the appropriate OTG cable.

* For EK-RA4L1 (Full-Speed):
  * Set J17 jumper to pins 2-3, set J7 jumper to use P407 for USBFS VBUS.
  * The user must turn OFF S4-4 to select USB Host Controller mode.
  * Connect the USB flash drive to the J11 connector using the appropriate OTG cable.

* For EK-RA8E2, EK-RA8P1, EK-RA8D2, EK-RA8M2 (Full-Speed):
  * For EK-RA8M2: The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
  * Connect the USB flash drive to the J11 connector using the appropriate OTG cable.

* For MCK-RA8T2 (Full-Speed):
  * Jumper JP6: Connect pins 1-2.
  * Remove jumper JP7 pins.
  * Connect the USB flash drive to the CN18 connector using the appropriate OTG cable.

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
* [FSP Known Issues](https://github.com/renesas/fsp/issues)

# Project Notes #

## System Level Block Diagram ##
![usb_hmsc_baremetal_hld](images/usb_hmsc_baremetal_hld.jpg "High Level Block Diagram")

Note: Menu option 5 is valid only after menu option 4 is executed.

## FSP Modules Used ##
List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage  | Searchable Keyword (using New Stack > Search) |
|-------------|--------|-----------------------------------------------|
| FreeRTOS+FAT | This module provides the hardware port layer for FreeRTOS+FAT file system and the file system can be used using APIs. FreeRTOS+FAT stack is used to enable media driver to perform I/O operations on media connected by user through a Baremetal Application. | freertos |

## Module Configuration Notes ##
This section describes FSP Configurator properties that are important or different from those selected by default.

**Note: The configuration shown in this document is based on the original target board (e.g., EK-RA8P1). Some settings may differ on other supported boards due to hardware differences.**

**Common Configuration Properties**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > BSP > Properties > Settings > Property > RA Common > Main stack size (bytes) | 0 | 0x800 | Modified main stack size to accommodate function call operations according to FSP User Manual. |
| configuration.xml > BSP > Properties > Settings > Property > RA Common > Heap size (bytes) | 0 | 0x1000 | Change heap size to accommodate file operations in the EP and avoid any runtime errors according to FSP User Manual. |
| configuration.xml > Stacks > FreeRTOS+FAT > Properties > Settings > Property > Common > Long Function Names > LFN Support | Disabled | Enabled | This support is enabled to use wide range of file names. |
| configuration.xml > Stacks > FreeRTOS+FAT > Properties > Settings > Property > Common > Long Function Names > Shortname Case | Disabled | Enabled | This support is enabled to recognize case bits while using short names. |
| configuration.xml > Stacks > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > Properties > Settings > Property > Module FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > Total number of sectors | 31293440 | 31293440 | Total number of sectors modified based on the connected device. |
| configuration.xml > Stacks > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Common > DMA/DTC Support | DMA Disabled | DMA Enabled | Enable or disable DMA/DTC support for the USB module. |

**Configuration Properties if USB Speed as High-Speed**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Speed | Full Speed | Hi Speed | USB Speed is configured as **Hi Speed**. |
| configuration.xml > Stacks > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Module Number | USB_IP0 Port | USB_IP1 Port | This property is used to specify USB module number to be used as per configured USB speed. |
| configuration.xml > Stacks > g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Transfer Size | 2 Bytes | 4 Bytes | The transfer size of DMA for **High Speed** requires **4 Bytes**. |
| configuration.xml > Stacks > g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Activation Source | No ELC Trigger | USBHS FIFO 1 (DMA transfer request 1) |This is an event trigger for DMA transfer 0 instance for destination pointer address. |
| configuration.xml > Stacks > g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Transfer Size | 2 Bytes | 4 Bytes | The transfer size of DMA for **High Speed** requires **4 Bytes**. |
| configuration.xml > Stacks > g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Activation Source | No ELC Trigger | USBHS FIFO 0 (DMA transfer request 0) |This is an event trigger for DMA transfer 1 instance for source pointer address. |

**Configuration Properties if USB Speed as Full-Speed**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Speed | Full Speed | Full Speed | USB Speed is configured as **Full Speed**. |
| configuration.xml > Stacks > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Module Number | USB_IP0 Port | USB_IP0 Port | This property is used to specify USB module number to be used as per configured USB speed. |
| configuration.xml > Stacks > g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Transfer Size | 2 Bytes | 2 Bytes | The transfer size of DMA for **Full Speed** requires **2 Bytes**. |
| configuration.xml > Stacks > g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Activation Source | No ELC Trigger | USBFS FIFO 1 (DMA/DTC transfer request 1) | This is an event trigger for DMA transfer 0 instance for destination pointer address. |
| configuration.xml > Stacks > g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Transfer Size | 2 Bytes | 2 Bytes | The transfer size of DMA for **Full Speed** requires **2 Bytes**. |
| configuration.xml > Stacks > g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Activation Source | No ELC Trigger | USBFS FIFO 0 (DMA/DTC transfer request 0) | This is an event trigger for DMA transfer 1 instance for source pointer address. |

## API Usage ##
The table below lists the USB basic APIs used at the application layer by this example project.

| API Name    | Usage                                                                          |
|-------------|--------------------------------------------------------------------------------|
| RM_FREERTOS_PLUS_FAT_Open | This function is used to initialize the lower-layer media device. |
| RM_FREERTOS_PLUS_FAT_Close | This function is used to close the media device. |
| RM_FREERTOS_PLUS_FAT_MediaInit | This function is used to initialize the media device. |
| RM_FREERTOS_PLUS_FAT_DiskInit | This function is used to initialize a FreeRTOS+FAT disk structure. |
| RM_FREERTOS_PLUS_FAT_DiskDeinit | This function is used to deinitialize a FreeRTOS+FAT disk structure. |
| R_USB_EventGet | This function is used to obtain completed USB related events. |
| FF_Mount | This function is used to mount the disk. |
| FF_FS_Add | This function is used to add the disk to the file system. |
| FF_Format | This function is used to format the disk. |
| ff_fopen | This function is used to open a file in the FAT file system. |
| ff_fread | This function is used to read data from the current read/write position within an open file. |
| ff_fwrite | This function is used to write data to the current read/write position within an open file. |
| ff_fclose | This function is used flush then closes a file. |
| ff_findfirst | This function is used to find the first file. |
| ff_findnext | This function is used to find the next file. |

## Verifying Operation ##
1. Import, build, and debug the example project (EP). Refer to the section Starting Development of **FSP User Manual**.
2. Connect hardware properly as mentioned in the [Hardware Connections](#hardware-connections) section above.
3. To view the output logs on a serial terminal application (e.g., Tera Term), configure the settings as shown below:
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
4. Download the EP to the RA board.

**The images below showcase the output**

**Note: Execution results may vary depending on the supported features and hardware capabilities of each board. The following example shows the execution output on the EK-RA8P1 board:**

![ep_info](images/ep_info.jpg "EP Information")

![write_operation](images/write_operation.jpg "Write Operation")

![read_operation](images/read_operation.jpg "Read Operation")

![format_operation](images/format_operation.jpg "Format Operation")

![safely_eject_operation](images/safely_eject_operation.jpg "Safely Eject Operation")

![fat_init_operation](images/fat_init_operation.jpg "FAT Init Operation")

**Note:**
* **test_file.txt** is created when the file is opened before performing a write operation.
* By default, the USB HMSC Baremetal example project runs in High-Speed mode on boards that support High-Speed, and in Full-Speed mode on other boards.
* Format the USB flash drive (with FAT32 file system) before performing any operations.
