# Introduction #
The example project demonstrates the operation of the FileX file system on block media via the SDHI driver on the RA MCU. With exFAT support enabled, the project will perform various file system operations such as media management (open, get property, format, close), directory management (create, get property, delete), and file management (create, write, read, delete). The terminal is used as user interface. Error and info messages will be printed on the terminal.

Main menu:
1. Media operation.
2. Directory operation.
3. File operation.

Main menu > Media operation:
1. Open Media.
2. Get Media Property.
3. Format Media.
4. Close Media.
5. Go back to main menu.

Main menu > Directory operation:
1. Create Directory.
2. Get Directory property.
3. Delete Directory.
4. Go back to main menu.

Main menu > File operation:
1. Create Empty File.
2. Write To File.
3. Read From File.
4. Delete File.
5. Go back to main menu.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects.

## Required Resources ## 
To build and run the FileX_exFAT_block_media_sdmmc example project, the following resources are needed.

### Software ###
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e2 studio: Version 2026-10.1
* LLVM Embedded Toolchain for ARM: Version 22.1.0
* Terminal Console Application: Tera Term or a similar application

Refer to the software required section in [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf)

### Hardware ###
* Supported RA boards: EK-RA4M2, EK-RA4M3, EK-RA6M1, EK-RA6M2, EK-RA6M3, EK-RA6M3G, EK-RA6M4, EK-RA6M5, FPB-RA6E1, EK-RA8M1, EK-RA8D1, EK-RA8P1, MCK-RA8T2, EK-RA8M2, EK-RA8D2, EK-RA8P1 V2.
    * 1 x Renesas RA board.
    * 1 x USB cable for programming and debugging (USB cable type varies by board model).
    * For EK-RA4M2, EK-RA4M3, EK-RA6M1, EK-RA6M2, EK-RA6M3, EK-RA6M3G, EK-RA6M4, EK-RA6M5, FPB-RA6E1, EK-RA8M1, EK-RA8D1, EK-RA8P1, EK-RA8M2, EK-RA8D2, EK-RA8P1 V2: 
	    * 1 x SD card (e.g., https://shop.sandisk.com/en-sg/products/memory-cards/sd-cards/sandisk-ultra-uhs-i-sd?sku=SDSDUNC-032G-ZN6IN).
	    * 1 x Pmod SD (e.g., https://digilent.com/shop/pmod-sd-full-sized-sd-card-slot/).
	    * Some jumper wires (Should be shorter than 10cm).
    * For MCK-RA8T2:
	    * 1 x MicroSD card (e.g., https://shop.sandisk.com/en-ie/products/memory-cards/microsd-cards/sandisk-ultra-lite-uhs-i-microsd?sku=SDSQUNR-032G-GN3MA).

### Hardware Connections ###

* Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and debugging.

* For EK-RA4M2: (SDHI 4 bits width by default)
	* 1 Bit Width:
		* SD0CMD  P412 (J1:22)    --->    Pmod SD MOSI (J1:2)
		* SD0DAT0 P411 (J1:21)    --->    Pmod SD MISO (J1:3)
		* SD0CLK  P413 (J1:19)    --->    Pmod SD SCK  (J1:4)
		* GND                     --->    Pmod SD GND  (J1:5)
		* +3V3    VCC             --->    Pmod SD VCC  (J1:6)
		* SD0CD   P210 (J4:13)    --->    Pmod SD CD   (J1:9)
		* SD0WP   P209 (J4:14)    --->    Pmod SD WP   (J1:10)

	* 4 Bits Width: Above mentioned connections for 1 Bit Width. In addition below connections:
		* SD0DAT1 P410 (J1:24)    --->    Pmod SD DAT1 (J1:7)
		* SD0DAT2 P206 (J4:9)     --->    Pmod SD DAT2 (J1:8)
		* SD0DAT3 P205 (J4:10)    --->    Pmod SD CS   (J1:1)

* For EK-RA4M3: (SDHI 4 bits width by default)
	* 1 Bit Width:
		* SD0CMD  P412 (J1:34)    --->    Pmod SD MOSI (J1:2)
		* SD0DAT0 P411 (J1:35)    --->    Pmod SD MISO (J1:3)
		* SD0CLK  P413 (J1:33)    --->    Pmod SD SCK  (J1:4)
		* GND                     --->    Pmod SD GND  (J1:5)
		* +3V3    VCC             --->    Pmod SD VCC  (J1:6)
		* SD0CD   P210 (J4:19)    --->    Pmod SD CD   (J1:9)
		* SD0WP   P209 (J4:20)    --->    Pmod SD WP   (J1:10)

	* 4 Bits Width: Above mentioned connections for 1 Bit Width. In addition below connections:
		* SD0DAT1 P410 (J1:36)    --->    Pmod SD DAT1 (J1:7)
		* SD0DAT2 P206 (J4:10)    --->    Pmod SD DAT2 (J1:8)
		* SD0DAT3 P205 (J4:11)    --->    Pmod SD CS   (J1:1)

* For EK-RA6M1: (SDHI 4 bits width by default)
	* 1 Bit Width:
		* SD0CMD  P412 (J2:1)     --->    Pmod SD MOSI (J1:2)
		* SD0DAT0 P411 (J2:20)    --->    Pmod SD MISO (J1:3)
		* SD0CLK  P413 (J2:3)     --->    Pmod SD SCK  (J1:4)
		* GND                     --->    Pmod SD GND  (J1:5)
		* +3V3    VCC             --->    Pmod SD VCC  (J1:6)
		* SD0CD   P210 (J4:22)    --->    Pmod SD CD   (J1:9)
		* SD0WP   P209 (J4:24)    --->    Pmod SD WP   (J1:10)

	* 4 Bits Width: Trace cut Jumper E15 and solder to E12. Above mentioned connections for 1 Bit Width. In addition below connections:
		* SD0DAT1 P410 (J4:14)    --->    Pmod SD DAT1 (J1:7)
		* SD0DAT2 P206 (J4:12)    --->    Pmod SD DAT2 (J1:8)
		* SD0DAT3 P205 (J4:10)    --->    Pmod SD CS   (J1:1)

* For EK-RA6M2: (SDHI 4 bits width by default)
	* 1 Bit Width:
		* SD0CMD  P412 (J2:1)     --->    Pmod SD MOSI (J1:2)
		* SD0DAT0 P411 (J2:20)    --->    Pmod SD MISO (J1:3)
		* SD0CLK  P413 (J2:8)     --->    Pmod SD SCK  (J1:4)
		* GND                     --->    Pmod SD GND  (J1:5)
		* +3V3    VCC             --->    Pmod SD VCC  (J1:6)
		* SD0CD   P210 (J1:28)    --->    Pmod SD CD   (J1:9)
		* SD0WP   P209 (J1:30)    --->    Pmod SD WP   (J1:10)

	* 4 Bits Width: Trace cut Jumper E15 and solder to E12. Above mentioned connections for 1 Bit Width. In addition below connections:   
        * SD0DAT1 P410 (J2:2)     --->    Pmod SD DAT1 (J1:7)
        * SD0DAT2 P206 (J1:3)     --->    Pmod SD DAT2 (J1:8)
        * SD0DAT3 P205 (J2:14)    --->    Pmod SD CS   (J1:1)

* For EK-RA6M3, EK-RA6M3G: (SDHI 4 bits width by default)
	* 1 Bit Width:
		* SD0CMD  P412 (J3:33)    --->    Pmod SD MOSI (J1:2)
		* SD0DAT0 P411 (J3:36)    --->    Pmod SD MISO (J1:3)
		* SD0CLK  P413 (J3:34)    --->    Pmod SD SCK  (J1:4)
		* GND                     --->    Pmod SD GND  (J1:5)
		* +3V3    VCC             --->    Pmod SD VCC  (J1:6)
		* SD0CD   P415 (J3:32)    --->    Pmod SD CD   (J1:9)
		* SD0WP   P414 (J3:31)    --->    Pmod SD WP   (J1:10)

	* 4 Bits Width: Above mentioned connections for 1 Bit Width. In addition below connections:
		* SD0DAT1 P410 (J3:35)    --->    Pmod SD DAT1 (J1:7)
		* SD0DAT2 P206 (J1:38)    --->    Pmod SD DAT2 (J1:8)
		* SD0DAT3 P205 (J2:4)     --->    Pmod SD CS   (J1:1)

* For EK-RA6M4: (SDHI 4 bits width by default)
	* 1 Bit Width:
		* SD0CMD  P412 (J1:34)    --->    Pmod SD MOSI (J1:2)
		* SD0DAT0 P411 (J1:35)    --->    Pmod SD MISO (J1:3)
		* SD0CLK  P413 (J1:33)    --->    Pmod SD SCK  (J1:4)
		* GND                     --->    Pmod SD GND  (J1:5)
		* +3V3    VCC             --->    Pmod SD VCC  (J1:6)
		* SD0CD   P210 (J4:19)    --->    Pmod SD CD   (J1:9)
		* SD0WP   P209 (J4:20)    --->    Pmod SD WP   (J1:10)

	* 4 Bits Width: Above mentioned connections for 1 Bit Width. In addition below connections:
		* SD0DAT1 P410 (J1:36)    --->    Pmod SD DAT1 (J1:7)
		* SD0DAT2 P206 (J4:10)    --->    Pmod SD DAT2 (J1:8)
		* SD0DAT3 P205 (J4:11)    --->    Pmod SD CS   (J1:1)

* For EK-RA6M5: (SDHI 4 bits width by default)
	* 1 Bit Width:
		* SD0CMD  P412 (J1:34)    --->    Pmod SD MOSI (J1:2)
		* SD0DAT0 P411 (J1:35)    --->    Pmod SD MISO (J1:3)
		* SD0CLK  P413 (J1:33)    --->    Pmod SD SCK  (J1:4)
		* GND                     --->    Pmod SD GND  (J1:5)
		* +3V3    VCC             --->    Pmod SD VCC  (J1:6)
		* SD0CD   P210 (J2:17)    --->    Pmod SD CD   (J1:9)
		* SD0WP   P209 (J2:18)    --->    Pmod SD WP   (J1:10)

	* 4 Bits Width: Above mentioned connections for 1 Bit Width. In addition below connections:
		* SD0DAT1 P410 (J1:36)    --->    Pmod SD DAT1 (J1:7)
		* SD0DAT2 P206 (J2:4)     --->    Pmod SD DAT2 (J1:8)
		* SD0DAT3 P205 (J2:5)     --->    Pmod SD CS   (J1:1)

* For FPB-RA6E1: (SDHI 4 bits width by default)
	* 1 Bit Width:
		* SD0CMD  P412 (J3:20)    --->    Pmod SD MOSI (J1:2)
		* SD0DAT0 P411 (J3:21)    --->    Pmod SD MISO (J1:3)
		* SD0CLK  P413 (J3:19)    --->    Pmod SD SCK  (J1:4)
		* GND                     --->    Pmod SD GND  (J1:5)
		* +3V3    VCC             --->    Pmod SD VCC  (J1:6)
		* SD0CD   P210 (J3:35)    --->    Pmod SD CD   (J1:9)
		* SD0WP   P209 (J3:36)    --->    Pmod SD WP   (J1:10)

	* 4 Bits Width: Above mentioned connections for 1 Bit Width. In addition below connections:
		* SD0DAT1 P410 (J3:22)    --->    Pmod SD DAT1 (J1:7)
		* SD0DAT2 P206 (J3:31)    --->    Pmod SD DAT2 (J1:8)
		* SD0DAT3 P205 (J3:32)    --->    Pmod SD CS   (J1:1)

* For EK-RA8D1: The user must turn OFF SW1-3, SW1-5, SW1-8 on board to use SDHI channel 1 (SDHI 4 bits width by default).
	* 1 Bit Width:
		* SD1CMD  P401 (J51:7)    --->    Pmod SD MOSI (J1:2)
		* SD1DAT0 P402 (J52:15)   --->    Pmod SD MISO (J1:3)
		* SD1CLK  P400 (J51:10)   --->    Pmod SD SCK  (J1:4)
		* GND                     --->    Pmod SD GND  (J1:5)
		* +3V3    VCC             --->    Pmod SD VCC  (J1:6)
		* SD1CD   P406 (J51:5)    --->    Pmod SD CD   (J1:9)
		* SD1WP   P700 (J51:6)    --->    Pmod SD WP   (J1:10)

	* 4 Bits Width: Above mentioned connections for 1 bit width. In addition below connections:
		* SD1DAT1 P403 (J51:9)    --->    Pmod SD DAT1 (J1:7)
		* SD1DAT2 P404 (J57:1)    --->    Pmod SD DAT2 (J1:8)
		* SD1DAT3 P405 (J51:8)    --->    Pmod SD CS   (J1:1)

* For EK-RA8M1: J61 on board must be removed (SDHI 4 bits width by default).
	* 1 Bit Width:
		* SD0CMD  P307 (J54:5)    --->    Pmod SD MOSI (J1:2)
		* SD0DAT0 P304 (J54:9)    --->    Pmod SD MISO (J1:3)
		* SD0CLK  P308 (J54:4)    --->    Pmod SD SCK  (J1:4)
		* GND                     --->    Pmod SD GND  (J1:5)
		* +3V3    VCC             --->    Pmod SD VCC  (J1:6)
		* SD0CD   P306 (J54:7)    --->    Pmod SD CD   (J1:9)
		* SD0WP   P305 (J54:8)    --->    Pmod SD WP   (J1:10)

	* 4 Bits Width: Above mentioned connections for 1 bit width. In addition below connections:
		* SD0DAT1 P303 (J54:6)    --->    Pmod SD DAT1 (J1:7)
		* SD0DAT2 P302 (J54:14)   --->    Pmod SD DAT2 (J1:8)
		* SD0DAT3 P301 (J54:12)   --->    Pmod SD CS   (J1:1)

* For EK-RA8P1: (SDHI 4 bits width by default)
	* Note: The user must turn OFF SW4-5 to use P400 and P401 for SDHI channel 1.
	* 1 Bit Width:
		* SD1CMD  P401 (J17:5)    --->    Pmod SD MOSI (J1:2)
		* SD1DAT0 P402 (J17:14)   --->    Pmod SD MISO (J1:3)
		* SD1CLK  P400 (J17:6)    --->    Pmod SD SCK  (J1:4)
		* GND                     --->    Pmod SD GND  (J1:5)
		* +3V3    VCC             --->    Pmod SD VCC  (J1:6)
		* SD1CD   P406 (J41:1)    --->    Pmod SD CD   (J1:9)
		* SD1WP   P700 (J3:9)     --->    Pmod SD WP   (J1:10)

	* 4 Bits Width: Above mentioned connections for 1 bit width. In addition below connections:
		* SD1DAT1 P403 (J17:7)    --->    Pmod SD DAT1 (J1:7)
		* SD1DAT2 P404 (J17:10)   --->    Pmod SD DAT2 (J1:8)
		* SD1DAT3 P811 (J3:21)    --->    Pmod SD CS   (J1:1)

* For MCK-RA8T2
    * Connect MicroSD card to MicroSD socket (CN17).

* For EK-RA8M2: 
    * The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality (SDHI 4 bits width by default).
	* 1 Bit Width:
		* SD1CMD  P202 (J3:29)	--->	Pmod SD MOSI (J1:2)
		* SD1DAT0 P313 (J3:30) 	---> 	Pmod SD MISO (J1:3)
		* SD1CLK  P203 (J3:31) 	---> 	Pmod SD SCK  (J1:4)
		* GND 	     (J3:39)  	---> 	Pmod SD GND  (J1:5)
		* +3V3    VCC  (J3:1)	---> 	Pmod SD VCC  (J1:6)
		* SD1CD   P205 (J3:35) 	---> 	Pmod SD CD   (J1:9)
		* SD1WP   P204 (J3:33) 	---> 	Pmod SD WP   (J1:10)

	* 4 Bits Width: Above mentioned connections for 1 bit width. In addition below connections:
		* SD1DAT1 P314 (J3:27)  ---> 	Pmod SD DAT1 (J1:7)
		* SD1DAT2 P810 (J3:13) 	---> 	Pmod SD DAT2 (J1:8)
		* SD1DAT3 P811 (J3:15) 	---> 	Pmod SD CS   (J1:1)

* For EK-RA8D2: The user must turn OFF SW4-5, SW4-6 on board to use SDHI channel 1 (SDHI 4 bits width by default).
	* 1 Bit Width:
		* SD1CMD  P401 (J17:5)    --->   Pmod SD MOSI (J1:2)
		* SD1DAT0 P402 (J17:14)   --->   Pmod SD MISO (J1:3)
		* SD1CLK  P400 (J17:6)    --->   Pmod SD SCK  (J1:4)
		* GND          (J17:19)   --->   Pmod SD GND  (J1:5)
		* +3V3    VCC  (J17:1)    --->   Pmod SD VCC  (J1:6)
		* SD1CD   P406 (J41:1)    --->   Pmod SD CD   (J1:9)
		* SD1WP   P700 (J3:9)     --->   Pmod SD WP   (J1:10)

	* 4 Bit Width: Above mentioned connections for 1 bit width. In addition below connections:
		* SD1DAT1 P403 (J17:7)    --->   Pmod SD DAT1 (J1:7)
		* SD1DAT2 P404 (J17:10)   --->   Pmod SD DAT2 (J1:8)
		* SD1DAT3 P811 (J3:21)    --->   Pmod SD CS   (J1:1)

* For EK-RA8P1 V2:
	* The user must set the configuration switches (SW6) as below to use the on-board debug functionality.  
		| SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |
		|-------|-------|-------|-------|-------|-------|-------|-------|-------|--------|
		|  OFF  |  OFF  |  OFF  |  OFF  |  ON   |  OFF  |  ON   |  ON   |  ON   |   ON   |

	* The user must open E9, E17 to use PD05, PD04 for SDHI channel 0 (SDHI 4 bits width by default).
	* 1 Bit Width:
		* SD0CMD  PD04 (J17:7)	--->	Pmod SD MOSI (J1:2)
		* SD0DAT0 P304 (J6:13) 	---> 	Pmod SD MISO (J1:3)
		* SD0CLK  PD05 (J17:19) ---> 	Pmod SD SCK  (J1:4)
		* GND 	       (J2:27)	---> 	Pmod SD GND  (J1:5)
		* +3V3    VCC  (J2:1)	---> 	Pmod SD VCC  (J1:6)
		* SD0CD   P503 (J37:13) ---> 	Pmod SD CD   (J1:9)
		* SD0WP   PD06 (J2:2) 	---> 	Pmod SD WP   (J1:10)

	* 4 Bits Width: Above mentioned connections for 1 Bit Width. In addition below connections:
		* SD0DAT1 P302 (J14:25)  	---> 	Pmod SD DAT1 (J1:7)
		* SD0DAT2 PD01 (J2:22) 	    ---> 	Pmod SD DAT2 (J1:8)
		* SD0DAT3 P300 (J37:26) 	---> 	Pmod SD CS   (J1:1)

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
- [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
- [FSP Known Issues](https://github.com/renesas/fsp/issues)

# Project Notes #

## System Level Block Diagram ##
 High level block diagram of the system is as shown below:
 
![FileX_exFAT](images/FileX_exFAT_hld.png "High Level Block Diagram")

## FSP Modules Used ##
List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage | Searchable Keyword |
|-------------|-----------------------------------------------|-----------------------------------------------|
| Azure RTOS FileX on Block Media | Azure RTOS FileX on Block Media is used to configure the FileX system and media properties. | FileX |
| SD/MMC | SD/MMC is used to communicate directly with the SD card. | r_sdhi |

## Module Configuration Notes ##
This section describes FSP configuration properties that are important or different from those selected by default.

**Note: The configuration shown in this document is based on the original target board (e.g., EK-RA8P1). Some settings may differ on other supported boards due to hardware differences.**

**Configuration Properties for using Azure RTOS FileX on Block Media**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
|-----------------------------------------|-------------------|----------------|------------|
| configuration.xml > Stacks > Threads > FileX Thread > g_fx_media Azure RTOS FileX on Block Media > Properties > Settings > Property > Common > Extra Features > Enable exFAT | Disabled (default) | Enabled | Enables exFAT format support in FileX. |
| configuration.xml > Stacks > Threads > FileX Thread > g_fx_media Azure RTOS FileX on Block Media > Properties > Settings > Property > Module g_fx_media Azure RTOS FileX on Block Media > Volume Name | Volume 1 | RA SDMMC | Set the volume label for the media. |
| configuration.xml > Stacks > Threads > FileX Thread > g_fx_media Azure RTOS FileX on Block Media > Properties > Settings > Property > Module g_fx_media Azure RTOS FileX on Block Media > Number of FATs | 1 | 1 | Set the number of FATs in the media to 1. |
| configuration.xml > Stacks > Threads > FileX Thread > g_fx_media Azure RTOS FileX on Block Media > Properties > Settings > Property > Module g_fx_media Azure RTOS FileX on Block Media > Directory Entries | 256 | 256 | Set the number of directory entries in the root directory. |
| configuration.xml > Stacks > Threads > FileX Thread > g_fx_media Azure RTOS FileX on Block Media > Properties > Settings > Property > Module g_fx_media Azure RTOS FileX on Block Media > Hidden Sectors | 0 | 0 | Set the number of sectors hidden. |
| configuration.xml > Stacks > Threads > FileX Thread > g_fx_media Azure RTOS FileX on Block Media > Properties > Settings > Property > Module g_fx_media Azure RTOS FileX on Block Media > Total Sectors | 65536 | 3751936 | Set the total number of sectors in the media. |
| configuration.xml > Stacks > Threads > FileX Thread > g_fx_media Azure RTOS FileX on Block Media > Properties > Settings > Property > Module g_fx_media Azure RTOS FileX on Block Media > Bytes per Sector | 512 | 512 | Set the number of bytes per sector. |
| configuration.xml > Stacks > Threads > FileX Thread > g_fx_media Azure RTOS FileX on Block Media > Properties > Settings > Property > Module g_fx_media Azure RTOS FileX on Block Media > Sectors per Cluster | 1 | 64 | Set the number of sectors in each cluster. |
| configuration.xml > Stacks > Threads > FileX Thread > g_fx_media Azure RTOS FileX on Block Media > Properties > Settings > Property > Module g_fx_media Azure RTOS FileX on Block Media > Boundary Unit (exFAT only) | 128 | 128 | Set the physical data area alignment size, in number of sectors. |
| configuration.xml > Stacks > Threads > FileX Thread > g_fx_media Azure RTOS FileX on Block Media > Properties > Settings > Property > Module g_fx_media Azure RTOS FileX on Block Media > Working media memory size | 512 | 512 | Set the memory allocated for the file system. |

**Configuration Properties for using SD/MMC**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
|-----------------------------------------|-------------------|----------------|------------|
| configuration.xml > Stacks > Threads > FileX Thread > FileX Thread Stacks > g_sdmmc SD/MMC (r_sdhi) > Properties > Settings > Property > Module g_sdmmc SD/MMC (r_sdhi) > Channel | 0 | 1 | Select SD/MMC channel 1. |
| configuration.xml > Stacks > Threads > FileX Thread > FileX Thread Stacks > g_sdmmc SD/MMC (r_sdhi) > Properties > Settings > Property > Module g_sdmmc SD/MMC (r_sdhi) > Bus Width | 4 Bits | 4 Bits | Select 4 bits bus width. |
| configuration.xml > Stacks > Threads > FileX Thread > FileX Thread Stacks > g_sdmmc SD/MMC (r_sdhi) > Properties > Settings > Property > Module g_sdmmc SD/MMC (r_sdhi) > Card Detection | CD Pin | CD Pin | Select card detection using the CD pin. |
| configuration.xml > Stacks > Threads > FileX Thread > FileX Thread Stacks > g_sdmmc SD/MMC (r_sdhi) > Properties > Settings > Property > Module g_sdmmc SD/MMC (r_sdhi) > Write Protection | WP Pin | WP Pin | Select use the write protect pin. |
| configuration.xml > Stacks > Threads > FileX Thread > FileX Thread Stacks > g_sdmmc SD/MMC (r_sdhi) > Properties > Settings > Property > Module g_sdmmc SD/MMC (r_sdhi) > Access Interrupt Priority | Priority 12 | Priority 12 | Select the access interrupt priority. |
| configuration.xml > Stacks > Threads > FileX Thread > FileX Thread Stacks > g_sdmmc SD/MMC (r_sdhi) > Properties > Settings > Property > Module g_sdmmc SD/MMC (r_sdhi) > Card Interrupt Priority | Disabled | Priority 12 | Select the card interrupt priority. |

## API Usage ##
The table below lists the FSP provided API used at the application layer by this example project.

| API Name    | Usage                                                                          |
|-------------|--------------------------------------------------------------------------------|
| tx_event_flags_set | This API is used to set or clear event flags in an event flags group, depending upon the specified set option. |
| tx_event_flags_get | This API is used to retrieve event flags from the specified event flags group. |
| tx_thread_sleep | This API is used to cause the calling thread to suspend for the specified number of timer ticks. |
| fx_system_initialize | This API is used to initialize all the major FileX data structures. |
| fx_system_date_set | This API is used to set the system date as specified. |
| fx_system_time_set | This API is used to set the system time as specified. |
| fx_system_date_get | This API is used to retrieve the current system date. |
| fx_system_time_get | This API is used to retrieve the current system time. |
| fx_media_open | This API is used to open media for file access using the supplied I/O driver. |
| fx_media_extended_space_available | This API is used to retrieve the number of bytes available in the media. It is designed for exFAT. |
| fx_media_exFAT_format | This API is used to format the supplied media in an exFAT-compatible manner based on the supplied parameters. |
| fx_media_volume_get | This API is used to retrieve the volume name of the previously opened media. |
| fx_media_flush | This API is used to flush all cached sectors and directory entries of any modified files to the physical media. |
| fx_media_close | This API is used to close the specified media. |
| fx_directory_create | This API is used to create a subdirectory in the current default directory or in the path supplied in the directory name. |
| fx_directory_first_full_entry_find | This API is used to retrieve the first entry name in the default directory with full information. |
| fx_directory_next_full_entry_find | This API is used to retrieve the next entry name in the default directory with full information. |
| fx_directory_delete | This API is used to delete the specified directory. |
| fx_directory_information_get | This API is used to get a directory's entry information. |
| fx_file_create | This API is used to create the specified file in the default directory or in the directory path supplied with the file name. |
| fx_file_open | This API is used to open the specified file for either reading or writing. |
| fx_file_extended_truncate | This API is used to truncate the size of the file to the specified size. It is designed for exFAT. |
| fx_file_write | This API is used to write bytes from the specified buffer, starting at the file's current position. |
| fx_file_date_time_set | This API is used to set the date and time of the specified file. |
| fx_file_extended_seek | This API is used to position the internal file read/write pointer at the specified byte offset. It is designed for exFAT. |
| fx_file_read | This API is used to read bytes from the file and store them in the supplied buffer. |
| fx_file_delete | This API is used to delete the specified file. |
| fx_file_close | This API is used to close the specified file. |
| RM_FILEX_BLOCK_MEDIA_Open | This API is used to initialize callbacks and configure the FileX Block Media interface. |
| RM_FILEX_BLOCK_MEDIA_BlockDriver | This API is used to access block media device functions such as open, close, read, write, and control. |
| RM_BLOCK_MEDIA_SDMMC_InfoGet | This API is used to retrieve SD/MMC module information. |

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
5. After the main menu is displayed on the terminal application, the user selects options to perform file system management as desired.
    * In MAIN MENU:
        * Type '1' and enter to go to MEDIA MENU.
        * Type '2' and enter to go to DIRECTORY MENU.
        * Type '3' and enter to go to FILE MENU.

    * In MAIN MENU > MEDIA MENU:
        * Type '1' and enter to open the media.
        * Type '2' and enter to get media properties.
        * Type '3' and enter to format the media in exFAT format.
        * Type '4' and enter to close the media.
        * Type '5' and enter to go back MAIN MENU.

	* In MAIN MENU > DIRECTORY MENU:
		* Type '1' and enter to create a new directory.
		* Type '2' and enter to get root directory properties.
		* Type '3' and enter to delete a directory.
		* Type '4' and enter to go back MAIN MENU.

	* In MAIN MENU > FILE MENU:
		* Type '1' and enter to create an empty file.
		* Type '2' and enter to write more than 4 GB of fixed content into a file.
		* Type '3' and enter to read the first 1 KB of content in a file.
		* Type '4' and enter to delete a file.
		* Type '5' and enter to go back MAIN MENU.

### The images below showcase the output on the Serial Terminal application (Tera Term) ###
The EP information:

![Filex_exFAT_ep_info](images/ep_info.png "EP Information")

Media Operation:

![Filex_exFAT_media_open](images/media_open.png "Media Open")
![Filex_exFAT_media_get_property](images/media_get_property.png "Media Get Property")
![Filex_exFAT_media_format](images/media_format.png "Media Format")
![Filex_exFAT_media_close](images/media_close.png "Media Close")

Directory Operation:

![Filex_exFAT_directory_create](images/directory_create.png "Directory Create")
![Filex_exFAT_directory_get_property](images/directory_get_property.png "Directory Get Property")
![Filex_exFAT_directory_delete](images/directory_delete.png "Directory Delete")

File Operation:

![Filex_exFAT_file_create](images/file_create.png "File Create")
![Filex_exFAT_file_write](images/file_write.png "File Write")
![Filex_exFAT_file_read](images/file_read.png "File Read")
![Filex_exFAT_file_delete](images/file_delete.png "File Delete")

## Special Topics ## 
* Connect Pmod SD to the RA board: Using short wiring connections (Should be shorter than 10cm).  
* Regarding the power supply pin: By default, users can use Pmod SD GND (J1:5) and Pmod SD VCC (J1:6) as shown in [Hardware Connections](#hardware-connections), or alternatively, Pmod SD GND (J1:11) and Pmod SD VCC (J1:12).  
* SD/MicroSD card must be in exFAT format before verifying the EP.
* In case the SD/MicroSD card is not in exFAT format, the user can format the SD/MicroSD card in exFAT format using this EP using the following procedure: Open Media -> Format Media -> Close Media -> Open Media.
* The Media must be opened before performing any other operations.
* The EP will write more than 4 GB of fixed data to the file. It takes few minutes to create a larger file. Please validate the file size and contents on the PC.
