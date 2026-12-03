# Introduction #
The example project demonstrates the basic functionality of NetX Duo FTP Server with an Ethernet driver on Renesas RA MCUs based on Renesas FSP using Azure RTOS. After the FTP Server is created, the user can communicate with it from an FTP Client machine. On successful completion of each operation, the success status is displayed on the terminal. Error and info messages will be printed on the terminal.

NetX Duo FTP Server is compliant with [RFC1579](https://datatracker.ietf.org/doc/html/rfc1579), [RFC959](https://datatracker.ietf.org/doc/html/rfc959), and related RFCs.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects for specifics of the operation.

## Required Resources ##
To build and run the FTP Server example project, the following resources are needed.

### Software ###
  * Renesas Flexible Software Package (FSP): Version 6.7.0
  * e2 studio: Version 2026-10.1
  * Terminal Console Application: Tera Term or a similar application
  * LLVM Embedded Toolchain for ARM: Version 22.1.0

### Hardware ###
* Supported RA boards: EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA8M1, EK-RA8D1, EK-RA8D2, EK-RA8M2, EK-RA8P1, EK-RA8T2.
  * 1 x Renesas RA board.
  * 1 x USB cable for programming and debugging (USB cable type varies by board model).
  * 2 x Ethernet/LAN cables (Ethernet cable CAT5/6).
  * 1 x Ethernet switch.
  * 1 x Linux machine, Raspberry Pi, or Windows PC to run as FTP Client.

### Hardware Connections ###
* For EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA8M1, EK-RA8D1:
  * Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and debugging.
  * Connect Ethernet port of the RA board to Ethernet switch/router via a LAN cable.
  * Connect Ethernet port of the Linux machine/Raspberry Pi/Windows PC to Ethernet switch/router via a LAN cable.
  * For EK-RA8M1, the user must remove jumper J61 to enable Ethernet B.

* For EK-RA8D1, the user must set the configuration switches (SW1) as below to avoid potential failures:
  * CAUTION: Do not enable SW1-4 and SW1-5 together.

    | SW1-1 PMOD1 | SW1-2 TRACE | SW1-3 CAMERA | SW1-4 ETHA | SW1-5 ETHB | SW1-6 GLCD | SW1-7 SDRAM | SW1-8 I3C |
    |-------------|-------------|--------------|------------|------------|------------|-------------|-----------|
    |     OFF     |     OFF     |      OFF     |     OFF    |     ON     |     OFF    |     OFF     |    OFF    |

* For EK-RA8P1, EK-RA8D2, EK-RA8M2:
  * Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and debugging.
  * Connect Ethernet port (J15) of the RA board to Ethernet switch/router via a LAN cable.
  * Connect Ethernet port of the Linux machine/Raspberry Pi/Windows PC to Ethernet switch/router via a LAN cable.

* For EK-RA8P1, the user must set the configuration switches (SW4) as below to avoid potential failures:

    | SW4-1 PMOD1_SEL0 | SW4-2 PMOD1_SEL1 | SW4-3 OSPI | SW4-4 ARDUINO | SW4-5 I3C | SW4-6 MIPI | SW4-7 USBFS_ROLE | SW4-8 USBHS_ROLE |
    |------------------|------------------|------------|---------------|-----------|------------|------------------|------------------|
    |        OFF       |        OFF       |     OFF    |      OFF      |    OFF    |     OFF    |        OFF       |        OFF       |

* For EK-RA8D2, the user must set the configuration switches (SW4) as below to avoid potential failures:

    | SW4-1 PMOD1 | SW4-2 PMOD1 | SW4-3 Octo-SPI | SW4-4 Arduino/mikroBUS | SW4-5 I3C | SW4-6 MIPI | SW4-7 USBFS | SW4-8 USBHS |
    |-------------|-------------|----------------|------------------------|-----------|------------|-------------|-------------|
    |     OFF     |     OFF     |      OFF       |          OFF           |    OFF    |    OFF     |     OFF     |     OFF     |

* For EK-RA8M2:
  * The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.

* For EK-RA8T2:
  * Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and debugging.
  * Connect Ethernet port 0 (J15) of the RA board to Ethernet switch/router via a LAN cable.
  * Connect Ethernet port of the Linux machine/Raspberry Pi/Windows PC to Ethernet switch/router via a LAN cable.
  * The user must set the configuration switches (SW6 and SW4) as below to use the on-board debug functionality and enable Ethernet 0:

    | SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |
    |-------|-------|-------|-------|-------|-------|-------|-------|-------|--------|
    |  OFF  |  OFF  |  OFF  |  OFF  |  ON   |  OFF  |  ON   |  ON   |  ON   |   ON   |

    | SW4-1 PMOD1 | SW4-2 PMOD1 | SW4-3 CAN0 | SW4-4 CAN1 | SW4-5 PMIC | SW4-6 ETH0 | SW4-7 USBFS | SW4-8 RS485 |
    |-------------|-------------|------------|------------|------------|------------|-------------|-------------|
    |     OFF     |     OFF     |     OFF    |     OFF    |     OFF    |     OFF    |     OFF     |     OFF     |

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
- [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
- [FSP Known Issues](https://github.com/renesas/fsp/issues)

# Project Notes #

## System Level Block Diagram ##
![ftp_server](images/ftp_server.jpg "FTP Server Block Diagram")

## FSP Modules Used ##
List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage  | Searchable Keyword (using New Stack > Search) |
|-------------|-----------------------------------------------|-----------------------------------------------|
| NetX Duo FTP Server | FTP Server module is used to provide data transfer with a valid FTP Client machine. | FTP |

## Module Configuration Notes ##
This section describes FSP Configurator properties that are important or different from those selected by default.  
**Note: The configuration shown in this document is based on the original target board (e.g., EK-RA8P1). Some settings may differ on other supported boards due to hardware differences.**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > BSP > Properties > Settings > Property > RA Common > Main stack size (bytes) | 0x400 | 0x1000 | Main program thread stack is configured to store the local variables of different functions in the code. |
| configuration.xml > BSP > Properties > Settings > Property > RA Common > Heap size (bytes) | 0 | 0x1000 | Heap size is required for standard library functions to be used as per FSP requirements. |
| configuration.xml > Stacks > Threads > Terminal Thread > Properties > Settings > Property > Thread > Priority | 1 | 3 | Terminal thread priority is lowered to allow the FTP Server and IP threads to process incoming packets at the fastest rate possible. |
| configuration.xml > Stacks > Threads > ftp_server_thread > Properties > Settings > Property > Thread > Priority | 1 | 2 | Priority of the Application threads generally given lower priority compared to system services threads. |
| configuration.xml > Stacks > Threads > ftp_server_thread > Properties > Settings > Property > Thread > Stack size | 1024 | 2048 | Updated to handle its worst-case function call nesting and local variable usage. |
| configuration.xml > Stacks > Threads > ftp_server_thread > g_fx_media0 Azure RTOS FileX on Block Media > Properties > Settings > Property > Module g_fx_media0 Azure RTOS FileX on Block Media > Total Sectors | 65536 | 32 | Number of total sectors is updated as per on-board OSPI flash IC. |
| configuration.xml > Stacks > Threads > ftp_server_thread > g_fx_media0 Azure RTOS FileX on Block Media > Properties > Settings > Property > Module g_fx_media0 Azure RTOS FileX on Block Media > Bytes per Sector | 512 | 4096 | Number of total bytes in a sector is updated as per on-board OSPI flash IC. |
| configuration.xml > Stacks > Threads > ftp_server_thread > g_fx_media0 Azure RTOS FileX on Block Media > Properties > Settings > Property > Module g_fx_media0 Azure RTOS FileX on Block Media > Working media memory size | 512 | 4096 | Working media memory must be greater or equal to the size of one sector. |

## API Usage ##

The table below lists the NetX Duo FTP Server API used at the application layer by this example project.

| API Name    | Usage                                                                          |
|-------------|--------------------------------------------------------------------------------|
| nx_ftp_server_start | This API is used to start FTP Server. |
| nxd_ftp_server_create | This API is used to create FTP Server. |

## Verifying Operation ##
* Import the example project, before building the project:
  * Make sure [Hardware Connections](#hardware-connections) are completed.
  * Confirm that the IP address of Client machine (e.g., Windows PC, Linux machine) on the same network environment similar to the RA board network environment. If the user need to update the IP address for project, please refer to [1. Update IP address for project](#1-update-ip-address-for-project).
  * For board using OSPI Flash Memory, please erase it before run the EP. please refer to [2. Example project note](#2-example-project-note) to more detail about boards use OSPI Flash Memory.

* Generate, build and download the example project (See Starting Development section of FSP User Manual).

* To view output logs on a serial terminal application (e.g., Tera Term), configure the settings as follows:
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

* The serial terminal after FTP Server is created and ready for connect is shown in the image below.

![ftp_server_terminal_log](images/ftp_server_terminal_log.jpg "FTP Server Terminal Log")

* After server ready:
    * The user can use command prompt (on Windows PC) or Terminal (On Linux machine/Raspberry Pi) and use FTP utility for FTP Client operations. (FTP utility is platform independent and available by default on both platforms).
    * Also, the user can input file name to the terminal to view file data content.
* **Note:** There is no authentication. Just press Enter for both Username and password required by FTP utility.
* Sample usage of is use FTP utility for FTP Client operations on Linux (Raspberry Pi) with FTP Server IP address is `10.231.8.119` shown in the image below:

![ftp_client](images/ftp_client_linux.jpg "ftp_client")

* Sample usage of is use FTP utility for FTP Client operations on Window (Window PC) with FTP Server IP address is `192.168.24.19` shown in the image below:

![ftp_client](images/ftp_client_window.jpg "ftp_client")

* The serial terminal after the Client logs in to the FTP Server host by the board is shown in the image below:

![ftp_server](images/ftp_server_login.jpg "FTP Server Login")

* The serial terminal after the Client sends, receives file, and logs out is shown in the image below:

![ftp_server](images/ftp_server_send_recv_logout.jpg "FTP Server Send, Receive and Logout")

* The serial terminal after input the file name to view the file contents the image below:

![ftp_server](images/ftp_server_file_print.jpg "FTP Server File Content Print")

## Special Topics ##
### 1. Update IP address for project ###
* Assuming all necessary hardware connections are done, the user should connect their FTP Client machine (e.g., Windows PC, Linux machine) to the same network as the RA board.
* The user needs to update the IP address of the RA board as per their network environment:
  * Run `ipconfig` on a Windows PC (or `ip addr` and `ip route` on Linux) and note the network settings:

    ![ipconfig](images/ftp_server_ipconfig.jpg "ftp_server_ipconfig")

  * In the RA configuration tool, update the "g_ip0 Azure RTOS NetX Duo IP Instance" stack:
    * IPv4 Address: An unused address in the same network as `ipconfig` (ex: `192.168.1.x`)
    * Subnet Mask: Same as `ipconfig`
    * Default Gateway Address: Same as `ipconfig`

    ![g_ip0 settings](images/ftp_server_update_ip.jpg "ftp_server_update_ip")

### 2. Example project notes ###
* For board using OSPI Flash Memory (EK-RA8D1, EK-RA8M1, EK-RA8P1, EK-RA8D2, EK-RA8M2, EK-RA8T2):
  * Please erase OSPI Flash Memory once before running the EP for the first time, to avoid error 0xB (FX_ALREADY_CREATED) when the flash already contains data in the area used by the EP self-test file (e.g., data left by a previous project).
  * After that, erasing is not needed again. The files uploaded to the FTP Server are kept in the OSPI Flash Memory after a reset.
  * The user can use J-Flash Lite to erase OSPI Flash memory.
* To check a file after it is sent or created, input the file name to the terminal to view the data content of the file. The EP prints the first 40 bytes of the file. If the file name is wrong, the files in the directory are printed.
* The FTP port (port 20 and port 21) might be blocked by Firewall, please check and allow these ports in the Firewall configuration.
* Client needs to be in active mode and the transfer mode needs to be configured as binary.
* The project is expected that user should use necessary network set up and user need to run FTP Client by passing FTP Server IP address which is set in configurator property of g_ip0 Azure RTOS NetX Duo IP Instance -> IPv4 Address as per their network environment.
  * FTP Server IP: if it's a home/close network user can use 192.168.0.x where x represent any available IP address on network.
  * FTP Client: For FTP Client use PC command prompt with default FTP utility(available in both windows and Linux) which will act as FTP Client and the PC should be running in the same network environment.
* For establishing connection with FTP Server using FTP Client, user should wait for message "FTP Server started and ready to use!" on the terminal.
* On RA MCUs with TrustZone, IDAU boundaries are programmed by this project due to the use of Ethernet and EDMAC peripherals. Consequently, it is necessary to connect the serial programming interface to meet this requirement.
