# Introduction #
The project demonstrates the basic functionalities of USB Host Composite (CDC and MSC) on Renesas RA MCUs based on Renesas FSP. This example project configures the RA MCU as a Host Communications Device Class (HCDC) and a Host Mass Storage Class (HMSC). The EP presents menus that allow the user to communicate with both PMSC and PCDC devices. The usb_composite EP can be used to demonstrate both device classes in this USB Multi Host EP. For HCDC operation, the host prompts the user to input text for transfer to the PCDC device and retrieves echoed data from the PCDC device. For HMSC operation, the EP performs file operations such as creating, writing, reading, and deleting a file, and USB-specific operations such as formatting, ejecting, and reinitializing a USB drive.

If only the CDC device is connected or only the MSC device is connected, the EP provides the corresponding operation: HCDC operation or HMSC operation.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects.

## Required Resources ##
To build and run the USB Multi Host example project, the following resources are needed.

### Software Requirements ###
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e2 studio: Version 2026-10.1
* LLVM Embedded Toolchain for ARM: Version 22.1.0
* Serial Terminal Console Application: Tera Term or a similar application

### Hardware ###
* Supported RA boards: EK-RA4M2, EK-RA4M3, EK-RA6M3, EK-RA6M3G, EK-RA6M4, EK-RA6M5, EK-RA8D1, EK-RA8M1, MCK-RA8T1, EK-RA8D2, EK-RA8P1, MCK-RA8T2.
  * 2 x Renesas RA boards:
    * 1 x RA board running the usb_multi_host EP.
    * 1 x RA board running the usb_composite EP or usb_pcdc EP (Optional).
  * 3 x USB cables.
    * 2 x USB cables for programming and debugging (USB cable type varies by board model).
    * 1 x USB cable for connection between RA board 1 and RA board 2.
  * 1 x OTG cable for connection between RA board 1 and RA board 2 or a USB flash drive (OTG cable type varies by board model).
  * 1 x USB flash drive (Optional).

### Hardware Connections ###
* Connect the USB debug ports of the two RA boards to the host PC using the appropriate USB cables for EP programming and debugging.
* Connect the RA board running the usb_multi_host EP to one of the following USB devices using the appropriate USB and OTG cables:
  * An RA board running the usb_composite EP.
  * An RA board running the usb_pcdc EP (Optional).
  * A USB flash drive (Optional).

* For EK-RA4M2, EK-RA4M3, EK-RA6M4:
  * Full-Speed:
    * Set jumper J12 to pins 1-2.
    * Remove the jumper from J15.
    * Connect the USB device to the J11 connector.

* For EK-RA6M3, EK-RA6M3G:
  * High-Speed (Default):
    * Set jumper J7 to pins 1-2.
    * Remove the jumper from J17.
    * Connect the USB device to the J6 connector.

  * Full-Speed:
   * Set jumper J12 to pins 1-2.
	  * Remove the jumper from J15.
	  * Connect the USB device to the J11 connector.

* For EK-RA6M5, EK-RA8M1, EK-RA8D1:
  * High-Speed (Default for EK-RA8D1):
    * For EK-RA8D1, the user needs to turn off SW1-6 to use USBHS.
    * Set jumper J7 to pins 1-2.
    * Remove the jumper from J17.
    * Connect the USB device to the J31 connector.

  * Full-Speed (Default for EK-RA6M5, EK-RA8M1):
    * Set jumper J12 to pins 1-2.
    * Remove the jumper from J15.
    * Connect the USB device to the J11 connector.

* For MCK-RA8T1:
  * Full-Speed:
    * Set jumper JP9 to pins 1-2.
    * Remove the jumper from JP10.
    * Connect the USB device to the CN14 connector.

* For EK-RA8D2, EK-RA8P1:
  * High-Speed (Default):
    * Connect the USB device to the J7 connector.

  * Full-Speed:
    * Connect the USB device to the J11 connector.

* For MCK-RA8T2:
  * Full-Speed
    * Set jumper JP6 to pins 1-2.
    * Remove jumper JP7 pins.
    * Connect the USB device to the CN13 connector.

Note: To change USB speed mode, please refer to the [Special Topic](#special-topic) section.

Snapshots of hardware connections: (e.g., EK-RA8D2)

![hardware_connection](images/hardware_connection.png "Hardware Connection")

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
* [FSP Known Issues](https://github.com/renesas/fsp/issues)

# Project Notes #

## System Level Block Diagram ##

![usb_multi_host_hld](images/usb_multi_host_hld.png "High Level Block Diagram")

## FSP Modules Used ##
List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage  | Searchable Keyword (using New Stack > Search) |
|-------------|--------|-----------------------------------------------|
| FreeRTOS+FAT | The FreeRTOS+FAT port provides notifications for insertion and removal of removable media and provides initialization functions required by FreeRTOS+FAT. | rm_freertos_plus_fat |
| Block Media USB | Middleware to implement the block media interface on USB mass storage devices. | rm_block_media_usb |
| USB HMSC | This module provides a USB Host Mass storage class support on RA device. Using USB HMSC in combination with a file system it is possible to communicate with USB storage devices. | r_usb_hmsc |
| USB Basic Driver | USB driver operates in combination with the device class drivers provided by Renesas to form a complete USB stack. | r_usb_basic |
| FreeRTOS Heap 4 | FreeRTOS Heap is required for FreeRTOS standard Library Functions. | FreeRTOS heap 4 |
| USB HCDC | USB HCDC is used for data transfer to and from a CDC peripheral device. | r_usb_hcdc |
| DMAC Transfer | DMAC is used to transfer the USB data to offload MCU usage. | r_dmac |

## Module Configuration Notes ##
This section describes FSP Configurator properties which are important or different from those selected by default.

**Note: The configuration shown in this document is based on the original target board (e.g., EK-RA8P1). Some settings may differ on other supported boards due to hardware differences.**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > USB HMSC Thread > Properties > Settings > Property > Thread > Stack size (bytes) | 1024 | 4096 | This is changed to handle its worst-case function call nesting and local variable usage. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > Properties > Settings > Property > Thread > Priority | 1 | 3 | This is changed to set thread priority. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > Properties > Settings > Property > Common > Memory Allocation > Support Dynamic Allocation | Disabled | Enabled | RTOS objects can be created using RAM that is automatically allocated from the FreeRTOS heap. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > Properties > Settings > Property > Common > Memory Allocation > Total Heap Size | 0 | 61440 | This is changed because Dynamic Allocation support is enabled, so application makes use of amount of RAM available in the FreeRTOS heap. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > Properties > Settings > Property > Common > General > Use Mutexes | Disabled | Enabled | This is changed to use Mutexes. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > Properties > Settings > Property > Common > General > Use Recursive Mutexes | Disabled | Enabled | This is changed to use Recursive Mutexes. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > FreeRTOS+FAT > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > Properties > Settings > Property > Module FreeRTOS+FAT Port for RA > Callback | NULL | free_rtos_fat_callback | As RTOS is used, so the callback function is set, and this callback function will notify user about occurrence of USB events. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > FreeRTOS+FAT > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Common > DMA/DTC Support | DMA Disabled | DMA Enabled | DMAC is used to handle the USB data transfer to offload MCU usage. |
| configuration.xml > Stacks > Threads > USB HCDC Thread > Properties > Settings > Property > Thread > Stack Size | 1024 | 4096 | This is changed to handle its worst-case function call nesting and local variable usage. |
| configuration.xml > Stacks > Threads > USB HCDC Thread > Properties > Settings > Property > Thread > Priority | 1 | 2 | This is changed to set thread priority. |

**Configuration Properties if USB Speed as High-Speed**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > USB HMSC Thread > FreeRTOS+FAT > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Speed | Full Speed | Hi Speed | USB Speed is configured as **Hi Speed**. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > FreeRTOS+FAT > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Module Number | USB_IP0 Port | USB_IP1 Port | This property is used to specify USB module number to be used as per configured USB speed. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > FreeRTOS+FAT > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > g_basic0 USB (r_usb_basic) > g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Transfer Size | 2 Bytes | 4 Bytes | The transfer size of DMA for **High Speed** requires **4 Bytes**. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > FreeRTOS+FAT > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > g_basic0 USB (r_usb_basic) > g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Activation Source | No ELC Trigger | USBHS FIFO 1 (DMA transfer request 1) | This is an event trigger for DMA transfer 1 instance for source pointer address. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > FreeRTOS+FAT > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > g_basic0 USB (r_usb_basic) > g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Transfer Size | 2 Bytes | 4 Bytes | The transfer size of DMA for **High Speed** requires **4 Bytes**. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > FreeRTOS+FAT > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > g_basic0 USB (r_usb_basic) > g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Properties > Settings > Property > g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Activation Source | No ELC Trigger | USBHS FIFO 0 (DMA transfer request 0) | This is an event trigger for DMA transfer 0 instance for source pointer address. |

**Configuration Properties if USB Speed as Full-Speed**
|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > USB HMSC Thread > FreeRTOS+FAT > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Speed | Full Speed | Full Speed | USB Speed is configured as **Full Speed**. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > FreeRTOS+FAT > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > g_basic0 USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 USB (r_usb_basic) > USB Module Number | USB_IP0 Port | USB_IP0 Port | This property is used to specify USB module number to be used as per configured USB speed. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > FreeRTOS+FAT > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > g_basic0 USB (r_usb_basic) > g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Transfer Size | 2 Bytes | 2 Bytes | The transfer size of DMA for **Full Speed** requires **2 Bytes**. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > FreeRTOS+FAT > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > g_basic0 USB (r_usb_basic) > g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Activation Source | No ELC Trigger | USBFS FIFO 1 (DMA/DTC transfer request 1) | This is an event trigger for DMA transfer 1 instance for source pointer address. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > FreeRTOS+FAT > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > g_basic0 USB (r_usb_basic) > g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Transfer Size | 2 Bytes | 2 Bytes | The transfer size of DMA for **Full Speed** requires **2 Bytes**. |
| configuration.xml > Stacks > Threads > USB HMSC Thread > FreeRTOS+FAT > FreeRTOS+FAT Port for RA (rm_freertos_plus_fat) > g_basic0 USB (r_usb_basic) > g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Activation Source | No ELC Trigger | USBFS FIFO 0 (DMA/DTC transfer request 0) | This is an event trigger for DMA transfer 0 instance for source pointer address. |

## API Usage ##

The table below lists the FSP provided APIs used at the application layer by this example project.

| API Name    | Usage                                                                          |
|-------------|--------------------------------------------------------------------------------|
| RM_FREERTOS_PLUS_FAT_Open | This API is used to initialize lower layer media device. |
| RM_FREERTOS_PLUS_FAT_MediaInit | This API is used to initialize the media device. |
| RM_FREERTOS_PLUS_FAT_DiskInit | This API is used to initialize a FreeRTOS+FAT disk structure. |
| RM_FREERTOS_PLUS_FAT_DiskDeinit | This API is used to deinitialize a FreeRTOS+FAT disk structure. |
| RM_FREERTOS_PLUS_FAT_Close | This API is used to close media device. |
| FF_Format | This API is used to format a partition of a disk. |
| FF_Mount | This API is used to mount the specified partition. |
| FF_FS_Add | This API is used to add a mounted partition to the FreeRTOS-Plus-FAT virtual file system. |
| ff_fopen | This API is used to open a file. |
| ff_stat | This API is used to retrieve information about a file. |
| ff_fread | This API is used to read data from a file. |
| ff_fwrite | This API is used to write data to a file. |
| ff_remove | This API is used to remove a file. |
| ff_fclose | This API is used to flush and close a file. |
| stdioGET_ERRNO | This API is used to get the error code. |
| R_USB_HostControlTransfer |	This API is used to perform a USB host control transfer. |
| R_USB_Write | This API is used to request a USB data write operation. |
| R_USB_Read | This API is used to request a USB data read operation. |

## Verifying Operation ##

1. Import the example project (EP), generate, and build the EP.
2. Set up the hardware connections as mentioned in the [Hardware Connections](#hardware-connections) section.
3. Open a serial terminal application (e.g., Tera Term) to view output logs, configure the settings as shown below:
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
5. After the main menu is displayed on the terminal application, the user can select options to perform USB operations.

### The images below showcase the output ###

**Note: Execution results may vary depending on the supported features and hardware capabilities of each board. The following example shows the execution output on the EK-RA8P1 board:**

* The EP information :

![ep_info](images/ep_info.png "EP Information")

**Option 1: Connecting to the CDC and MSC devices (usb_composite EP)**

* The CDC and MSC devices are connected:

![cdc_and_msc_devices_connected](images/cdc_and_msc_devices_connected.png "CDC and MSC devices connected ")

* Write and read CDC data operation:

![cdc_and_msc_devices_write_read_cdc_data](images/cdc_and_msc_devices_write_read_cdc_data.png "CDC and MSC devices write and read CDC data")

* Format disk: Due to limitations in RAM size on the MCU, it is unable to format the USB drive (FAT16 or FAT32) when testing with the usb_composite EP.

![cdc_and_msc_devices_format_msc](images/cdc_and_msc_devices_format_msc.png "CDC and MSC devices format")

* Write and read MSC data operation:

![cdc_and_msc_devices_write_read_msc_data](images/cdc_and_msc_devices_write_read_msc_data.png "CDC and MSC devices write and read MSC data")
   
* Delete the created file operation:

![cdc_and_msc_devices_delete_file](images/cdc_and_msc_devices_delete_file.png "CDC and MSC devices delete file")

* Safely eject USB devices operation:

![cdc_and_msc_devices_safely_eject](images/cdc_and_msc_devices_safely_eject.png "CDC and MSC devices safely eject")

* Re-initialize operation:

![cdc_and_msc_devices_fat_reinit](images/cdc_and_msc_devices_fat_reinit.png "CDC and MSC devices re-initialization")  

* Notify USB devices are disconnected without first using the Safely eject option and waiting for USB devices to reconnect:

![cdc_and_msc_devices_disruption_notification](images/cdc_and_msc_devices_disruption_notification.png "CDC and MSC devices disruption notification")

**Option 2: Connecting to a USB flash drive**

* The MSC device is connected:

![msc_device_connected](images/msc_device_connected.png "MSC device connected")

* Format disk:

![msc_device_format](images/msc_device_format.png "MSC device format")

* Write and read MSC data operation:

![msc_device_write_read_data](images/msc_device_write_read_data.png "MSC device write and read data")

* Delete the created file operation:

![msc_device_delete_file](images/msc_device_delete_file.png "MSC device delete file")

* Safety eject USB drive operation:

![msc_device_safely_eject](images/msc_device_safely_eject.png "MSC device safely eject")

* Re-initialize USB drive operation:

![msc_device_fat_reinit](images/msc_device_fat_reinit.png "MSC device re-initialization")

* Notify USB device is disconnected without first using the Safely eject option and waiting for USB device to reconnect:

![msc_device_disruption_notification](images/msc_device_disruption_notification.png "MSC device disruption notification")

**Option 3: Connecting to CDC device (usb_pcdc EP)**

* The CDC device is connected: 

![cdc_device_connected](images/cdc_device_connected.png "CDC device connected")

* Get kit information from CDC device operation:

![cdc_device_first_info](images/cdc_device_first_info.png "CDC device first information")

* Get next step information from CDC device operation:

![cdc_device_second_info](images/cdc_device_second_info.png "CDC device second information")

* Remove the CDC device:

![cdc_device_remove](images/cdc_device_remove.png "CDC device remove")

## Special Topic ##
To change USB speed mode, the user can refer to the following configuration:

* USB High-Speed configuration with DMAC support:

![usbhs_g_basic0](images/usbhs_g_basic0.png "USBHS g_basic0")

![usbhs_g_transfer0](images/usbhs_g_transfer0.png "USBHS g_transfer0")

![usbhs_g_transfer1](images/usbhs_g_transfer1.png "USBHS g_transfer1")

 * USB Full-Speed configuration with DMAC support:

![usbfs_g_basic0](images/usbfs_g_basic0.png "USBFS g_basic0")

![usbfs_g_transfer0](images/usbfs_g_transfer0.png "USBFS g_transfer0")

![usbfs_g_transfer1](images/usbfs_g_transfer1.png "USBFS g_transfer1")

**Note:**
* **For HMSC operation:**
  * Format the USB drive with the FAT16/FAT32 file system before performing any operation.
    * Note: Due to limitations in RAM size on the MCU, it is unable to format the USB drive (FAT16 or FAT32) when testing with the usb_composite EP.
  * Data written can also be manually verified in file ra_usb.txt.
  * The user is expected to execute the "Safely eject" option before removing the USB device; otherwise, further file operations may fail and USB data may be corrupted.
  * If the USB device is removed without using the "Safely eject" option, the user is recommended to perform "Safely eject" and re-initialize the USB device. This helps ensure that USB operations do not fail after an unexpected removal.
* **For CDC operation:**
  * The user is expected to enter data not exceeding 64 bytes in size.
	   