/***********************************************************************************************************************
 * File Name    : i2c.h
 * Description  : Contains functions declarations
 ***********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2023 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#ifndef I2C_H
#define I2C_H


#define DEL (NOP(); NOP(); NOP(); NOP();)

/* I2C write */
fsp_err_t i2c_w(uint8_t addr, uint8_t reg, uint8_t *val, char num);

/* I2C read */
fsp_err_t i2c_r(uint8_t addr, uint8_t reg, uint8_t *val, char num);

/* Start user code for function. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
#endif
