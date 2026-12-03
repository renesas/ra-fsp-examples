/***********************************************************************************************************************
* Copyright (c) 2023 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/
/**********************************************************************************************************************
 * File Name    : RmcI2C.h
 * Description  : Contains data structures and function declarations
 **********************************************************************************************************************/

#ifndef RMCI2C_H_
#define RMCI2C_H_

#include "hal_data.h"

extern void RmComDevice_init (void);
extern void ICM20948_Sensor_init ();
extern void RmComDevice_init_Icm (void);

extern void delay_Microseconds (uint32_t us);
extern void _delay (uint32_t ms);

extern void icm_comms_i2c_callback (rm_comms_callback_args_t *p_args);
extern fsp_err_t icp_rmcom_i2c_r (uint8_t reg, uint8_t *val, uint8_t num);
extern fsp_err_t icp_rmcom_i2c_w (uint8_t reg, uint8_t *val, uint8_t num);
extern void icp_comms_i2c_callback (rm_comms_callback_args_t *p_args);
extern void ms_delay (uint32_t ms);
extern void delay_microseconds (uint32_t us);
extern void rmcomdevice_init_icm ();
extern fsp_err_t rmcom_i2c_r (uint8_t reg, uint8_t *val, uint8_t num);
extern fsp_err_t rmcom_i2c_w (uint8_t reg, uint8_t *val, uint8_t num);

#endif /* RMCI2C_H_ */
