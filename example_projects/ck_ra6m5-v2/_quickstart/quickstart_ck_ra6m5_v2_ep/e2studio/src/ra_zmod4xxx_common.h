/***********************************************************************************************************************
* Copyright (c) 2023 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/
/***********************************************************************************************************************
 * File Name    : RA_ZMOD4XXX_Common.h
 * Description  : Contains data structures and function declarations of ZMOD4XXX sensor
 **********************************************************************************************************************/


#include "zmod_thread.h"
#include "common_init.h"

#ifndef RA_ZMOD4XXX_COMMON_H_
#define RA_ZMOD4XXX_COMMON_H_

#define DEMO_IRQ_ENABLE (1)

typedef enum e_demo_sequence
{
    DEMO_SEQUENCE_1 = (1),
    DEMO_SEQUENCE_2,
    DEMO_SEQUENCE_3,
    DEMO_SEQUENCE_4,
    DEMO_SEQUENCE_5,
    DEMO_SEQUENCE_6,
    DEMO_SEQUENCE_7,
    DEMO_SEQUENCE_8,
    DEMO_SEQUENCE_9,
} demo_sequence_t;

typedef enum e_demo_callback_status
{
    DEMO_CALLBACK_STATUS_WAIT = (0),
    DEMO_CALLBACK_STATUS_SUCCESS,
    DEMO_CALLBACK_STATUS_REPEAT,
} demo_callback_status_t;

/* Quick setup for g_zmod4xxx_sensor 0. */
extern void g_zmod4xxx_sensor0_quick_setup (void);
/* Quick setup for g_zmod4xxx_sensor 1. */
extern void g_zmod4xxx_sensor1_quick_setup (void);
/* Quick setup for g_zmod4xxx_sensor 2. */
extern void g_zmod4xxx_sensor2_quick_setup (void);

extern void start_iaq_1st_gen_demo (void);
extern void start_oaq_no2_o3_demo (void);
extern bool_t r_zmod4410_get_sensing_status (st_sensorsZmod4410_t *p_data);
extern void g_comms_i2c_bus2_quick_setup(void);

void zmod4xxx_comms_i2c1_callback(rm_zmod4xxx_callback_args_t * p_args);

extern volatile demo_callback_status_t  g_i2c_callback_status;
extern volatile demo_callback_status_t  g_irq_callback_status;

extern volatile demo_callback_status_t  g_i2c_callback_status1;
extern volatile demo_callback_status_t  g_irq_callback_status1;

extern volatile demo_callback_status_t  g_i2c_callback_status2;
extern volatile demo_callback_status_t  g_irq_callback_status2;


#endif /* RA_ZMOD4XXX_COMMON_H_ */
