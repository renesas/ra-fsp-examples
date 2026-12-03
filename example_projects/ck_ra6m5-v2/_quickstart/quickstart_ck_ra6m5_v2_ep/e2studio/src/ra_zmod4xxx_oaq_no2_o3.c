/***********************************************************************************************************************
* Copyright (c) 2023 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/
/***********************************************************************************************************************
 * File Name    : RA_ZMOD4XXX_OAQ1stGen.c
 * Description  : Contains data structures and function definitions
 **********************************************************************************************************************/


#include "hal_data.h"
#include "ra_zmod4xxx_common.h"
#include "sensor_thread.h"
#include "oaq_thread0.h"
#include "common_utils.h"

static demo_sequence_t  sequence = DEMO_SEQUENCE_1;
volatile float32_t      gs_demo_air_quality;
rm_zmod4xxx_raw_data_t  oaq_raw_data;

/**********************************************************************************************************************
 * Function Name: start_oaq_no2_o3_demo
 * Description  : .
 * Return Value : .
 *********************************************************************************************************************/
void start_oaq_no2_o3_demo(void)
{
    fsp_err_t err;

    rm_zmod4xxx_no2_o3_data_t zmod4xxx_data;

    char_t flt_oaq_str1[20] = {RESET_VALUE};

    switch (sequence)
    {
        case DEMO_SEQUENCE_1 :
        {
            /* Clear status */
            g_i2c_callback_status1 = DEMO_CALLBACK_STATUS_WAIT;
#if DEMO_IRQ_ENABLE
            g_irq_callback_status1 = DEMO_CALLBACK_STATUS_WAIT;
#endif
            /* Start measurement */
            err = g_zmod4xxx_sensor2.p_api->measurementStart(g_zmod4xxx_sensor2.p_ctrl);
            if (FSP_SUCCESS == err)
            {
                sequence = DEMO_SEQUENCE_2;
            }
            else
            {
                APP_PRINT ("\r\nTask zmod4510 task measurement failed in seq 1:%d\r\n",err);
            }
            break;
        }
        case DEMO_SEQUENCE_2 :
        {
            /* Check I2C callback status */
            switch (g_i2c_callback_status2)
            {
                case DEMO_CALLBACK_STATUS_WAIT :
                    break;
                case DEMO_CALLBACK_STATUS_SUCCESS :
                    sequence= DEMO_SEQUENCE_3;
                    break;
                case DEMO_CALLBACK_STATUS_REPEAT :
                    sequence = DEMO_SEQUENCE_1;
                    break;
                default :
                    APP_PRINT ("\r\nTask zmod4510 task delete in seq 2:%d\r\n",err);
                    break;
            }

            /* Wait 10ms */
            vTaskDelay(10);
            break;
        }


#if DEMO_IRQ_ENABLE
        case DEMO_SEQUENCE_3 :
        {
            /* Check IRQ callback status */
            switch (g_irq_callback_status1)
            {
                case DEMO_CALLBACK_STATUS_WAIT :
                    break;
                case DEMO_CALLBACK_STATUS_SUCCESS :
                    sequence = DEMO_SEQUENCE_5;
                    break;
                default :
                    break;
            }
            vTaskDelay(10);
        }
        break;
#else
        case DEMO_SEQUENCE_3 :
        {
            /* Clear status */
            g_i2c_callback_status2 = DEMO_CALLBACK_STATUS_WAIT;

            /* Get status */
            err = g_zmod4xxx_sensor2.p_api->statusCheck(g_zmod4xxx_sensor1.p_ctrl);
            if (FSP_SUCCESS == err)
            {
                sequence = DEMO_SEQUENCE_4;
            }
            else
            {
            }
            break;
        }
        case DEMO_SEQUENCE_4 :
        {
            /* Check I2C callback status */
            switch (g_i2c_callback_status2)
            {
                case DEMO_CALLBACK_STATUS_WAIT :
                    break;
                case DEMO_CALLBACK_STATUS_SUCCESS :
                    sequence = DEMO_SEQUENCE_5;
                    break;
                case DEMO_CALLBACK_STATUS_REPEAT :
                    sequence = DEMO_SEQUENCE_3;
                    break;
                default :
                    break;
            }


            vTaskDelay(50);/* Wait 50ms */
            break;
        }
#endif
        case DEMO_SEQUENCE_5 :
        {
            /* Clear status */
            g_i2c_callback_status2 = DEMO_CALLBACK_STATUS_WAIT;

            /* Read data */
            err = g_zmod4xxx_sensor2.p_api->read(g_zmod4xxx_sensor2.p_ctrl, &oaq_raw_data);
            if (FSP_SUCCESS == err)
            {
                sequence = DEMO_SEQUENCE_6;
            }
            else
            {
                sequence = DEMO_SEQUENCE_3;
                APP_PRINT ("\r\nTask zmod4510 task read failed in seq 5:%d\r\n",err);
            }
            break;
        }
        case DEMO_SEQUENCE_6 :
        {
            /* Check I2C callback status */
            switch (g_i2c_callback_status2)
            {
                case DEMO_CALLBACK_STATUS_WAIT :
                    break;
                case DEMO_CALLBACK_STATUS_SUCCESS :
                    sequence = DEMO_SEQUENCE_7;
                    break;
                case DEMO_CALLBACK_STATUS_REPEAT :
                    sequence = DEMO_SEQUENCE_5;
                    break;
                default :
                    APP_PRINT ("\r\nTask zmod4510 task delete in seq 6:%d\r\n",err);
                    break;
            }
            vTaskDelay(10); /* Wait 10ms */
            break;
        }
        case DEMO_SEQUENCE_7 :
        {
            /* Calculate data */
            err = g_zmod4xxx_sensor2.p_api->no2O3DataCalculate
                    (g_zmod4xxx_sensor2.p_ctrl, &oaq_raw_data, &zmod4xxx_data);
            if (FSP_SUCCESS == err)
            {
                sequence = DEMO_SEQUENCE_1;
                /* Set data */
                gs_demo_air_quality     = zmod4xxx_data.epa_aqi;
                print_float(flt_oaq_str1, sizeof(flt_oaq_str1), gs_demo_air_quality);
                APP_PRINT("\n ZMOD4510 OAQ DATA \r\n OAQ = %s \r\n",flt_oaq_str1);
            }
            else if (FSP_ERR_SENSOR_IN_STABILIZATION == err)
            {
                sequence = DEMO_SEQUENCE_1;
            }
            else
            {
                APP_PRINT ("\r\nTask zmod4510 task delete in seq 7:%d\r\n", err);
            }

            /* Delay required time */
            vTaskDelay(10);
            break;
        }


        default :
        {
            APP_PRINT ("\r\nTask zmod4510 task delete in default case:%d\r\n",err);
            break;
        }
    }
}
/**********************************************************************************************************************
 End of function start_oaq_no2_o3_demo
 *********************************************************************************************************************/


