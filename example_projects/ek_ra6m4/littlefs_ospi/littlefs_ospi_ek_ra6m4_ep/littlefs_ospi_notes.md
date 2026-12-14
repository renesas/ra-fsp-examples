# Introduction #

This example project demonstrates basic functionalities of LittleFS for external flash (e.g., SPI, OSPI, QSPI) on RA MCU based on FSP. The project will perform various file system operations based on the user's selection from menu options, such as erase entire flash, erase 32 KB flash, format file system, directory management (create, get properties, delete), and file management (create, write, read, delete). The terminal application is used as the user interface. The menu options and system messages (errors and information messages) will be printed on the terminal application during the execution of the project.

In the Main Menu, the user selects a sub menu such as Flash Operations Menu, Directory Operations Menu, File Operations Menu.
1. Flash Operations.
2. Directory Operations.
3. File Operations.

In the Flash Operations Menu, the user selects operation to perform.
1. Erase the entire Flash.
2. Erase the first 32 KB of the Flash.
3. Format the File System.
4. Go back to the Main Menu.

In the Directory Operations Menu, the user selects operation to perform.
1. Create the Directory.
2. Get the Directory Properties.
3. Delete the Directory.
4. Go back to the Main Menu.

In the File Operations Menu, the user selects operation to perform.
1. Open the File.
2. Write to the File.
3. Read from the File.
4. Delete the File.
5. Go back to the Main Menu.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects and [readme.txt](./readme.txt) for specifics of operation.

## Required Resources ## 
The following resources are needed to build and run the littlefs_ospi example project.

### Hardware ###
Supported RA boards: EK-RA6M5, EK-RA6M4
* 1 x Renesas RA board.
* 1 x Micro USB cable for programming and debugging.

### Hardware Connections  ###
  * Connect the USB Debug port on the RA board to the host PC via a micro USB cable. 

### Software ###
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e2 studio: Version 2026-10.1
* SEGGER J-Link RTT Viewer: Version 9.96a
* GCC ARM Embedded Toolchain: Version 15.3.1.arm-15-149

Refer to the software required section in [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf)

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
- [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
- [FSP Known Issues](https://github.com/renesas/fsp/issues)

# Project Notes #

## System Level Block Diagram ##
 High level block diagram of the system is as shown below:
 
![littlefs_ospi](images/littlefs_external_flash_hld.png "High Level Block Diagram")

## FSP Modules Used ##
List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage | Searchable Keyword  |
|-------------|-----------------------------------------------|-----------------------------------------------|
| LittleFS | LittleFS is used for file system operation. | LittleFS |
| LittleFS on SPI Flash | This module provides the hardware port layer for the LittleFS file system on SPI flash memory. | rm_littlefs_spi_flash |
| OSPI Flash | OSPI is used to configure flash device and perform write, read, or erase operations on flash device's memory array. | r_ospi |
| DMAC | DMAC is used to write data to OSPI flash and read back to verification without CPU. | r_dmac |

**Note:**
* Blocking Read/Write/Erase:  
  The LittleFS port blocks on Read/Write/Erase calls until the operation has completed.
* Memory Constraints:  
  The block size defined in the LittleFS configuration must be a multiple of the data flash erase size of the MCU. It must be greater than 104 bytes which is the minimum block size of a LittleFS block. 

## Module Configuration Notes ##
This section describes FSP configuration properties that are important or different from those selected by default.

**Configuration Properties for using LittleFS**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
|-----------------------------------------|-------------------|----------------|------------|
| configuration.xml > Stacks > Properties > LittleFS > Settings > Property > Common > Use Malloc | Enabled | Enabled | Enable to use malloc with LittleFS. |
| configuration.xml > BSP > Properties > Settings > Property > RA Common > Heap size (bytes) | 0 | 0x400 | A heap size is required to use malloc with LittleFS. |
| configuration.xml > BSP > Properties > Settings > Property > RA Common > Main stack size (bytes) | 0x400 | 0x800 | Set the size of the main program stack. |

**Configuration without using malloc**
|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
|-----------------------------------------|-------------------|----------------|------------|
| configuration.xml > Stacks > Properties > LittleFS > Settings > Property > Common > Use Malloc | Enabled | Disabled | Disable to not use malloc with LittleFS. |
| configuration.xml > BSP > Properties > Settings > Property > RA Common > Heap size (bytes) | 0 | 0 | The main heap size is disabled by default. |
| configuration.xml > BSP > Properties > Settings > Property > RA Common > Main stack size (bytes) | 0x400 | 0x800 | Set the size of the main program stack. |

**Configuration Properties for using LittleFS on SPI Flash**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
|-----------------------------------------|-------------------|----------------|------------|
| configuration.xml > Stacks > Properties > LittleFS on SPI Flash (rm_littlefs_spi_flash) > Settings > Property > Module LittleFS on SPI Flash (rm_littlefs_spi_flash) > Read Size | 1 | 1 | Minimum size of a block read. |
| configuration.xml > Stacks > Properties > LittleFS on SPI Flash (rm_littlefs_spi_flash) > Settings > Property > Module LittleFS on SPI Flash (rm_littlefs_spi_flash) > Program Size | 4 | 4 | Minimum size of a block program. |
| configuration.xml > Stacks > Properties > LittleFS on SPI Flash (rm_littlefs_spi_flash) > Settings > Property > Module LittleFS on SPI Flash (rm_littlefs_spi_flash) > Block Size (bytes) | 4096 | 4096 | Size of an erasable block. |
| configuration.xml > Stacks > Properties > LittleFS on SPI Flash (rm_littlefs_spi_flash) > Settings > Property > Module LittleFS on SPI Flash (rm_littlefs_spi_flash) > Block Cycles | 1024 | 1024 | Number of erase cycles before LittleFS evicts metadata logs and moves the metadata to another block. |
| configuration.xml > Stacks > Properties > LittleFS on SPI Flash (rm_littlefs_spi_flash) > Settings > Property > Module LittleFS on SPI Flash (rm_littlefs_spi_flash) > Cache Size | 64 | 64 | Size of block caches. |
| configuration.xml > Stacks > Properties > LittleFS on SPI Flash (rm_littlefs_spi_flash) > Settings > Property > Module LittleFS on SPI Flash (rm_littlefs_spi_flash) > Lookahead Size | 16 | 16 | Size of the lookahead buffer in bytes. |
| configuration.xml > Stacks > Properties > LittleFS on SPI Flash (rm_littlefs_spi_flash) > Settings > Property > Module LittleFS on SPI Flash (rm_littlefs_spi_flash) > Memory Size (bytes) | 33554432 | 0x4000000 | Set the size that LittleFS Memory should be used. |


**Configuration Properties for using OSPI Flash**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
|-----------------------------------------|-------------------|----------------|------------|
| configuration.xml > Stacks > Properties > g_ospi OSPI Flash (r_ospi) > Settings > Property > Common > DMAC Support | Disable | Enable | Enable DMAC support for the OSPI module. |
| configuration.xml > Stacks > Properties > g_ospi OSPI Flash (r_ospi) > Settings > Property > Module g_ospi OSPI Flash (r_ospi) > General > Channel | 0 | 1 | Use OSPI Channel 1 to communicate with flash device. |
| configuration.xml > Stacks > Properties > g_ospi OSPI Flash (r_ospi) > Settings > Property > Module g_ospi OSPI Flash (r_ospi) > General > SPI Protocol | SPI | Dual data rate OPI | Select Dual data rate OPI as the SPI protocol. |
| configuration.xml > Stacks > Properties > g_ospi OSPI Flash (r_ospi) > Settings > Property > Module g_ospi OSPI Flash (r_ospi) > Chip Select Timing Setting > Memory Mapped Read Pull-up Timing | 5 SPI/SOPI | 7 SPI/SOPI, 6.5 DOPI | Select memory mapped read signal pull-up timing setting in OCTACLK units. |
| configuration.xml > Stacks > Properties > g_ospi OSPI Flash (r_ospi) > Settings > Property > Module g_ospi OSPI Flash (r_ospi) > Chip Select Timing Setting > Pull-up Timing | 5 SPI/SOPI | 7 SPI/SOPI, 6.5 DOPI | Select signal pull-up timing setting in OCTACLK units. |


**Configure OCTASPICLK in Clock Configuration**
|   Configure Clock path   |   Default Value   |   Used Value   |   Reason   |
|-----------------------------------------|-------------------|----------------|------------|
| configuration.xml > Clocks > Clocks Configuration > OCTASPICLK | OCTASPICLK Disabled | OCTASPICLK Src: PLL | Enable operating clock for OCTASPI module by PLL clock source. |

## API Usage ##
The table below lists the FSP provided API used at the application layer in this example project.

| API Name    | Usage                                                                          |
|-------------|--------------------------------------------------------------------------------|
| RM_LITTLEFS_SPI_FLASH_Open | This API is used to open the driver and initialize the lower layer driver. |
| RM_LITTLEFS_SPI_FLASH_Close | This API is used to close the lower-level driver. |
| lfs_mount | This API is used to mount a LittleFS. |
| lfs_unmount | This API is used to unmount a LittleFS. |
| lfs_format | This API is used to format a block device with the LittleFS. |
| lfs_mkdir | This API is used to create a directory. |
| lfs_stat | This API is used to find info about a file or directory. |
| lfs_remove | This API is used to remove a file or directory. |
| lfs_file_open | This API is used to open a file (Used malloc). |
| lfs_file_opencfg | This API is used to open a file with extra configuration (Unused malloc). |
| lfs_file_close | This API is used to close a file. |
| lfs_file_write | This API is used to write data to the file. |
| lfs_file_seek | This API is used to change the position of the file. |
| lfs_file_read | This API is used to read data from the file. |
| R_OSPI_Open | This API is used to initialize OSPI module. |
| R_OSPI_SpiProtocolSet | This API is used to change OSPI's protocol mode. |
| R_OSPI_DirectTransfer | This API is used to write or read flash device registers. |
| R_OSPI_Erase | This API is used to erase a Flash device's sector. |
| R_OSPI_Close | This API is used to de-initialize OSPI module. |
| R_OSPI_StatusGet | This API is used to get the write or erase status of the flash. |

## Verifying Operation ##
1. Import the example project.
2. Generate, build the example project.
3. Connect the RA MCU debug port to the host PC via a micro USB cable.
4. Debug or flash the example project to the RA board.
5. Open the J-Link RTT Viewer on the host PC.
6. After the main menu is displayed on the J-Link RTT Viewer, the user selects options to perform file system management as desired.
    * Type '1' and enter to select Flash Operations Menu.
	    * Type '1' and enter to erase the entire flash.
		* Type '2' and enter to erase the first 32 KB of the flash.
		* Type '3' and enter to format the file system.
		* Type '4' and enter to go back to the Main Menu.  
		**Note: After erasing the entire flash or 32 KB flash, the user must format the file system.**

	* Type '2' and enter to select Directory Operations Menu.
		* Type '1' and enter to create a new directory.
		* Type '2' and enter to get the root directory properties.
		* Type '3' and enter to delete a directory.
		* Type '4' and enter to go back to the Main Menu.

	* Type '3' and enter to select File Operations Menu.
		* Type '1' and enter to create an empty file or open an existed file.
		* Type '2' and enter to write a fixed content into a file.
		* Type '3' and enter to read the entire file and display the first 1 KB of its content.
		* Type '4' and enter to delete a file.
		* Type '5' and enter to go back to the Main Menu.

The images below showcase the output on the J-Link RTT Viewer:

The EP information:

![ep_info](images/RTT_EP_Information.png "EP Information")

The EP Menu

* The Main Menu:

![main_menu](images/RTT_Memu_main.png "Main Menu")

* The Flash Operations Menu:

![flash_menu](images/RTT_Menu_Flash_Operations.png "The Flash Operations Menu")

* The Directory Operations Menu:

![dir_menu](images/RTT_Menu_Dir_Operations.png "The Directory Operations Menu")

* The File Operations Menu:

![file_menu](images/RTT_Menu_File_Operations.png "The File Operations Menu")

Flash Operations

* Erase the entire Flash:

![erase_entire_flash](images/RTT_Flash_erase_entire.png "Erase the entire Flash")

* Erase the first 32 KB of the flash:

![erase_32kb_flash](images/RTT_Flash_erase_32KB.png "Erase the first 32 KB of the flash")

* Format the File System:

![format_file_system](images/RTT_Format_file_system.png "Format the File System")

* Go back to the Main Menu:

![flash_go_back](images/RTT_Flash_back_to_main_menu.png "Go back to the Main Menu")


Directory Operations

* Create Directory:

![directory_create](images/RTT_Dir_create.png "Directory Create")

* Get Directory Properties:

![directory_get_properties](images/RTT_Dir_get_properties.png "Directory Get Properties")

* Delete Directory:

![directory_delete](images/RTT_Dir_delete.png "Directory Delete")

* Go back to the Main Menu:

![directory_go_back](images/RTT_Dir_back_to_main_menu.png "Go back to the Main Menu")


File Operations

* Create an empty file or open an existed file:

![file_create](images/RTT_File_open.png "Create an empty file or open an existed file")

* Write to the File:

![file_write](images/RTT_File_write.png "Write to the File")

* Read from the File:

![file_read](images/RTT_File_read.png "Read from the File")

* Delete File:

![file_delete](images/RTT_File_delete.png "Delete File")

* Go back to the Main Menu:

![file_go_back](images/RTT_File_back_to_main_menu.png "Go back to the Main Menu")
