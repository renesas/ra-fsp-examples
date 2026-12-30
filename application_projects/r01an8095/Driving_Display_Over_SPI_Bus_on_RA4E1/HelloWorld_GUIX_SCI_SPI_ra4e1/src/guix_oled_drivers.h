/***********************************************************************************************************************
 * File Name    : guix_oled_drivers.h
 * Description  : Contains data and functions used in guix_oled_drivers.c and system_thread_entry.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#ifndef GUIX_OLED_DRIVERS_H_
#define GUIX_OLED_DRIVERS_H_

#include "./guix_gen/hello_world_resources.h"
#include "./guix_gen/hello_world_specifications.h"
#include "oled_drivers.h"

void guix_init(void);
void ra_gd_canvas_memory_init (GX_CANVAS *);
UINT ra_gd_setup(GX_DISPLAY *);
void guix_buffer_toggle_565rgb(GX_CANVAS *, GX_RECTANGLE *);


#endif /* GUIX_OLED_DRIVERS_H_ */
