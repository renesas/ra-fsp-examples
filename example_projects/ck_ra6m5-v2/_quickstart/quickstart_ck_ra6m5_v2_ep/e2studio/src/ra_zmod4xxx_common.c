/***********************************************************************************************************************
* Copyright (c) 2023 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/
/***********************************************************************************************************************
 * File Name    : ra_zmod4xxx_common.c
 * Description  : Contains data structures and function definitions of ZMOD4XXX sensor
 **********************************************************************************************************************/

#include <ra_hs3001.h>
#include "hal_data.h"
#include "ra_zmod4xxx_common.h"
#include "common_utils.h"
#include "sensor_thread.h"
#include "oaq_thread0.h"

volatile demo_callback_status_t  g_i2c_callback_status;
volatile demo_callback_status_t  g_irq_callback_status;
volatile demo_callback_status_t  g_i2c_callback_status1;
volatile demo_callback_status_t  g_irq_callback_status1;
volatile demo_callback_status_t  g_i2c_callback_status2;
volatile demo_callback_status_t  g_irq_callback_status2;


/**********************************************************************************************************************
 * Function Name: g_zmod4xxx_sensor0_quick_setup
 * Description  : Quick setup for g_zmod4xxx_sensor 0.
 * Return Value : .
 *********************************************************************************************************************/
void g_zmod4xxx_sensor0_quick_setup(void)
{
    fsp_err_t err;

    /* Open ZMOD4XXX sensor instance, this must be done before calling any ZMOD4XXX API */
    err = g_zmod4xxx_sensor0.p_api->open (g_zmod4xxx_sensor0.p_ctrl, g_zmod4xxx_sensor0.p_cfg);
    if (err != FSP_SUCCESS)
    {
        APP_PRINT("\r\nZMOD4410 sensor setup failed:%d\r\n", err);
        APP_ERR_TRAP(err);
    }
    else
    {
        APP_PRINT("\r\nZMOD4410 sensor setup success\r\n");
    }
}
/**********************************************************************************************************************
 End of function g_zmod4xxx_sensor0_quick_setup
 *********************************************************************************************************************/


#if 0
/* Quick setup for g_zmod4xxx_sensor 1. */
void g_zmod4xxx_sensor1_quick_setup(void)
{
    fsp_err_t err;

    /* Open ZMOD4XXX sensor instance, this must be done before calling any ZMOD4XXX API */
    err = g_zmod4xxx_sensor1.p_api->open(g_zmod4xxx_sensor1.p_ctrl, g_zmod4xxx_sensor1.p_cfg);
    APP_PRINT ("\r\nTask zmod4510 sensor setup Successfully:%d\r\n",err);
}
#endif

/**********************************************************************************************************************
 * Function Name: g_zmod4xxx_sensor2_quick_setup
 * Description  : Quick setup for g_zmod4xxx_sensor 2.
 * Return Value : .
 *********************************************************************************************************************/
void g_zmod4xxx_sensor2_quick_setup(void)
{
    fsp_err_t err;

    /* Open ZMOD4XXX sensor instance, this must be done before calling any ZMOD4XXX API */
    err = g_zmod4xxx_sensor2.p_api->open (g_zmod4xxx_sensor2.p_ctrl, g_zmod4xxx_sensor2.p_cfg);
    if (err != FSP_SUCCESS)
    {
        APP_PRINT("\r\nZMOD4510 sensor setup failed:%d\r\n", err);
        APP_ERR_TRAP(err);
    }
    else
    {
        APP_PRINT("\r\nZMOD4510 sensor setup success\r\n");
    }
}
/**********************************************************************************************************************
 End of function g_zmod4xxx_sensor2_quick_setup
 *********************************************************************************************************************/



/**********************************************************************************************************************
 * Function Name: zmod4xxx_comms_i2c0_callback
 * Description  : ZMOD4410 I2C callback
 * Argument     : p_args
 * Return Value : .
 *********************************************************************************************************************/
void zmod4xxx_comms_i2c0_callback(rm_zmod4xxx_callback_args_t * p_args)
{
    if (RM_ZMOD4XXX_EVENT_SUCCESS == p_args->event)
    {
        g_i2c_callback_status = DEMO_CALLBACK_STATUS_SUCCESS;
    }
    else if (RM_ZMOD4XXX_EVENT_MEASUREMENT_COMPLETE == p_args->event)
    {
        g_i2c_callback_status = DEMO_CALLBACK_STATUS_SUCCESS;
    }
    else
    {
        g_i2c_callback_status = DEMO_CALLBACK_STATUS_REPEAT;
    }

}


/**********************************************************************************************************************
 * Function Name: zmod4xxx_comms_i2c1_callback
 * Description  : ZMOD4510 I2C callback.
 * Argument     : p_args
 * Return Value : .
 *********************************************************************************************************************/
void zmod4xxx_comms_i2c1_callback(rm_zmod4xxx_callback_args_t * p_args)
{
    if (RM_ZMOD4XXX_EVENT_SUCCESS == p_args->event)
    {
        g_i2c_callback_status1 = DEMO_CALLBACK_STATUS_SUCCESS;
    }
    else if (RM_ZMOD4XXX_EVENT_MEASUREMENT_COMPLETE == p_args->event)
    {
        g_i2c_callback_status1 = DEMO_CALLBACK_STATUS_SUCCESS;
    }
    else
    {
        g_i2c_callback_status1 = DEMO_CALLBACK_STATUS_REPEAT;
    }

}
/**********************************************************************************************************************
 End of function zmod4xxx_comms_i2c1_callback
 *********************************************************************************************************************/



/**********************************************************************************************************************
 * Function Name: zmod4xxx_comms_i2c2_callback
 * Description  : ZMOD4510 I2C callback.
 * Argument     : p_args
 * Return Value : .
 *********************************************************************************************************************/
void zmod4xxx_comms_i2c2_callback(rm_zmod4xxx_callback_args_t * p_args)
{
    if (RM_ZMOD4XXX_EVENT_SUCCESS == p_args->event)
    {
        g_i2c_callback_status2 = DEMO_CALLBACK_STATUS_SUCCESS;
    }
    else if (RM_ZMOD4XXX_EVENT_MEASUREMENT_COMPLETE == p_args->event)
    {
        g_i2c_callback_status2 = DEMO_CALLBACK_STATUS_SUCCESS;
    }
    else
    {
        g_i2c_callback_status2 = DEMO_CALLBACK_STATUS_REPEAT;
    }

}
/**********************************************************************************************************************
 End of function zmod4xxx_comms_i2c2_callback
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: zmod4xxx_irq0_callback
 * Description  : ZMOD4410 interrupt callback.
 * Argument     : p_args
 * Return Value : .
 *********************************************************************************************************************/
void zmod4xxx_irq0_callback(rm_zmod4xxx_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);

    g_irq_callback_status = DEMO_CALLBACK_STATUS_SUCCESS;

}
/**********************************************************************************************************************
 End of function zmod4xxx_irq0_callback
 *********************************************************************************************************************/


/* ZMOD4510 interrupt callback */
/**********************************************************************************************************************
 * Function Name: zmod4xxx_irq15_callback
 * Description  : ZMOD4510 interrupt callback.
 * Argument     : p_args
 * Return Value : .
 *********************************************************************************************************************/
void zmod4xxx_irq15_callback(rm_zmod4xxx_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);

    g_irq_callback_status1 = DEMO_CALLBACK_STATUS_SUCCESS;

}
/**********************************************************************************************************************
 End of function zmod4xxx_irq15_callback
 *********************************************************************************************************************/



