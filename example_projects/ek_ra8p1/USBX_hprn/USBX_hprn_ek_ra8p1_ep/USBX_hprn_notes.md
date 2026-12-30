# Introduction #
The example project demonstrates the basic functionality of the USBX Host Printer (HPRN) class on Renesas RA MCUs using Azure RTOS and Renesas FSP. The RA board acts as a USB host to communicate with a connected printer and print a test page. The application status is displayed on the terminal.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects.

## Required Resources ##
To build and run the USBX HPRN example project, the following resources are needed.

### Software ###
Refer to software requirements mentioned in [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf)

### Hardware ###
* Supported RA boards: EK-RA6M5, EK-RA6M3, EK-RA6M4, EK-RA8M1, EK-RA8D1, MCK-RA8T1, EK-RA4L1, EK-RA8E2, EK-RA8P1, MCK-RA8T2, EK-RA8D2, EK-RA8M2.
    * 1 x Renesas RA board.
    * 1 x USB cable for programming and debugging (USB cable type varies by board model).
    * 1 x OTG cable for connecting the RA board to the USB printer (OTG cable type varies by board model).
    * 1 x Printer with a USB interface.
    * 1 x Printer USB cable to connect the printer to the RA board.

### Hardware Connections ###
* Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and debugging.
* For EK-RA6M4, EK-RA8M1, EK-RA8D1 (Full-Speed):
    * Jumper J12: Connect pins 1-2.
    * Remove jumper J15 pins.
    * Connect the USB printer to the J11 connector using the appropriate OTG cable and the printer's USB cable.

* For MCK-RA8T1 (Full-Speed):
    * Jumper JP9: Connect pins 1-2.
    * Remove jumper JP10 pins.
    * Connect the USB printer to the CN14 connector using the appropriate OTG cable and the printer's USB cable.

* For EK-RA4L1 (Full-Speed):
    * Turn OFF S4-4 to use USB Host Controller.
    * Set J17 jumper to pins 2-3, Set J7 jumper to use P407 for USBFS VBUS.
    * Connect the USB printer to the J11 connector using the appropriate OTG cable and the printer's USB cable.
	
* For EK-RA8E2, EK-RA8D2 (Full-Speed):
    * Connect the USB printer to the J11 connector using the appropriate OTG cable and the printer's USB cable.

* For MCK-RA8T2 (Full-Speed):
    * Jumper JP6: Connect pins 1-2.
    * Remove jumper JP7 pins.
    * Connect the USB printer to the CN18 connector using the appropriate OTG cable and the printer's USB cable.

* For EK-RA6M3 (High-Speed):
    * Jumper J7: Connect pins 1-2.
    * Remove jumper J17 pins.
    * Connect the USB printer to the J6 connector using the appropriate OTG cable and the printer's USB cable.

* For EK-RA6M5 (High-Speed):
    * Jumper J7: Connect pins 1-2.
    * Remove jumper J17 pins.
    * Connect the USB printer to the J31 connector using the appropriate OTG cable and the printer's USB cable.

* For EK-RA8P1, EK-RA8D2, EK-RA8M2 (High-Speed):
    * For EK-RA8M2: The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
    * Connect the USB printer to the J7 connector using the appropriate OTG cable and the printer's USB cable.

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
* [FSP Known Issues](https://github.com/renesas/fsp/issues)

# Project Notes #

## System Level Block Diagram ##
High level block diagram of the system is shown below:

![usbx_hprn_hld](images/usbx_hprn_hld.jpg "USBX HPRN High Level Block Diagram")

## FSP Modules Used ##
List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage  | Searchable Keyword (using New Stack > Search) |
| :---------: | :---------------: | :------------: |
| USBX HPRN | This module provides USBX Host Printer class support on RA device. | hprn |

## Module Configuration Notes ##
This section describes FSP Configurator properties that are important or different from those selected by default.

**Note: The configuration shown in this document is based on the original target board (e.g., EK-RA8P1). Some settings may differ on other supported boards due to hardware differences.**

**Common Configuration Properties**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > BSP > Properties > Settings > Property > RA Common > Main stack size (bytes) | 0x400 | 0x1000 | Main program thread stack is configured to store the local variables of different functions in the code. |
| configuration.xml > BSP > Properties > Settings > Property > RA Common > Heap size (bytes) | 0 | 0x400 | Heap size is required for standard library functions to be used. |
| configuration.xml > Stacks > Threads > USBX HPRN > Properties > Settings > Property > Common > Timer > Timer Ticks Per Second | 100 | 1000 | The default ticks should be 1000 indicating 1 tick per millisecond. |
| configuration.xml > Stacks > Threads > USBX HPRN > Properties > Settings > Property > Thread > Priority | 1 | 15 | USBX HPRN thread priority is lowered to allow the other USB operations to be serviced at a faster rate. |
| configuration.xml > Stacks > Threads > USBX HPRN > USBX HPRN Stacks > g_basic USB (r_usb_basic) > Properties > Settings > Property > Common > DMA/DTC Support | DMA Disabled | DMA Enabled | DMAC is used to handle the USB data transfer to offload MCU usage. |
| configuration.xml > Stacks > Threads > Terminal Thread > Properties > Settings > Property > Thread > Priority | 1 | 16 | Terminal thread priority is lowered to allow the internal thread taking priority. |
| configuration.xml > Stacks > Threads > Terminal Thread > Properties > Settings > Property > Thread > Stack size (bytes) | 1024 | 4096 | The size of the Terminal thread stack is increased so that data from any type of file can be printed on the terminal. |

**Configuration Properties if USB Speed as High-Speed - For boards that supports High-Speed**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > USBX HPRN > USBX HPRN Stacks > g_basic USB (r_usb_basic) > Properties > Settings > Property > Module g_basic USB (r_usb_basic) > USB Speed | Full Speed | Hi Speed | USB Speed is configured as **Hi Speed**. According to the USB Speed, DMA settings should be updated. |
| configuration.xml > Stacks > Threads > USBX HPRN > USBX HPRN Stacks > g_basic USB (r_usb_basic) > Properties > Settings > Property > Module g_basic USB (r_usb_basic) > USB Module Number | USB_IP0 Port | USB_IP1 Port | This property is used to specify USB module number to be used as per configured USB speed. |
| configuration.xml > Stacks > Threads > USBX HPRN > USBX HPRN Stacks > g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Transfer Size | 2 Bytes | 4 Bytes | The transfer size of DMA for **High-Speed** requires **4 Bytes**. |
| configuration.xml > Stacks > Threads > USBX HPRN > USBX HPRN Stacks > g_transfer0 Transfer (r_dmac) USBHS FIFO 1 (DMA transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) > Activation Source | No ELC Trigger | USBHS FIFO 1 (DMA transfer request 1) | This is an event trigger for DMA transfer 0 instance for destination pointer address. |
| configuration.xml > Stacks > Threads > USBX HPRN > USBX HPRN Stacks > g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Transfer Size | 2 Bytes | 4 Bytes | The transfer size of DMA for **High-Speed** requires **4 Bytes**. |
| configuration.xml > Stacks > Threads > USBX HPRN > USBX HPRN Stacks > g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBHS FIFO 0 (DMA transfer request 0) > Activation Source | No ELC Trigger | USBHS FIFO 0 (DMA transfer request 0) | This is an event trigger for DMA transfer 1 instance for source pointer address. |

**Configuration Properties if USB Speed as Full-Speed - For boards that supports Full-Speed**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > USBX HPRN > USBX HPRN Stacks > g_basic USB (r_usb_basic) > Properties > Settings > Property > Module g_basic USB (r_usb_basic) > USB Speed | Full Speed | Full Speed | USB Speed is configured as **Full Speed**. According to the USB Speed, DMA settings should be updated. |
| configuration.xml > Stacks > Threads > USBX HPRN > USBX HPRN Stacks > g_basic USB (r_usb_basic) > Properties > Settings > Property > Module g_basic USB (r_usb_basic) > USB Module Number | USB_IP0 Port | USB_IP0 Port | This property is used to specify USB module number to be used as per configured USB speed. |
| configuration.xml > Stacks > Threads > USBX HPRN > USBX HPRN Stacks > g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Transfer Size | 2 Bytes | 2 Bytes | The transfer size of DMA for **Full-Speed** requires **2 Bytes**. |
| configuration.xml > Stacks > Threads > USBX HPRN > USBX HPRN Stacks > g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Properties > Settings > Property > Module g_transfer0 Transfer (r_dmac) USBFS FIFO 1 (DMA/DTC transfer request 1) > Activation Source | No ELC Trigger | USBFS FIFO 1 (DMA/DTC transfer request 1) | This is an event trigger for DMA transfer 0 instance for destination pointer address. |
| configuration.xml > Stacks > Threads > USBX HPRN > USBX HPRN Stacks > g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Transfer Size | 2 Bytes | 2 Bytes | The transfer size of DMA for **Full-Speed** requires **2 Bytes**. |
| configuration.xml > Stacks > Threads > USBX HPRN > USBX HPRN Stacks > g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Properties > Settings > Property > Module g_transfer1 Transfer (r_dmac) USBFS FIFO 0 (DMA/DTC transfer request 0) > Activation Source | No ELC Trigger | USBFS FIFO 0 (DMA/DTC transfer request 0) | This is an event trigger for DMA transfer 1 instance for source pointer address. |

## API Usage ##
The table below lists the FSP provided API used at the application layer by this example project.

| API Name | Usage |
|-------------|--------------------------------------------------------------------------------|
| R_USB_Open | This API is used to open the USB basic driver. |
| R_USB_Close | This API is used to close the USB basic driver. |
| ux_system_initialize | This API is used to initialize the USBX system. |
| ux_system_uninitialize | This API is used to uninitialize the USBX system. |
| ux_host_stack_initialize | This API is used to initialize the USBX host stack. |
| ux_host_stack_uninitialize | This API is used to uninitialize the USBX host stack. |
| ux_host_class_printer_status_get | This API is used to obtain the printer status. |
| ux_host_class_printer_device_id_get | This API is used to retrieve the printer device ID. |
| ux_host_class_printer_write | This API is used to write data to the printer interface. It returns when the transfer is complete or an error occurs. |
| _ux_host_class_printer_name_get | This API is used to retrieve the printer name. |
| _ux_utility_memory_compare | This API is used to compare memory contents. |
| _ux_utility_string_length_get | This API is used to retrieve the length of a string. |
| tx_event_flags_get | This API is used to retrieve event flags from an event flags group. |
| tx_event_flags_set | This API is used to set or clear event flags in an event flags group. |
| tx_thread_info_get | This API is used to retrieve information about a thread. |
| tx_thread_sleep | This API is used to suspend the calling thread for a specified number of timer ticks. |
| tx_byte_pool_create | This API is used to create a memory byte pool. |
| tx_byte_pool_delete | This API is used to delete a memory byte pool. |
| tx_byte_allocate | This API is used to allocate memory from a byte pool. |
| tx_byte_release | This API is used to release allocated memory back to a byte pool. |
| tx_queue_create | This API is used to create a message queue. |
| tx_queue_delete | This API is used to delete a message queue. |
| tx_queue_send | This API is used to send a message to a queue. |
| tx_queue_receive | This API is used to receive a message from a queue. |

## Verifying Operation ##
* Import, generate, and build the example project (EP).
* Set up hardware connection properly as described in the [Hardware Connections](#hardware-connections) section.
* Download the EP into the RA board.
* Open a serial terminal application (e.g., Tera Term) to view output logs, configure the settings as shown below:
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

**Note: By default, the USBX HPRN example project runs in High-Speed mode (If the RA board supports High-Speed mode).**

### Generate the Printing data array ###

The example project uses a predefined printing data array generated for an HP DeskJet 2130 printer. To use a different USB printer, generate a compatible printing data array by following the steps below.

1. On a Windows PC, install the appropriate printer driver. Print a test page to verify that the printer is working correctly.

2. Open a test document in a text editor or Microsoft Word, then press **Ctrl+P** or select **Print** from the **File** menu.

3. Select the target printer and enable the **Print to file** option.

4. Click **Print** and save the output as a `.pcl` or `.prn` file.

5. Convert the `.pcl` or `.prn` file into a hexadecimal array using the following tool: http://tomeko.net/online_tools/file_to_hex.php?lang=en

6. Replace the existing `s_print_test_page[]` array in `src/usbx_hprn_example_app.c` with the hexadecimal data generated in step 5.

7. Generate, build, and download the USBX HPRN example project to the RA board.

8. Set up hardware connection properly as described in the [Hardware Connections](#hardware-connections) section.

9. Ensure that the USB printer is powered on and ready for printing.

10. Open the serial terminal to monitor the application initialization status.

**The images below showcase the output**

**Note: Execution results may vary depending on the supported features and hardware capabilities of each board. The following example shows the execution output on the EK-RA8P1 board:**

![usbx_hprn_ep_info](images/usbx_hprn_ep_info.jpg "USBX HPRN EP Information")

11. Once the USB printer is detected, the application displays the printer information and prompts the user to enter any character and press Enter to print the test page.

12. After the printing data has been successfully transferred to the printer, the application displays a completion message on the serial terminal.

The images below show the printing status displayed on the serial terminal and the test page printed by an HP DeskJet 2130 printer:

![usbx_hprn_output_log_with_printer](images/usbx_hprn_output_log_with_printer.jpg "USBX HPRN Output Log With Printer")

![usbx_hprn_printer_output](images/usbx_hprn_printer_output.jpg "USBX HPRN Printer Output")

### Verify with USBX PPRN EP if a compatible printer is not available ###

1. Hardware requirements:
    * 2 x Renesas RA boards.
        * 1 x RA board running the USBX HPRN example project (Board 1).
        * 1 x RA board running the USBX PPRN example project (Board 2).
    * 3 x USB cables (USB cable type varies by board model).
        * 2 x USB cables for programming and debugging.
        * 1 x USB cable for connecting Board 1 to Board 2.
    * 1 x OTG cable used with the USB communication cable between Board 1 and Board 2 (OTG cable type varies by board model).

2. Connect the USB debug ports of Board 1 and Board 2 to the host PC using the appropriate USB cables for EP programming and debugging.

3. Connect Board 1, running the USBX HPRN example project, to Board 2, running the USBX PPRN example project, using the appropriate OTG cable and USB communication cable.

4. Import, generate, and build the USBX HPRN and USBX PPRN EPs.

5. Flash the USBX HPRN EP onto Board 1 and the USBX PPRN EP onto Board 2.

6. Open a serial terminal application (e.g., Tera Term) and connect to Board 1 to view the output log for USBX HPRN:

![usbx_hprn_ep_info](images/usbx_hprn_ep_info.jpg "USBX HPRN EP Information")

7. Open J-Link RTT Viewer and connect to Board 2 to view the output log for USBX PPRN:

![usbx_pprn_ep_info](images/usbx_pprn_ep_info.jpg "USBX PPRN EP Information")

8. On the Board 1's terminal, enter any character and press Enter to send the test page data.

![usbx_hprn_enter_any_key](images/usbx_hprn_enter_any_key.jpg "USBX HPRN Enter Any Key")

9. Verify the USBX HPRN output on Board 1:

![usbx_hprn_output_log](images/usbx_hprn_output_log.jpg "USBX HPRN Output Log")

10. Verify the USBX PPRN output on Board 2:

![usbx_pprn_output_log](images/usbx_pprn_output_log.jpg "USBX PPRN Output Log")
