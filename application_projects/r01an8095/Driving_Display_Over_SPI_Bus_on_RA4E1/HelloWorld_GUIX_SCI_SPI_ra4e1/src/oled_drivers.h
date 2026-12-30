/***********************************************************************************************************************
 * File Name    : oled_drivers.h
 * Description  : Contains data and functions used in oled_drivers.c, guix_oled_drivers.c and system_thread_entry.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#ifndef OLED_DRIVERS_H_
#define OLED_DRIVERS_H_

#include "hal_data.h"
#include "system_thread.h"
#include "r_sci_spi_cfg.h"

#define APP_ERR_TRAP(err)        ({if(err) {\
        __asm("BKPT #0\n");}}) /* trap upon the error  */

/* Color Bar Information */
#define C_RED       (0x3F0000)
#define C_GREEN     (0x003F00)
#define C_BLUE      (0x00003F)
#define C_YELLOW    (0x3F3F00)
#define C_CYAN      (0x003F3F)
#define C_MAGENTA   (0x3F003F)
#define C_WHITE     (0x3F3F3F)
#define C_BLACK     (0x000000)

#define NUM_COLORS  (8)
#define C_MASK_5    (0x1F)
#define C_MASK_6    (0x3F)
#define C_MASK_8    (0xFF)

/* Display Size Information */
#define DISPLAY_XRES    (128)
#define DISPLAY_YRES    (128)
#define BYTE_PER_PIXEL  (3)
#define RESOLUTION      (DISPLAY_XRES * DISPLAY_YRES)
#define PIXEL_BYTES     (RESOLUTION *BYTE_PER_PIXEL)

/* SSD1351 Command and Data Information */
#define SEND_DATA           (BSP_IO_LEVEL_HIGH)
#define SEND_CMD            (BSP_IO_LEVEL_LOW)

#define RES_DELAY_PER       (500)

#define CMD_CMD_LOCK        (0xFD)
#define CMD_DISPLAY_OFF     (0xAE)
#define CMD_CLOCK_DIV_FREQ  (0xB3)
#define CMD_MUX_RATIO       (0xCA)
#define CMD_DISP_OFFSET     (0xA2)
#define CMD_DISP_START      (0xA1)
#define CMD_REMAP           (0xA0)
#define CMD_GPIO            (0xB5)
#define CMD_FUNCTION_SEL    (0xAB)
#define CMD_VSL             (0xB4)
#define CMD_CONTRAST_COLOR  (0xC1)
#define CMD_CONTRAST        (0xC7)
#define CMD_USE_GS_LUT      (0xB9)
#define CMD_PHASE_LENGTH    (0xB1)
#define CMD_PRECHARGE_LVL   (0xBB)
#define CMD_DISP_ENHANCE    (0xB2)
#define CMD_PRECHARGE_2     (0xB6)
#define CMD_VCOMH_LVL       (0xBE)
#define CMD_DISPLAY_NORMAL  (0xA6)
#define CMD_SET_COLUMN      (0x15)
#define CMD_SET_ROW         (0x75)
#define CMD_DISPLAY_ON      (0xAF)
#define CMD_WRITE_GDDRAM    (0x5C)

/* Framebuffer */
extern volatile uint16_t g_guix_framebuffer[RESOLUTION];

/* OLED Drivers */
void OLED_Init_128128_SSD1351(void);
void Convert_FB_565rgb_666rgb18(void);
void OLED_Send_FB_RGB(void);
void OLED_FillScreen_ColorBars(void);
void OLED_Data(uint8_t);
void OLED_Command(uint8_t);
void pin_set(bsp_io_port_pin_t, bsp_io_level_t);

#endif /* OLED_DRIVERS_H_ */
