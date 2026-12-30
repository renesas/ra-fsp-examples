/***********************************************************************************************************************
 * File Name    : LCDConf.h
 * Description  : Contains functions used in LCDConf.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#ifndef CUSTOM_EMWIN_PORT_LCDCONF_H_
#define CUSTOM_EMWIN_PORT_LCDCONF_H_

#define EMWIN_LCD_DISPLAY_DRIVER        (GUIDRV_LIN_16)
#define EMWIN_LCD_COLOR_CONVERSION      (GUICC_M565)

static void _InitController(void);
void UpdateOLED(int, int);


#endif /* CUSTOM_EMWIN_PORT_LCDCONF_H_ */
