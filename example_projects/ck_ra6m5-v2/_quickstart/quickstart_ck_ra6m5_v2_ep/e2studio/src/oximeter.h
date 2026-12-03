/***********************************************************************************************************************
* Copyright (c) 2023 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/
/**********************************************************************************************************************
 * File Name    : oximeter.h
 * Version      : .
 * Description  : .
 *********************************************************************************************************************/


#ifndef OXIMETER_H_
#define OXIMETER_H_

#include <stdint.h>
#include "SPO2/SPO2.h"

#define LOW_AC_PERSIST (10)

#define BUSY                (1)
#define NOT_BUSY            (0)
#define DEMO_MODE           (0)
#define CALIBRATION_MODE    (1)
#define BUSY                (1)
#define NOT_BUSY            (0)
#define POWER_ON_PIN        (BSP_IO_PORT_01_PIN_07)


#define PROX_DELAY               (100)
#define SAMPLES_TO_SKIP_FOR_UART (0)

extern uint8_t mode;
extern uint8_t no_disp_spo2;

#define MEAS_PS             (1)


extern struct oxim ox;
extern void defaultConfig (struct oxim *_ox, struct ob1203 *_ob); //populate the default settings here
extern void ob1203_spo2_main (struct oxim * _ox, struct spo2 * _sp, struct ob1203 * _ob);
extern void main_init (struct oxim * _ox, struct spo2 * _sp, struct ob1203 * _ob);
extern void proxEvent (void);
extern void dataEvent (void);
extern void IRQ_Disable (void);
extern void IRQ_Enable (void);

extern void switch_mode (struct oxim *_ox, struct ob1203 *_ob, struct spo2 *_sp, uint8_t prox_bio_mode);
extern void reset_oximeter_params (struct oxim *_ox);

extern void get_sensor_data (struct oxim *_ox, struct ob1203 *_ob, struct spo2 *_sp);

extern void setup_calibration_mode (void);
extern void delayMicroseconds (uint32_t us);
extern void do_segger_print (struct oxim * _ox,struct spo2 * _sp);
#endif /* OXIMETER_H_ */
