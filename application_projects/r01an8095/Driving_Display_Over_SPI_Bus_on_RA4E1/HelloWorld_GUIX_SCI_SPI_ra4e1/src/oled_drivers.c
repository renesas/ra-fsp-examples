/***********************************************************************************************************************
 * File Name    : oled_drivers.c
 * Description  : Contains variables and functions used in oled_drivers.c, guix_oled_drivers.c and system_thread_entry.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#include "oled_drivers.h"

uint32_t g_color_bar_666_rgb_18[8] = {C_WHITE, C_YELLOW, C_CYAN, C_GREEN, C_MAGENTA, C_RED, C_BLUE, C_BLACK };

static volatile uint8_t g_framebuffer_666_rgb_18[PIXEL_BYTES] = {0};

/* Send sequence of commands and data to initialize the OLED */
void OLED_Init_128128_SSD1351(void)
{
    int i, j;

    /* Cycle the OLED through a reset operation. */
    pin_set(RESET_OLED, BSP_IO_LEVEL_LOW);
    R_BSP_SoftwareDelay(RES_DELAY_PER, BSP_DELAY_UNITS_MILLISECONDS);
    pin_set(RESET_OLED, BSP_IO_LEVEL_HIGH);
    R_BSP_SoftwareDelay(RES_DELAY_PER, BSP_DELAY_UNITS_MILLISECONDS);

    /* Set Command Lock: Unlock OLED driver IC. */
    OLED_Command(CMD_CMD_LOCK);
    OLED_Data(0x12);

    /* Set Command Lock: Unlock commands A2, B1, B3, BB, BE, C1. */
    OLED_Command(CMD_CMD_LOCK);
    OLED_Data(0xB1);

    /* Set Sleep Mode: Turn the display off. */
    OLED_Command(CMD_DISPLAY_OFF);

    /* Set Clock Division Ratio & Oscillator Frequency: Division ratio = 2, select highest frequency clock. */
    OLED_Command(CMD_CLOCK_DIV_FREQ);
    OLED_Data(0xF1);

    /* Set Multiplex Ratio: Maximum multiplex mode of 1:128 */
    OLED_Command(CMD_MUX_RATIO);
    OLED_Data(0x7F);

    /* Set Display Offset: No offset so GDDRAM contents are centered on display. */
    OLED_Command(CMD_DISP_OFFSET);
    OLED_Data(0x00);

    /* Set Display Start Line: Starting address of display RAM is line 0. */
    OLED_Command(CMD_DISP_START);
    OLED_Data(0x00);

    /* Set Re-map & Dual COM Line Mode: 8-bit, 262k colors, BGR. */
    OLED_Command(CMD_REMAP);
    OLED_Data(0xB4);

    /* Set GPIO: Disable GPIO pins. */
    OLED_Command(CMD_GPIO);
    OLED_Data(0x00);

    /* Set Function Selection: SPI 9-bit parallel mode, enable internal VDD regulator. */
    OLED_Command(CMD_FUNCTION_SEL);
    OLED_Data(0x01);

    /* Set VSL: External. */
    OLED_Command(CMD_VSL);
    OLED_Data(0xA0);
    OLED_Data(0xB5);
    OLED_Data(0x55);

    /* Set Contrast Current: Choose the contrast for B G R. */
    OLED_Command(CMD_CONTRAST_COLOR);
    OLED_Data(0x8A);
    OLED_Data(0x56);
    OLED_Data(0x8A);

    /* Set Master Contrast: Highest factor for contrast. */
    OLED_Command(CMD_CONTRAST);
    OLED_Data(0x0F);

    /* Use Built-in Linear Grayscale LUT */
    OLED_Command(CMD_USE_GS_LUT);

    /* Set Phase Length: Set discharge and pre-charge lengths. */
    OLED_Command(CMD_PHASE_LENGTH);
    OLED_Data(0x32);

    /* Set Pre-charge Voltage Level. */
    OLED_Command(CMD_PRECHARGE_LVL);
    OLED_Data(0x07);

    /* Set Display Enhancement: Enable enhanced display performance. */
    OLED_Command(CMD_DISP_ENHANCE);
    OLED_Data(0xA4);
    OLED_Data(0x00);
    OLED_Data(0x00);

    /* Set Second Pre-charge Period: 1 DCLK. */
    OLED_Command(CMD_PRECHARGE_2);
    OLED_Data(0x01);

    /* Set VcomH Voltage: with reference to VCC. */
    OLED_Command(CMD_VCOMH_LVL);
    OLED_Data(0x07);

    /* Set Display Mode: Reset to normal display. */
    OLED_Command(CMD_DISPLAY_NORMAL);

    /* Set Column Address: Start at 0 and end at 127. */
    OLED_Command(CMD_SET_COLUMN);
    OLED_Data(0x00);
    OLED_Data(0x7F);

    /* Set Row Address: Start at 0 and end at 127. */
    OLED_Command(CMD_SET_ROW);
    OLED_Data(0x00);
    OLED_Data(0x7F);

    /* Write to RAM: Fill the screen with black pixels. */
    OLED_Command(CMD_WRITE_GDDRAM);
    for (i = 0; i < DISPLAY_XRES; i++)
    {
        for (j = 0; j < DISPLAY_YRES; j++)
        {
            OLED_Data(0x00);
            OLED_Data(0x00);
            OLED_Data(0x00);
        }
    }

    /* Set Sleep Mode: Turn the display on. */
    OLED_Command(CMD_DISPLAY_ON);
}

/* Convert the GUIX Library's Framebuffer to better format for sending out on the SCI SPI Bus.
 *
 * GUIX draws the framebuffer with the 16-bit [565RGB] format:
 * uint16_t guix_fb[] = {pixel0_0_rgb, ..., pixel128_128_rgb}
 *
 * The OLED accepts 6-bit color data, padded to 8 bits. For each pixel there is 8-bits red, 8-bits green and 8-bits blue.
 * So convert the above GUIX framebuffer into:
 * uint8_t oled_rgb_fb[] = {pixel0_0_blue, pixel0_0_green, pixel0_0_red, ..., pixel128_128_blue,  pixel128_128_green,  pixel128_128_red};
 *
 */
void Convert_FB_565rgb_666rgb18(void)
{
    int i;
    for(i = 0; i < RESOLUTION; ++i)
    {
        g_framebuffer_666_rgb_18[i * 3 ] = (uint8_t) (((g_guix_framebuffer[i] >> 11) & C_MASK_5) << 1);
        g_framebuffer_666_rgb_18[i * 3 + 1] = (uint8_t)(g_guix_framebuffer[i] >> 5) & C_MASK_6;
        g_framebuffer_666_rgb_18[i * 3 + 2] = (uint8_t)((g_guix_framebuffer[i]  & C_MASK_5) << 1);
    }

    return;

}

/* Send contents of the framebuffer in RAM to the OLED over SCI SPI. */
void OLED_Send_FB_RGB(void)
{
    fsp_err_t err = FSP_SUCCESS;
    OLED_Command(CMD_WRITE_GDDRAM);

    /* Send the entire frame-buffer that is stored as RGB. */
    pin_set(DATA_CMD, SEND_DATA);
    err = R_SCI_SPI_Write(&g_spi_ctrl,  (const void *)g_framebuffer_666_rgb_18, PIXEL_BYTES, SPI_BIT_WIDTH_8_BITS);
    APP_ERR_TRAP(err);

    tx_semaphore_get(&g_spi_done_semaphore, TX_WAIT_FOREVER);
}

/* Fill the screen with Color Bars */
void OLED_FillScreen_ColorBars(void)
{
    int i, j = 0;
    int width = (DISPLAY_XRES * DISPLAY_YRES) / NUM_COLORS;
    uint8_t red, green, blue = 0;

    OLED_Command(CMD_WRITE_GDDRAM);

    for(i= 0; i< NUM_COLORS; ++i)
    {
        for(j = 0; j < width; ++j )
        {
            red = (uint8_t) (g_color_bar_666_rgb_18[i] >> 16);
            green = (uint8_t) (g_color_bar_666_rgb_18[i] >> 8);
            blue = (uint8_t) (g_color_bar_666_rgb_18[i] & C_MASK_8);

            OLED_Data(red);
            OLED_Data(green);
            OLED_Data(blue);
        }

    }
}

/* Send specified data to OLED over SCI SPI. */
void OLED_Data(uint8_t data)
{
    fsp_err_t err = FSP_SUCCESS;

    pin_set(DATA_CMD, SEND_DATA);
    err = R_SCI_SPI_Write(&g_spi_ctrl, &data, 1, SPI_BIT_WIDTH_8_BITS);
    APP_ERR_TRAP(err);

    tx_semaphore_get(&g_spi_done_semaphore, TX_WAIT_FOREVER);
}

/* Send specified command to OLED over SCI SPI. */
void OLED_Command(uint8_t command)
{
    fsp_err_t err = FSP_SUCCESS;

    pin_set(DATA_CMD, SEND_CMD);
    err = R_SCI_SPI_Write(&g_spi_ctrl, &command, 1, SPI_BIT_WIDTH_8_BITS);
    APP_ERR_TRAP(err);

    tx_semaphore_get(&g_spi_done_semaphore, TX_WAIT_FOREVER);
}

void pin_set(bsp_io_port_pin_t pin, bsp_io_level_t state)
{
    R_BSP_PinAccessEnable();
    R_BSP_PinWrite(pin, state);
    R_BSP_PinAccessDisable();

}
