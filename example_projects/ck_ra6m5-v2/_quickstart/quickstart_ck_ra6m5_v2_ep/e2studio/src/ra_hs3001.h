/***********************************************************************************************************************
* Copyright (c) 2023 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/
/**********************************************************************************************************************
 * File Name    : RA_HS3001.h
 * Version      : .
 * Description  : .
 *********************************************************************************************************************/

#ifndef RA_HS3001_H_
#define RA_HS3001_H_

/*
 * RA_HS3001.h
 *
 *  Created on: 16-Dec-2021
 *      Author: 26879
 */

/* See Developer Assistance in the project */
extern void g_comms_i2c_bus0_quick_setup (void);
extern void g_comms_i2c_bus1_quick_setup(void);

/* Quick setup for g_hs300x_sensor0.
 * - g_comms_i2c_bus0 must be setup before calling this function
 *     (See Developer Assistance -> g_hs300x_sensor0 -> g_comms_i2c_device1 -> g_comms_i2c_bus0 -> Quick Setup).
 */

extern void g_hs300x_sensor0_quick_setup (void);
extern void hs3001_get (void);

#endif
