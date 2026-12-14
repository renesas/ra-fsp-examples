# USB PAUD Bare-Metal Example on RA Boards

## Table of Contents
1. [Introduction](#introduction)
    1. [Supported Boards](#supported-boards)
2. [Required Resources](#required-resources)
    1. [Hardware Requirements](#hardware-requirements)
        1. [Required Boards](#required-boards)
        2. [Additional Hardware](#additional-hardware)
        3. [Hardware Connections](#hardware-connections)
    2. [Hardware Configuration](#hardware-configuration)
    3. [Software Requirements](#software-requirements)
3. [Verifying Application](#verifying-application)
    1. [Execution Output](#execution-output)
4. [Project Notes](#project-notes)
    1. [System-Level Block Diagram](#system-level-block-diagram)
    2. [FSP Modules Used](#fsp-modules-used)
    3. [Module Configuration Notes](#module-configuration-notes)
    4. [API Usage](#api-usage)
    5. [Memory Usage](#memory-usage)
    6. [Clock Configuration](#clock-configuration)
    7. [Application Execution Flow](#application-execution-flow)
    8. [Troubleshooting Tips](#troubleshooting-tips)
5. [Special Topics](#special-topics)
6. [Conclusion and Next Steps](#conclusion-and-next-steps)
7. [References](#references)
8. [Notice](#notice)

## Introduction

This Project demonstrates the basic functionalities of USB Peripheral Audio Device (PAUD) baremetal on Renesas RA MCUs based on Renesas FSP.
The RA MCU will be connected as USB peripheral audio to the Host PC This single-board example demonstrates a USB Peripheral Audio Device (PAUD).
It handles USB audio requests and transfers in a bare-metal event loop. Its high-speed descriptor set describes Audio 2.0;
the full-speed descriptor set describes Audio 1.0. High Speed is the default on boards that support it. Connect the USB High Speed port,
or the USB Full Speed port when Full Speed is configured.

### Supported Boards

<div style="margin-left:2em; max-height:200px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| # | Board | MCU | USB Speed | Board-Specific Guide |
|---|-------|-----|-----------|----------------------|
| 1 | EK-RA8P1 | RA8P1 | High Speed (default), Full Speed | [EK-RA8P1 Guide](usb_paud_baremetal_specific_board_notes.md#ek-ra8p1--board-specific-guide) |

</div><br>

## Required Resources

### Hardware Requirements

#### Required Boards
* 1 × Supported RA board (see [Supported Boards](#supported-boards)).

#### Additional Hardware
* 1 × USB cable for programming and debugging.
* 1 × USB cable connecting the USB device interface to a host PC. 

#### Hardware Connections

* Connect the RA board's USB debug port to the PC using the USB cable.
* For EK-RA8P1, connect the USB High Speed port, or the USB Full Speed port when Full Speed is configured; see the [USB port note](usb_paud_baremetal_specific_board_notes.md#hardware-connections).

### Hardware Configuration

None.

### Software Requirements
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e² studio: Version 2026-10.1
* LLVM Embedded Toolchain for ARM: Version 22.1.0
* Terminal Console Application: Tera Term or a similar application
* Audacity application

* See the [FSP version requirements](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/version_info_table.md)
  for the appropriate [FSP release](https://github.com/renesas/fsp/releases).

## Verifying Application

1. Import, generate, and build the example project.
2. Connect the hardware as described in [Hardware Connections](#hardware-connections) and program the board.
3. Open a serial terminal application (e.g. Tera Term) on the host PC and connect to the COM port provided by the board's UART console. The configuration parameters of the serial port are as follows:

   * Baud rate: 115200 bit/s
   * Data: 8 bit
   * Parity: none
   * Stop bits: 1 bit
   * Flow control: none

   Then reset the board.
4. Connect the USB device interface to the host PC.

5. In Audacity, select the board's playback device for playback and its capture device for recording.

<img src="images/usb_paud_audio_io_settings.jpg" alt="Select the USB PAUD playback and recording devices in Audacity" title="Audacity playback and recording device selection" width="1080">

6. Open `Hello.wav` in Audacity. Enable overdub, then start recording to play the file to the board and record the returned audio.

<img src="images/usb_paud_playback.jpg" alt="Hello.wav playing in Audacity" title="Audacity playback" width="1080">

7. Stop recording and listen to the recorded track through the PC's speakers or headphones.

<img src="images/usb_paud_recorded.jpg" alt="Audio recorded from the board in Audacity" title="Audacity recorded audio" width="1080">

8. Check the console using [Execution Output](#execution-output).

### Execution Output

**Startup**

* Expected console output: The EP infomation, the USB device is configured, the console reports `USB speed: Full Speed, Audio Class 1.0`, and the device is ready for audio streaming. At high speed, the console reports `High Speed, Audio Class 2.0`.

<img src="images/usb_paud_baremetal_info.png" alt="EP Info console output" title="EP Info" width="1080">

<img src="images/console_hs_startup.png" alt="USB PAUD HS mode startup console output" title="USB PAUD HS mode startup" width="1080">

<img src="images/console_fs_startup.png" alt="USB PAUD FS mode startup console output" title="USB PAUD FS mode startup" width="1080">

**Playback and recording**

* Expected console output: playback and recording start and stop messages appear when each stream starts or stops.

<img src="images/console_streaming.png" alt="USB PAUD playback and recording console output" title="USB PAUD playback and recording" width="1080">

**Volume and mute**

* Expected console output: headphone and microphone volume changes are reported, along with mute and unmute messages.

<img src="images/console_volume_mute.png" alt="USB PAUD volume and mute console output" title="USB PAUD volume and mute" width="1080">

The host lists `AUDIO USB Demonstration` with `Headphones` and `Microphone` endpoints. The
recorded track should contain the audio played from `Hello.wav`.

## Project Notes

### System-Level Block Diagram

<img src="images/usb_paud_baremetal_hld.png" alt="USB PAUD system-level block diagram" title="USB PAUD system-level block diagram" width="1080">

### FSP Modules Used

* See the FSP User Manual for module details.

<div style="margin-left:2em; max-height:300px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Name | Usage | Searchable Keyword |
|-------------|-------|--------------------|
| USB Basic | Opens the peripheral and processes events, transfers and control requests. | `r_usb_basic` |
| USB Peripheral Audio | Provides audio class integration and descriptors. | `r_usb_paud` |
| SCI_B UART | Provides the serial console. | `r_sci_b_uart` |
| Data Transfer Controller | Transfers SCI-B UART data. | `r_dtc` |
| DMA Controller | Transfers USB FIFO data. | `r_dmac` |
| I/O Port | Initializes board pin configuration. | `r_ioport` |

</div><br>

### Module Configuration Notes

The following settings are available in the FSP Configurator.

**Configuration Properties for "g_paud0 Audio Driver on USB (r_usb_paud)" instance**
`configuration.xml > Stacks > g_paud0 Audio Driver on USB (r_usb_paud) > Properties > Settings > Property > Module g_paud0 Audio Driver on USB (r_usb_paud)`

<div style="margin-left:2em; max-height:250px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Property Path and Identifier | Default Value | Used Value | Description |
|---|---|---|---|

</div><br>

**Configuration Properties for "g_basic0 Basic on USB (r_usb_basic)" instance**
`configuration.xml > Stacks > g_basic0 Basic on USB (r_usb_basic) > Properties > Settings > Property > Module g_basic0 Basic on USB (r_usb_basic)`

<div style="margin-left:2em; max-height:250px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Property Path and Identifier | Default Value | Used Value | Description |
|---|---|---|---|
| USB Speed | Full Speed | Hi Speed | Uses the high-speed USB interface. |
| USB Module Number | USB_IP0 Port | USB_IP1 Port | Selects USB module 1. |

</div><br>

**Configuration Properties for "g_transfer0 Transfer on DMAC (r_dmac)" instance**
`configuration.xml > Stacks > g_transfer0 Transfer on DMAC (r_dmac) > Properties > Settings > Property > Module g_transfer0 Transfer on DMAC (r_dmac)`

<div style="margin-left:2em; max-height:250px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Property Path and Identifier | Default Value | Used Value | Description |
|---|---|---|---|
| Channel | 0 | 0 | Selects the USB transmit transfer channel. |
| Transfer Size | 2 Bytes | 4 Bytes | Set transfer size for USB High Speed. |
| Activation Source | USBFS FIFO 1 (DMA transfer request 1) | USBHS FIFO 1 (DMA transfer request 1) | Select the DMAC transfer start event. |

</div><br>

**Configuration Properties for "g_transfer1 Transfer on DMAC (r_dmac)" instance**
`configuration.xml > Stacks > g_transfer1 Transfer on DMAC (r_dmac) > Properties > Settings > Property > Module g_transfer1 Transfer on DMAC (r_dmac)`

<div style="margin-left:2em; max-height:250px; overflow-y:auto; border:1px solid #ccc; border-radius:4px;">

| Module Property Path and Identifier | Default Value | Used Value | Description |
|---|---|---|---|
| General > Channel | 0 | 1 | Selects the USB receive transfer channel. |
| Transfer Size | 2 Bytes | 4 Bytes | Set transfer size for USB High Speed. |
| Activation Source | USBFS FIFO 0 (DMA transfer request 0) | USBHS FIFO 0 (DMA transfer request 0) | Select the DMAC transfer start event. |

</div><br>


### API Usage

* The FSP API sequence is described in [Application Execution Flow](#application-execution-flow).
* [USB Basic APIs in the FSP User Manual](https://renesas.github.io/fsp/group___u_s_b.html)
* [SCI_B UART Module APIs on FSP User Manual on GitHub](https://renesas.github.io/fsp/group___s_c_i___b___u_a_r_t.html)
* [I/O Port APIs on FSP User Manual on GitHub](https://renesas.github.io/fsp/group___i_o_p_o_r_t.html)

### Memory Usage

* For a breakdown, open the project's `.map` file in `Debug/` or the **Memory Usage** view in e² studio.

### Clock Configuration

* USB high-speed mode is configured.

### Application Execution Flow

* The sequence diagram follows the application through setup and USB audio operation.

<img src="images/usb_paud_baremetal_sequence.png" alt="USB PAUD application sequence diagram" title="USB PAUD application execution flow" width="1080">

1. Initialize the console, audio controls, and USB peripheral.
2. Connect and configure the device on the host.
3. Poll and process USB events.
4. Start or stop the audio streams.
5. Receive OUT audio and copy it to the send buffer.
6. Send IN audio from the buffer.
7. Handle audio control requests.
8. Handle suspend, resume, and disconnect events.

### Troubleshooting Tips

Before playback or recording, close Windows Settings > System > Sound and any sound-device Properties window. These windows keep the USB audio stream open, so the board may not receive the expected events.


## Special Topics

### USB change speed mode notes: ###
* To change USB speed mode, users can refer to the following configuration:

    * USB High-speed configuration with DMAC support:

    ![USB_hs_config](images/usb_hs_configuration_1.png "r_usb_basic HS")

    ![USB_hs_config](images/usb_hs_configuration_2.png "r_dmac HS")

    ![USB_hs_config](images/usb_hs_configuration_3.png "r_dmac HS")


    * USB Full-speed configuration with DMAC support:

    ![USB_fs_config](images/usb_fs_configuration_1.png "r_usb_basic FS")

    ![USB_fs_config](images/usb_fs_configuration_2.png "r_dmac FS")

    ![USB_fs_config](images/usb_fs_configuration_3.png "r_dmac FS")

## Conclusion and Next Steps

This example demonstrates USB audio streaming and audio control handling between a host and an RA board. Received audio is copied to a buffer and sent back to the host.

Next steps:

* Add audio processing before sending received audio back to the host.
* Replace the loopback buffer with an audio source or sink for other applications.
* Reuse the USB audio sample source (paud_ep.c and paud_ep.h) in a larger application.

## References
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
* [Renesas RA Flexible Software Package](https://www.renesas.com/en/software-tool/ra-flexible-software-package-fsp)

## Notice

1. Descriptions of circuits, software and other related information in this document are provided only to illustrate the operation of semiconductor products and application examples. You are fully responsible for the incorporation or any other use of the circuits, software, and information in the design of your product or system. Renesas Electronics disclaims any and all liability for any losses and damages incurred by you or third parties arising from the use of these circuits, software, or information.

2. Renesas Electronics hereby expressly disclaims any warranties against and liability for infringement or any other claims involving patents, copyrights, or other intellectual property rights of third parties, by or arising from the use of Renesas Electronics products or technical information described in this document, including but not limited to, the product data, drawings, charts, programs, algorithms, and application examples.

3. No license, express, implied or otherwise, is granted hereby under any patents, copyrights or other intellectual property rights of Renesas Electronics or others.

4. You shall be responsible for determining what licenses are required from any third parties, and obtaining such licenses for the lawful import, export, manufacture, sales, utilization, distribution or other disposal of any products incorporating Renesas Electronics products, if required.

5. You shall not alter, modify, copy, or reverse engineer any Renesas Electronics product, whether in whole or in part. Renesas Electronics disclaims any and all liability for any losses or damages incurred by you or third parties arising from such alteration, modification, copying or reverse engineering.

6. Renesas Electronics products are classified according to the following two quality grades: "Standard" and "High Quality". The intended applications for each Renesas Electronics product depends on the product's quality grade, as indicated below. "Standard": Computers; office equipment; communications equipment; test and measurement equipment; audio and visual equipment; home electronic appliances; machine tools; personal electronic equipment; industrial robots; etc. "High Quality": Transportation equipment (automobiles, trains, ships, etc.); traffic control (traffic lights); large-scale communication equipment; key financial terminal systems; safety control equipment; etc. Unless expressly designated as a high reliability product or a product for harsh environments in a Renesas Electronics data sheet or other Renesas Electronics document, Renesas Electronics products are not intended or authorized for use in products or systems that may pose a direct threat to human life or bodily injury (artificial life support devices or systems; surgical implantations; etc.), or may cause serious property damage (space system; undersea repeaters; nuclear power control systems; aircraft control systems; key plant systems; military equipment; etc.). Renesas Electronics disclaims any and all liability for any damages or losses incurred by you or any third parties arising from the use of any Renesas Electronics product that is inconsistent with any Renesas Electronics data sheet, user's manual or other Renesas Electronics document.

7. No semiconductor product is absolutely secure. Notwithstanding any security measures or features that may be implemented in Renesas Electronics hardware or software products, Renesas Electronics shall have absolutely no liability arising out of any vulnerability or security breach, including but not limited to any unauthorized access to or use of a Renesas Electronics product or a system that uses a Renesas Electronics product. RENESAS ELECTRONICS DOES NOT WARRANT OR GUARANTEE THAT RENESAS ELECTRONICS PRODUCTS, OR ANY SYSTEMS CREATED USING RENESAS ELECTRONICS PRODUCTS WILL BE INVULNERABLE OR FREE FROM CORRUPTION, ATTACK, VIRUSES, INTERFERENCE, HACKING, DATA LOSS OR THEFT, OR OTHER SECURITY INTRUSION ("Vulnerability Issues"). RENESAS ELECTRONICS DISCLAIMS ANY AND ALL RESPONSIBILITY OR LIABILITY ARISING FROM OR RELATED TO ANY VULNERABILITY ISSUES. FURTHERMORE, TO THE EXTENT PERMITTED BY APPLICABLE LAW, RENESAS ELECTRONICS DISCLAIMS ANY AND ALL WARRANTIES, EXPRESS OR IMPLIED, WITH RESPECT TO THIS DOCUMENT AND ANY RELATED OR ACCOMPANYING SOFTWARE OR HARDWARE, INCLUDING BUT NOT LIMITED TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.

8. When using Renesas Electronics products, refer to the latest product information (data sheets, user's manuals, application notes, "General Notes for Handling and Using Semiconductor Devices" in the reliability handbook, etc.), and ensure that usage conditions are within the ranges specified by Renesas Electronics with respect to maximum ratings, operating power supply voltage range, heat dissipation characteristics, installation, etc. Renesas Electronics disclaims any and all liability for any malfunctions, failure or accident arising out of the use of Renesas Electronics products outside of such specified ranges.

9. Although Renesas Electronics endeavors to improve the quality and reliability of Renesas Electronics products, semiconductor products have specific characteristics, such as the occurrence of failure at a certain rate and malfunctions under certain use conditions. Unless designated as a high reliability product or a product for harsh environments in a Renesas Electronics data sheet or other Renesas Electronics document, Renesas Electronics products are not subject to radiation resistance design. You are responsible for implementing safety measures to guard against the possibility of bodily injury, injury or damage caused by fire, and/or danger to the public in the event of a failure or malfunction of Renesas Electronics products, such as safety design for hardware and software, including but not limited to redundancy, fire control and malfunction prevention, appropriate treatment for aging degradation or any other appropriate measures. Because the evaluation of microcomputer software alone is very difficult and impractical, you are responsible for evaluating the safety of the final products or systems manufactured by you.

10. Please contact a Renesas Electronics sales office for details as to environmental matters such as the environmental compatibility of each Renesas Electronics product. You are responsible for carefully and sufficiently investigating applicable laws and regulations that regulate the inclusion or use of controlled substances, including without limitation, the EU RoHS Directive, and using Renesas Electronics products in compliance with all these applicable laws and regulations. Renesas Electronics disclaims any and all liability for damages or losses occurring as a result of your noncompliance with applicable laws and regulations.

11. Renesas Electronics products and technologies shall not be used for or incorporated into any products or systems whose manufacture, use, or sale is prohibited under any applicable domestic or foreign laws or regulations. You shall comply with any applicable export control laws and regulations promulgated and administered by the governments of any countries asserting jurisdiction over the parties or transactions.

12. It is the responsibility of the buyer or distributor of Renesas Electronics products, or any other party who distributes, disposes of, or otherwise sells or transfers the product to a third party, to notify such third party in advance of the contents and conditions set forth in this document.

13. This document shall not be reprinted, reproduced or duplicated in any form, in whole or in part, without prior written consent of Renesas Electronics.

14. Please contact a Renesas Electronics sales office if you have any questions regarding the information contained in this document or Renesas Electronics products. (Note1) "Renesas Electronics" as used in this document means Renesas Electronics Corporation and also includes its directly or indirectly controlled subsidiaries. (Note2) "Renesas Electronics product(s)" means any product developed or manufactured by or for Renesas Electronics.

(Rev.5.0-1 October 2020)

## Corporate Headquarters

Contact information TOYOSU FORESIA, 3-2-24

Toyosu, Koto-ku, Tokyo 135-0061, Japan

www.renesas.com

## Contact information

For further information on a product, technology, the most up-to-date version of a document, or your nearest sales office, please visit: www.renesas.com/contact/.

## Trademarks

Renesas and the Renesas logo are trademarks of Renesas Electronics Corporation. All trademarks and registered trademarks are the property of their respective owners.

© 2026 Renesas Electronics Corporation. All rights reserved
