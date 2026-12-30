/***********************************************************************************************************************
 * File Name    : guix_oled_drivers.c
 * Description  : Contains variables and functions used in guix_oled_drivers.c and system_thread_entry.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#include "guix_oled_drivers.h"

/* Root Window and Screen pointers */
GX_WINDOW_ROOT* p_root;
GX_WINDOW*      p_renesas_bg;

/* GUIX Framebuffer */
volatile uint16_t g_guix_framebuffer[RESOLUTION] = {0};

void guix_init(void)
{
    UINT gx_err = GX_SUCCESS;

    /* Initialize GUIX system. */
    gx_err = gx_system_initialize();
    APP_ERR_TRAP(gx_err);

    /* Configure main display. */
    gx_err = gx_studio_display_configure(NHD_OLED,
                                          ra_gd_setup, //Function for setting up the graphics drivers
                                          LANGUAGE_ENGLISH,
                                          NHD_OLED_THEME_1,
                                          &p_root);
    APP_ERR_TRAP(gx_err);

    /* Set pointer to frame buffer.  */
    ra_gd_canvas_memory_init(p_root->gx_window_root_canvas);

    /* Create widget for Renesas Background screen. */
    gx_err = gx_studio_named_widget_create("renesas_bg", (GX_WIDGET *) p_root, (GX_WIDGET **) &p_renesas_bg);
    APP_ERR_TRAP(gx_err);

    /* Show the root window. */
    gx_err = gx_widget_show(p_root);
    APP_ERR_TRAP(gx_err);

    /* Start GUIX. */
    gx_err = gx_system_start();
    APP_ERR_TRAP(gx_err);
}

/* Initialize the canvas memory by pointing it to the Frame Buffer variable. */
void ra_gd_canvas_memory_init (GX_CANVAS * p_canvas)
{
    p_canvas->gx_canvas_memory = (GX_COLOR *) g_guix_framebuffer;
}

UINT ra_gd_setup(GX_DISPLAY * p_display)
{
        /* Call GUIX's 565RGB color format display driver setup routine.
         * 'guix_buffer_toggle_565rgb' is a function pointer to the user-defined driver that toggles the framebuffer. */
        _gx_display_driver_565rgb_setup(p_display, GX_NULL, guix_buffer_toggle_565rgb);
        p_display->gx_display_handle =    0;

        /* Initialize OLED. */
        OLED_Init_128128_SSD1351();

        /* Fill screen with Colored Bars for verification of initialization. */
        OLED_FillScreen_ColorBars();

        return GX_SUCCESS;
}

void guix_buffer_toggle_565rgb(GX_CANVAS * p_canvas, GX_RECTANGLE * p_dirty )
{
    FSP_PARAMETER_NOT_USED(p_dirty);
    FSP_PARAMETER_NOT_USED(p_canvas);

    /* Translate [565RGB: RRRRRGGGGGGBBBBB] into [6R: 00RRRRRR, 6G: 00GGGGGG, 6B: 00BBBBBB] */
    Convert_FB_565rgb_666rgb18();

    /* Send FB to OLED */
    OLED_Send_FB_RGB();

}
