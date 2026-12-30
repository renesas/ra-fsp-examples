/*
 * LCDConf.c
 *
 *  Created on: May 12, 2025
 *      Author: Renesas
 */

#include <stdlib.h>
#include <string.h>

#include "LCDConf.h"
#include "GUI.h"
#include "GUIDRV_Lin.h"
#include "oled_drivers.h"

#include "AppWizard.h"

extern const LCD_API_COLOR_CONV LCD_API_ColorConv_666_LSB_18;

#define COLOR_CONVERSION        (&LCD_API_ColorConv_666_LSB_18)
#define DISPLAY_DRIVER          (GUIDRV_LIN_24)

static U8   g_framebuffer[PIXEL_BYTES] BSP_ALIGN_VARIABLE(4) BSP_PLACE_IN_SECTION(".bss");

static void _InitController(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Initialize MCU hardware. */
    err = R_SCI_SPI_Open(&g_spi_ctrl, &g_spi_cfg);
    APP_ERR_TRAP(err);

    /* Make sure OLED's CS is low. */
    pin_set(OLED_CS, BSP_IO_LEVEL_LOW);

    /* Initialize OLED hardware. */
    OLED_Init_128128_SSD1351();

    /* Fill the display screen with colored bars.*/
    OLED_FillScreen_ColorBars();
}

static void _DisableMultibuf(void) {
  WM_MULTIBUF_Enable(0);
}

/*********************************************************************
 *       LCD_X_Config
 *
 * Purpose:
 *   Called during the initialization process in order to set up the
 *   display driver configuration.
 *
 */
void LCD_X_Config (void)
{

    /* Set display driver and color conversion for 1st layer.*/
    GUI_DEVICE_CreateAndLink(DISPLAY_DRIVER, COLOR_CONVERSION, 0, 0);

    /* Set display size for physical and virtual screens. */
    LCD_SetSizeEx(0, DISPLAY_XRES, DISPLAY_YRES);
    LCD_SetVSizeEx(0, DISPLAY_XRES, DISPLAY_YRES);

    LCD_SetVRAMAddrEx(0, (void *)g_framebuffer);

    GUI_SetControlHook(UpdateOLED);
    
    APPW_SetpfInitFS(_DisableMultibuf);
}

/*********************************************************************
 *
 *       LCD_X_DisplayDriver
 *
 * Purpose:
 *   This function is called by the display driver for several purposes.
 *   To support the according task the routine needs to be adapted to
 *   the display controller. Please note that the commands marked with
 *   'optional' are not cogently required and should only be adapted if
 *   the display controller supports these features.
 *
 * Parameter:
 *   LayerIndex - Index of layer to be configured
 *   Cmd        - Please refer to the details in the switch statement below
 *   pData      - Pointer to a LCD_X_DATA structure
 *
 * Return Value:
 *   < -1 - Error
 *     -1 - Command not handled
 *      0 - Ok
 */
int LCD_X_DisplayDriver (unsigned LayerIndex, unsigned Cmd, void * pData)
{
    int32_t r;

    GUI_USE_PARA(LayerIndex);
    GUI_USE_PARA(pData);

    /* Determine which event occurred and handle accordingly. */
    switch(Cmd)
    {
        /* Initialize the LCD controller. */
        case LCD_X_INITCONTROLLER:
        {
            _InitController();

            return 0;
        }
        case LCD_X_SETVRAMADDR:
        {
                return 0;
        }
        case LCD_X_SHOWBUFFER:
        {
            return 0;
        }
        case LCD_X_SETORG:
        {
            return 0;
        }
        case LCD_X_ON:
        {
            OLED_Command(0xAF); // Display ON

            return 0;
        }

        case LCD_X_OFF:
        {
            OLED_Command(0xAE); // Display OFF

            return 0;
        }
        default:
            r = -1;
    }

    return r;
}

void UpdateOLED(int LayerIndex, int Cmd)
{
    static int aLockCnt[GUI_NUM_LAYERS];
    fsp_err_t err = FSP_SUCCESS;

    /* Only send the framebuffer over SPI bus after all drawing operations are complete. */
    switch (Cmd) {
        case LCD_CC_LOCK:
        {
            aLockCnt[LayerIndex]++;
            break;
        }
        case LCD_CC_FLUSH:
        case LCD_CC_UNLOCK:
        {
            if (aLockCnt[LayerIndex] <= 1)
            {
                /* OLED Command: Send pixel data. */
                OLED_Command(CMD_WRITE_GDDRAM);

                /* Send the emWin-drawn framebuffer over SPI to the display. */
                pin_set(DATA_CMD, SEND_DATA);
                err = R_SCI_SPI_Write(&g_spi_ctrl,  (const void *)&g_framebuffer[0], PIXEL_BYTES, SPI_BIT_WIDTH_8_BITS);
                APP_ERR_TRAP(err);
                xSemaphoreTake(g_spi_done_semaphore, portMAX_DELAY);

            }
            aLockCnt[LayerIndex] -= (aLockCnt[LayerIndex] ? 1 : 0);
            break;
        }
        default:
            break;
    }
}

