# Introduction #

The example project demonstrates how to use FileX Block Media QSPI with LevelX on Renesas RA MCUs. The project performs various file operations (open, close, read, write, format, and erase) and adds timestamps to files on the QSPI flash, based on user input from the terminal. Status information and error messages are displayed on the terminal.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects.

## Required Resources ##
To build and run the FileX Block Media QSPI LevelX example project, the following resources are needed.

### Software ###
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e2 studio: Version 2026-10.1
* LLVM Embedded Toolchain for ARM: Version 22.1.0
* Terminal Console Application: Tera Term or a similar application

### Hardware ###
* Supported RA boards: EK-RA4M2, EK-RA4M3, EK-RA6E2, EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA4L1, EK-RA4C1.
  * 1 x Renesas RA board.
  * 1 x USB cable for programming and debugging (USB cable type varies by board model).
  * 1 x Host PC.

### Hardware Connections ###
* Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and debugging.

* For EK-RA6E2:
    * Connect jumper J35 pins.

* For EK-RA4L1:
    * Connect jumper J15 pins.
    * E1 must be closed.

* For EK-RA4C1:
    * The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3 and turn OFF SW4-4 to use the on-board debug functionality.

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
* [FSP Known Issues](https://github.com/renesas/fsp/issues)

# Project Notes #

## System Level Block Diagram ##
![filex_block_media_qspi_levelx_hld](images/filex_block_media_qspi_levelx_hld.jpg "FileX Block Media QSPI with LevelX Block Diagram")

## FSP Modules Used ##
List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage  | Searchable Keyword (using New Stack > Search) |
|-------------|-----------------------------------------------|-----------------------------------------------|
| FileX on LevelX NOR | With FileX on LevelX NOR driver, the user can operate the file system on NOR flash devices with wear-levelling performed by LevelX. | level |

## Module Configuration Notes ##
This section describes FSP Configurator properties that are important or different from those selected by default.

**Note: The configuration shown in this document is based on the original target board (e.g., EK-RA4C1). Some settings may differ on other supported boards due to hardware differences.**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > Stacks > Threads > FileX Thread > Properties > Settings > Property > Thread > Stack size (bytes) | 1024 | 4096 | Increased stack area to accommodate FileX function calls. |
| configuration.xml > Stacks > Threads > FileX Thread > g_fx_media0 Azure RTOS FileX on LevelX NOR > Properties > Settings > Property > Module g_fx_media0 Azure RTOS FileX on LevelX NOR > Total Sectors | 57337 | 65536 | Total sectors calculated for on-board QSPI flash MX25L25645G with block size 65,536. |
| configuration.xml > Stacks > Threads > FileX Thread > g_rm_levelx_nor_spi0 LevelX NOR Port (rm_levelx_nor_spi) > Properties > Settings > Property > Module g_rm_levelx_nor_spi0 LevelX NOR Port (rm_levelx_nor_spi) > Memory Size (bytes) | 33554432 | 0x2000000 | Memory size given in hex. |
| configuration.xml > Stacks > Threads > FileX Thread > g_qspi0 QSPI (r_qspi) > Properties > Settings > Property > Module g_qspi0 QSPI (r_qspi) > General > SPI Protocol | Extended SPI | QPI | QPI mode is selected. |
| configuration.xml > Stacks > Threads > FileX Thread > g_qspi0 QSPI (r_qspi) > Properties > Settings > Property > Module g_qspi0 QSPI (r_qspi) > General > Address Bytes | 3 | 4 | 4-byte address mode is selected. |

## API Usage ##
The table below lists the FSP provided APIs used at the application layer by this example project.

| API Name    | Usage                                                                          |
|-------------|--------------------------------------------------------------------------------|
| fx_system_initialize | This function initializes the various control data structures for the FileX System component. |
| lx_nor_flash_initialize | This function initializes the NOR flash support. |
| fx_system_date_set | This function sets the system date to the variable used by the caller. |
| fx_system_time_set | This function sets the system time to the variable used by the caller. |
| fx_media_format | This function formats specified media - FAT12/16/32 format. |
| fx_media_open | This function opens media and checks for errors. |
| fx_media_close | This function closes media. |
| fx_file_create | This function verifies the file name, checks for various errors and creates an empty file. |
| fx_file_open | This function opens the specified file for either reading or writing. |
| fx_file_close | This function closes the specified file. |
| fx_file_read | This function reads the specified number of bytes. |
| fx_file_write | This function writes the specified number of bytes into the file's data area. |
| fx_file_date_time_set | This function sets the date and time of the specified file. |
| fx_file_delete | This function deletes the specified file. |
| R_QSPI_Open | This function opens the QSPI driver module. |
| R_QSPI_Close | This function closes the QSPI driver module. |
| R_QSPI_DirectWrite | This function writes raw data directly to the QSPI. |
| R_QSPI_DirectRead | This function reads raw data directly from the QSPI. |
| R_QSPI_StatusGet | This function gets the write or erase status of the flash. |

## Verifying Operation ##
1. Import, generate, build the example project.
2. Before running the example project, make sure [Hardware Connections](#hardware-connections) are completed.
3. Open a serial terminal application (e.g., Tera Term) to view output log, configure the settings as shown below:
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
5. After the main menu is displayed on the terminal application, the user selects options as desired.
    * Type '1' and enter to erase the QSPI flash device before using LevelX for the first time.
    * Type '2' and enter to format media.
    * Type '3' and enter to create a text file on QSPI flash and write pre-defined data.
    * Type '4' and enter to create another text file on QSPI flash, write and read pre-defined data, then compare the read and write data.

**The images below showcase the output**

**Note: Execution results may vary depending on the supported features and hardware capabilities of each board. The following example shows the execution output on the EK-RA4C1 board:**

The EP information and the main menu:

![filex_qspi_levelx_ep_info](images/filex_qspi_levelx_ep_info.jpg "EP Information")

Option 1 - Erase the QSPI flash device:

![filex_qspi_levelx_ep_operation_1](images/filex_qspi_levelx_ep_operation_1.jpg "EP Operation 1")

Option 2 - Format media:

![filex_qspi_levelx_ep_operation_2](images/filex_qspi_levelx_ep_operation_2.jpg "EP Operation 2")

Option 3 - Create file_1.txt and write data:

![filex_qspi_levelx_ep_operation_3](images/filex_qspi_levelx_ep_operation_3.jpg "EP Operation 3")

Option 4 - Create file_2.txt, write, read and compare data:

![filex_qspi_levelx_ep_operation_4](images/filex_qspi_levelx_ep_operation_4.jpg "EP Operation 4")

## Special Topics ##
* EK-RA6E2 board uses the onboard Adesto AT25SF128A QSPI flash.
* Format the QSPI flash before performing any operation.
* The example project writes 10 KB of predefined data. The user can modify the amount of data written by changing the WRITE_ITEM_SIZE macro in the application code.
* The board_qspi.c and board_qspi.h files contain APIs for configuring and initializing the QSPI flash device. They configure 4-byte addressing and the Quad-SPI protocol, except for EK-RA6E2, which uses 3-byte addressing and the Extended SPI protocol.
* When running LevelX on a device for the first time, select the first option in the main menu to erase the QSPI flash device. Otherwise, subsequent operations may fail and the example project may enter the error trap.
