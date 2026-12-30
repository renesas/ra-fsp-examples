/***********************************************************************************************************************
 * File Name    : lin_master_example_app.h
 * Description  : Public interface for the SCI_B LIN MASTER example application layer.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#ifndef LIN_MASTER_EXAMPLE_APP_H_
#define LIN_MASTER_EXAMPLE_APP_H_

#include "lin_master_ep.h"

#define EP_VERSION          "1.1"

#define BANNER_INFO         "\r\n******************************************************************"\
                            "\r\n*   Renesas FSP Example Project for "MODULE_NAME"             *"\
                            "\r\n*   Example Project Version "EP_VERSION"                                  *"\
                            "\r\n*   Flex Software Pack Version %d.%d.%d                             *"\
                            "\r\n******************************************************************"\
                            "\r\nRefer to readme.txt file for more details on Example Project and" \
                            "\r\nFSP User's Manual for more information about "MODULE_NAME" driver"

#if BSP_PERIPHERAL_SAU_PRESENT
#define MODULE_NAME         "sau_lin Module  "

#define EP_INFO             "\r\n\r\nThe example project demonstrates the basic functionalities of LIN on Renesas"\
                            "\r\nRA MCUs based on Renesas FSP. The Master defines four distinct messages, each"\
                            "\r\nassigned a unique ID, allowing the user to select and transmit a specific"\
                            "\r\nmessage to the Slave. The Master sends a start frame with the selected ID to"\
                            "\r\nretrieve data, and the Slave responds accordingly. The user can configure the"\
                            "\r\nbaud rate to other supported values. The SAU LIN Slave also supports Low Power"\
							"\r\nMode (Software Standby) and wake-up triggered by the Master."\
                            "\r\n\r\nOperating mode: MASTER"

#define MAIN_MENU           "\r\n\r\nMain menu:"\
                            "\r\n1.Configure baud rate"\
                            "\r\n2.Transmit LIN data"\
                            "\r\n3.Transmit and receive LIN data"\
                            "\r\n4.Send a wake-up signal"\
                            "\r\nUser input: "

#elif BSP_PERIPHERAL_SCI_B_PRESENT || BSP_PERIPHERAL_SCI_PRESENT

#define EP_INFO             "\r\n\r\nThe example project demonstrates the basic functionalities of LIN on Renesas"\
                            "\r\nRA MCUs based on Renesas FSP. The Master defines four distinct messages, each"\
                            "\r\nassigned a unique ID, allowing the user to select and transmit a specific"\
                            "\r\nmessage to the Slave. The Master sends a start frame with the selected ID to"\
                            "\r\nretrieve data, and the Slave responds accordingly. The user can configure the"\
                            "\r\nbaud rate to other supported values."\
                            "\r\n\r\nOperating mode: MASTER"

#define MAIN_MENU           "\r\n\r\nMain menu:"\
                            "\r\n1.Configure baud rate"\
                            "\r\n2.Transmit LIN data"\
                            "\r\n3.Transmit and receive LIN data"\
                            "\r\nUser input: "

#if BSP_PERIPHERAL_SCI_PRESENT
#define MODULE_NAME         "sci_lin Module  "

#elif BSP_PERIPHERAL_SCI_B_PRESENT
#define MODULE_NAME         "sci_b_lin Module"

#endif
#endif /* BSP_PERIPHERAL_SAU_PRESENT || BSP_PERIPHERAL_SCI_PRESENT || BSP_PERIPHERAL_SCI_B_PRESENT */

#define WRITE_MENU          "\r\n\r\nWrite menu:"\
                            "\r\n1.Frame ID: 0x20"\
                            "\r\n2.Frame ID: 0x21"\
                            "\r\n3.Frame ID: 0x22"\
                            "\r\n4.Frame ID: 0x23"\
                            "\r\n0.Exit"\
                            "\r\nUser input: "

#define READ_MENU          "\r\n\r\nRead menu:"\
                            "\r\n1.Frame ID: 0x10"\
                            "\r\n2.Frame ID: 0x11"\
                            "\r\n3.Frame ID: 0x12"\
                            "\r\n4.Frame ID: 0x13"\
                            "\r\n0.Exit"\
                            "\r\nUser input: "

#define BAUDRATE_OPTION     "\r\n\r\nConfigure baud rate menu:"\
                            "\r\n1.2400  bps"\
                            "\r\n2.4800  bps"\
                            "\r\n3.9600  bps"\
                            "\r\n4.10400 bps"\
                            "\r\n5.14400 bps"\
                            "\r\n6.19200 bps (Default)"\
                            "\r\nUser input: "

/* Single entry-point called in hal_entry.c */
void lin_master_example_app_run(void);

#endif /* LIN_MASTER_EXAMPLE_APP_H_ */
