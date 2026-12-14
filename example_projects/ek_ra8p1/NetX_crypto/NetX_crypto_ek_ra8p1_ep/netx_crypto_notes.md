# Introduction #
The example project demonstrates the basic functionality of NetX Secure Crypto on Renesas RA MCUs based on Renesas FSP supporting SCE/RSIP hardware acceleration using AzureRTOS. The example project executes AES, ECC, and RSA algorithms (including different chaining modes) in a multi-threaded environment using mutex to enable access to SCE/RSIP. The user can enter any key and press Enter to start continuous concurrent execution of the algorithms. The algorithms will continue running and display execution status on the terminal until the board is reset.

Please refer to the [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) for general information on example projects and [readme.txt](./readme.txt) for specifics of operation.

## Required Resources ##
To build and run the NetX Crypto example project, the following resources are needed.

### Software ###
* Renesas Flexible Software Package (FSP): Version 6.7.0
* e2 studio: Version 2026-10.1
* LLVM Embedded Toolchain for ARM: Version 22.1.0
* Terminal Console Application: Tera Term or a similar application

Refer to the software required section in [Example Project Usage Guide](https://github.com/renesas/ra-fsp-examples/blob/master/example_projects/Example%20Project%20Usage%20Guide.pdf) and [Special Topics](#special-topics) for more information of NetX Crypto setup.

### Hardware ###
* Supported RA boards:
  * SCE7      - EK-RA6M2.
  * SCE9      - EK-RA4M2, EK-RA4M3, EK-RA6M4, EK-RA6M5.
  * RSIP-E51A - EK-RA8M1, EK-RA8D1, MCK-RA8T1, FPB-RA8E1, EK-RA8E2.
  * RSIP-E11A - EK-RA4L1.
  * RSIP-E50D - EK-RA8P1, MCK-RA8T2, EK-RA8M2, EK-RA8D2.
  * RSIP-E31A - EK-RA4C1.
* 1 x Renesas RA board.
* 1 x USB cable for programming and debugging (USB cable type varies by board model).
* 1 x Host PC.

### Hardware Connections ###
* Connect the RA board USB debug port to the host PC using the appropriate USB cable for EP programming and debugging.

* For EK-RA4C1:
  * The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3 and turn OFF SW4-4 to use the on-board debug functionality.

* For EK-RA8M2:
  * The user must place jumper J6 on pins 2-3, J8 on pins 1-2, J9 on pins 2-3, and J29 on pins 1-2, 3-4, 5-6, 7-8 to use the on-board debug functionality.

## Related Collateral References ##
The following documents can be referred to for enhancing your understanding of the operation of this example project:
* [FSP User Manual on GitHub](https://renesas.github.io/fsp/)
* [FSP Known Issues](https://github.com/renesas/fsp/issues)

# Project Notes #
## System Level Block Diagram ##
 High level block diagram
 
![netx_crypto_hld](images/netx_crypto_hld.jpg "High Level Block Diagram")

## FSP Modules Used ##
List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage | Searchable Keyword  |
|-------------|-----------------------------------------------|-----------------------------------------------|
| NetX Crypto | NetX Crypto with hardware acceleration demonstrating the ECC, AES, RSA crypto algorithms on Renesas MCUs. | rm_netx_crypto |
| Azure RTOS | Azure RTOS timer is used for algorithm execution time tracking. | |
| [NIST CAVP test vectors](https://csrc.nist.gov/Projects/Cryptographic-Algorithm-Validation-Program) | NIST CAVP test vectors are used in the example project to demonstrate the cryptographic operation of the SCE7/SCE9/RSIP-E51A/RSIP-E11A/RSIP-E50D/RSIP-E31A. | |

## Module Configuration Notes ##
This section describes FSP Configurator properties which are important or different from those selected by default.

**Note: The configuration shown in this document is based on the original target board (e.g., EK-RA8P1). Some settings may differ on other supported boards due to hardware differences.**

**Common Configuration Properties**

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > BSP > Properties > Settings > Property > RA Common > Main stack size (bytes) | 0x400 | 0x1000 | Main Program thread stack is configured to store the local variables of different functions in the code. |
| configuration.xml > Stacks > Threads > HAL/Common > Azure RTOS NetX Crypto > Azure RTOS NetX Crypto Stacks > Azure RTOS NetX Crypto HW Acceleration (rm_netx_secure_crypto) > Properties > Settings > Property > Common > Hardware Acceleration > TRNG | Enabled | Enabled | Setting for TRNG should be enabled to test the random key generation for AES method. |
| configuration.xml > Stacks > Threads > AES Thread > Properties > Settings > Property > Thread > Stack size (bytes) | 1024 | 0x2400 | Stack size of AES thread should require minimum of 9KB to execute the algorithms. |
| configuration.xml > Stacks > Threads > ECC Thread > Properties > Settings > Property > Thread > Stack size (bytes) | 1024 | 0x2000 | Stack size of ECC thread should require minimum of 8KB to execute the algorithms. |
| configuration.xml > Stacks > Threads > RSA Thread > Properties > Settings > Property > Thread > Stack size (bytes) | 1024 | 0x2400 | Stack size of RSA thread should require minimum of 9KB to execute the algorithms. |
| configuration.xml > Stacks > Threads > Terminal Thread > Properties > Settings > Property > Thread > Priority | 1 | 2 | Terminal thread priority is lowered to ensure higher priority for critical crypto processing threads (ECC, AES, and RSA). |

The table below lists the FSP provided API used at the application layer by this example project.

| API Name    | Usage                                                                          |
|-------------|--------------------------------------------------------------------------------|
| HW_SCE_RNG_Read | This API is used to generate true random numbers from the hardware-based TRNG in the Secure Crypto Engine (SCE). |
| _nx_crypto_initialize | This API is used to initialize the NetX Crypto. |
| _nx_crypto_method_aes_init | This API is used to initialize the NetX Crypto AES method. |
| _nx_crypto_method_aes_operation | This API is used to do the encrypt and decrypt operations in AES method. |
| _nx_crypto_method_aes_cleanup | This API is used to clean up the AES metadata. |
| _nx_crypto_method_ecdh_init | This API is used to initialize the NetX Crypto ECDH method. |
| _nx_crypto_method_ecdh_operation | This API is used to perform the ECDH operations. |
| _nx_crypto_method_ecdh_cleanup | This API is used to clean up the ECDH metadata. |
| _nx_crypto_method_ecdsa_init | This API is used to initialize the NetX Crypto ECDSA method. |
| _nx_crypto_method_ecdsa_operation | This API is used to perform the ECDSA operations. |
| _nx_crypto_method_ecdsa_cleanup | This API is used to clean up the ECDSA metadata. |
| _nx_crypto_method_hmac_sha256_init | This API is used to initialize the NetX Crypto HMAC-SHA256 method. |
| _nx_crypto_method_hmac_sha256_operation | This API is used to perform encryption and decryption operation in HMAC-SHA256 method. |
| _nx_crypto_method_hmac_sha256_cleanup | This API is used to clean up the HMAC-SHA256 metadata. |
| _nx_crypto_method_rsa_init | This API is used to initialize the NetX Crypto RSA method. |
| _nx_crypto_method_rsa_operation | This API is used to do the encrypt and decrypt operations in RSA method. |
| _nx_crypto_method_rsa_cleanup | This API is used to clean up the RSA metadata. |
| _nx_crypto_method_sha256_init | This API is used to initialize the NetX Crypto SHA-256 method. |
| _nx_crypto_method_sha256_operation | This API is used to encrypt and decrypt operations in SHA-256 method. |
| _nx_crypto_method_sha256_cleanup | This API is used to clean up the SHA-256 metadata. |

Note: The example project includes three threads exercising the above crypto APIs. AES, ECC, and RSA threads operate the corresponding cryptographic APIs. Note that the SHA APIs are exercised in the RSA thread.

Refer to [Azure RTOS NetX Secure Crypto Hardware Acceleration](https://docs.microsoft.com/en-us/azure/rtos/netx/netx-crypto/chapter1) for more details of API used.

## Verifying Operation ##
Import, build, and debug the example project (EP) (Refer section Starting Development of FSP User Manual). After running the EP, open a serial terminal application (e.g., Tera Term) to view output logs, configure the settings as shown below:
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

The images below showcase the output for **concurrent execution of the algorithms** on **the serial terminal application (e.g., Tera Term)**:

![output_log1](images/output_log1.jpg "Output Log1")

![output_log2](images/output_log2.jpg "Output Log2")

![output_log3](images/output_log3.jpg "Output Log3")
