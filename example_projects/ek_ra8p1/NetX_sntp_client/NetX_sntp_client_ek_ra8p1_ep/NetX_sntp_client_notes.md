# Introduction #
The example project demonstrates the basic functionality of the NetX Duo SNTP client with an Ethernet driver on Renesas RA MCUs based on Renesas FSP using Azure RTOS. The MCU internal RTC is used for the system time and the DHCP client obtains an IP address from a DHCP server. The SNTP client resolves the SNTP server IP address through the DNS client and requests the server to provide network time updates. On receiving a network time, the MCU internal RTC time is read and compared with it. The RTC time is updated if there is any difference. Status information and error messages are displayed on the terminal.

The SNTP client uses the UDP protocol to perform time synchronization in a simple, stateless manner. When a response is received, the client verifies that it contains a valid time update by applying a series of “sanity checks” as recommended in [RFC 4330](https://datatracker.ietf.org/doc/html/rfc4330).

The NetX Duo SNTP Client is compliant with [RFC1769](https://www.rfc-editor.org/rfc/rfc1769.html) and related RFCs.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects.

## Required Resources ##
To build and run the NetX SNTP client example project, the following resources are needed.

### Software ###
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e2 studio: Version 2026-10.1
* Terminal Console Application: Tera Term or a similar application
* LLVM Embedded Toolchain for ARM: Version 22.1.0

Refer to the software required section in [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for more information.

### Hardware ###
* Supported RA boards: EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA8M1, EK-RA8D1, MCK-RA8T1, EK-RA8M2, EK-RA8P1, EK-RA8D2, MCK-RA8T2, EK-RA8P1 V2.
    * 1 x Renesas RA board.
    * 1 x USB cable for programming and debugging (USB cable type varies by board model).
    * 1 x Ethernet/LAN cable (Ethernet cable CAT5/6).
    * 1 x Ethernet switch/router.

### Hardware Connections ###
* Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and debugging.

* For EK-RA6M3, EK-RA6M4, EK-RA6M5:
    * Connect the Ethernet port on the RA board to an Ethernet switch/router using an Ethernet/LAN cable.

* For EK-RA8M1:
    * Connect the Ethernet port on the RA board to an Ethernet switch/router using an Ethernet/LAN cable.
    * Remove jumper J61 to enable Ethernet B.

* For EK-RA8D1:
    * Connect the Ethernet port on the RA board to an Ethernet switch/router using an Ethernet/LAN cable.
    * Set the configuration switches (SW1) as below to avoid potential failures:
        * CAUTION: Do not enable SW1-4 and SW1-5 together.

        | SW1-1 PMOD1 | SW1-2 TRACE | SW1-3 CAMERA | SW1-4 ETHA | SW1-5 ETHB | SW1-6 GLCD | SW1-7 SDRAM | SW1-8 I3C |
        |-------------|-------------|--------------|------------|------------|------------|-------------|-----------|
        | OFF | OFF | OFF | OFF | ON | OFF | OFF | OFF |

* For MCK-RA8T1, EK-RA8M2, EK-RA8P1, EK-RA8D2:
    * Note: For EK-RA8M2, the user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.
    * Connect the Ethernet port on the RA board to an Ethernet switch/router using an Ethernet/LAN cable.

* For MCK-RA8T2:
    * Connect the Ethernet port 0 (CN14) on the RA board to an Ethernet switch/router using an Ethernet/LAN cable.

* For EK-RA8P1 V2:
    * The user must set the configuration switches (SW6) as below to use the on-board debug functionality.

        | SW6-1 | SW6-2 | SW6-3 | SW6-4 | SW6-5 | SW6-6 | SW6-7 | SW6-8 | SW6-9 | SW6-10 |
        |-------|-------|-------|-------|-------|-------|-------|-------|-------|--------|
        | OFF | OFF | OFF | OFF | ON | OFF | ON | ON | ON | ON |

    * Connect the Ethernet port on the RA board to an Ethernet switch/router using an Ethernet/LAN cable.

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/).
* [FSP Known Issues](https://github.com/renesas/fsp/issues).

# Project Notes #
## System Level Block Diagram ##
![sntp_client_hld](images/sntp_client_hld.jpg "SNTP Client Block Diagram")

## FSP Modules Used ##
List of all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage  | Searchable Keyword (using New Stack > Search) |
|-------------|-----------------------------------------------|-----------------------------------------------|
| NetX Duo SNTP Client | To get access of NetX SNTP Client library for establishing a client connection. | sntp |
| NetX Duo IP Instance | For IP communication the NetX IP instance needs to be used. SNTP Client uses the IPv4. | NetX Duo IP |
| NetX Duo Packet Pool | Packet Pool module is used to send and receive the data packets created over UDP network. | NetX Duo Packet Pool |
| NetX Duo Ethernet driver | Ethernet connection is required for physical connection to connect over network. | NetX Duo Ethernet Driver |
| NetX Duo DHCP IPv4 Client | DHCPv4 module is used to obtain IP address and to automate the process of configuring devices on IP networks, by using network services such as DNS, SNTP, and any communication protocol based on UDP or TCP. | dhcp |
| NetX Duo DNS Client | DNS module is used as network service to get the IP address of the Domain (Server) to which the SNTP Client is getting connected. | NetX Duo DNS Client |
| RTC | RTC module is used for keeping the local system time. And if any time difference exists between RTC clock and SNTP server clock, then RTC clock gets updated to the network clock. | rtc |

## Module Configuration Notes ##
This section describes FSP Configurator properties which are important or different from those selected by default.

**Note: The configuration shown in this document is based on the original target board (e.g., EK-RA8P1). Some settings may differ on other supported boards due to hardware differences.**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > BSP > Properties > Settings > Property > RA Common > Heap size (bytes) | 0 | 0x400 | Heap size is required for using standard library functions. |
| configuration.xml > Stacks > Threads > SNTP Client Thread > Properties > Settings > Property > Thread > Priority | 1 | 2 | SNTP Client thread priority is lowered to allow the IP thread to process incoming packets at the fastest rate possible. |
| configuration.xml > Stacks > Threads > Terminal Thread > Properties > Settings > Property > Thread > Priority | 1 | 3 | Terminal thread priority is lowered to allow the SNTP Client and IP threads to process incoming packets at the fastest rate possible. |

## API Usage ##
The table below lists the SNTP Client, DHCP Client, DNS Client and RTC APIs used at the application layer by this example project.

| API Name    | Usage                                                                          |
|-------------|--------------------------------------------------------------------------------|
| nx_sntp_client_create | This API is used to create an SNTP Client. |
| nx_sntp_client_set_time_update_notify | This API is used to set the SNTP update callback. |
| nx_sntp_client_initialize_unicast | This API is used to set up the SNTP Client to run in unicast mode. |
| nx_sntp_client_initialize_broadcast | This API is used to set up the SNTP Client to run in broadcast mode. |
| nx_sntp_client_set_local_time | This API is used to set the SNTP Client local time. |
| nx_sntp_client_run_unicast | This API is used to run the Client in unicast mode. |
| nx_sntp_client_run_broadcast | This API is used to run the Client in broadcast mode. |
| nx_sntp_client_receiving_updates | This API is used to indicate if Client is receiving valid updates. |
| nx_sntp_client_get_local_time_extended | This API is used to get the extended SNTP Client local time. |
| nx_sntp_client_utility_display_date_time | This API is used to convert an NTP Time to Date and Time string. |
| nx_sntp_client_stop | This API is used to stop the SNTP Client service. |
| nx_sntp_client_delete | This API is used to delete an SNTP Client. |
| nx_system_initialize | This API is used to initialize the various components and system data structures. |
| nx_packet_pool_create | This API is used to create a packet pool of the specified packet size in the memory area supplied by the user. |
| nx_ip_address_get | This API is used to retrieve IP address and its subnet mask of the primary network interface. |
| nx_ip_create | This API is used to create an IP instance with the user supplied IP address and network driver. |
| nx_arp_enable | This API is used to enable the Address Resolution Protocol (ARP) for the specified IP instance. |
| nx_udp_enable | This API is used to enable the UDP service. |
| nx_icmp_enable | This API is used to enable the Internet Control Message Protocol (ICMP) component for the specified IP instance. |
| nx_ip_status_check | This API is used to check and optionally wait for the specified status of a previously created IP instance. |
| nx_dhcp_create | This API is used to create a DHCP instance for the previously created IP instance. |
| nx_dhcp_packet_pool_set | This API is used to allow the application to create the DHCP Client packet pool. |
| nx_dhcp_start | This API is used to start DHCP processing on all interfaces enabled for DHCP. |
| nx_dhcp_user_option_retrieve | This API is used to retrieve the specified DHCP option from the DHCP options buffer on the first interface enabled for DHCP found on the DHCP Client record. |
| nx_dns_create | This API is used to create a DNS Client instance for the previously created IP instance. |
| nx_dns_packet_pool_set | This API is used to set a previously created packet pool as the DNS Client packet pool. |
| nx_dns_server_add | This API is used to add an IPv4 DNS Server to the server list. |
| nx_dns_host_by_name_get | This API is used to request IP address, from one or more DNS Servers previously specified by the application. |
| R_RTC_Open | This API is used to open and configure the RTC driver module. |
| R_RTC_Close | This API is used to close the RTC driver module. |
| R_RTC_CalendarTimeSet | This API is used to set the calendar time. |
| R_RTC_CalendarTimeGet | This API is used to get the calendar time. |

## Verifying Operation ##
1. Import, build, and debug the example project (EP).
2. Set up the hardware connections properly as mentioned in the [Hardware Connections](#hardware-connections) section.
    * **Note: A DHCP server must be available on the network to assign an IP address to the RA board running this SNTP client EP, and the network must be able to reach the NTP pool servers on the Internet.**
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

The image below shows the hardware connection setup required for running the EP:

![sntp_client_hardware_setup](images/sntp_client_hardware_connection.jpg "SNTP Client Hardware Setup")

The images below show the output on the serial terminal:

![sntp_client_ep_info](images/sntp_client_ep_info.jpg "EP Information")

![sntp_client_ep_operation](images/sntp_client_ep_operation.jpg "EP Operation")

## Special Topics ##
* The user can obtain the server time in their time zone by changing the **TIME_ZONE_OFFSET** macro value present in the **src\rtc_ep.h** file, as shown in the below image.

![sntp_client_time_zone_update](images/sntp_client_time_zone_macro_update.jpg "SNTP Client Time zone update macro")       
Refer to [timezone](https://www.epochconverter.com/timezones) to determine the appropriate **TIME_ZONE_OFFSET** macro value for the required time zone.

* To select the unicast or broadcast mode, configure the **UNICAST** macro value in the **src\sntp_client_ep.h** file as follows:
  * Set to 1 for unicast mode.
  * Set to 0 for broadcast mode.

![sntp_client_mode](images/sntp_client_mode_select.jpg "SNTP Client mode macro") 
  
**Note:**
* This EP currently works only in unicast mode. Broadcast mode is not supported because timestamp updates are not received in this mode.
* For MCK-RA8T1: This board does not have an RTC peripheral and is not supported by the current source. The Azure RTOS tick count is used for software timekeeping.

