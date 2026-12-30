/***********************************************************************************************************************
 * File Name    : usbx_hcdc_acm_example_app.c
 * Description  : Example application layer for the USBX HCDC ACM EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - usbx_hcdc_acm_thread_entry.c calls a single function: usbx_hcdc_acm_example_app_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "usbx_hcdc_acm_ep.h"
#include "usbx_hcdc_acm_example_app.h"
#include "ux_api.h"
#include "ux_host_class_cdc_acm.h"

/* Private variables */
static UX_HOST_CLASS_CDC_ACM * sp_cdc_acm = UX_NULL;
static ULONG s_write_actual_length = RESET_VALUE;
static ULONG s_read_actual_length = RESET_VALUE;
static uint8_t s_read_buf[MAX_PACKET_SIZE] = {RESET_VALUE};
static uint8_t s_write_buf[DATA_LEN] = {RESET_VALUE};
static uint32_t s_ux_pool_memory[MEMPOOL_SIZE/BYTES_PER_WORD];
static bool s_usbx_system_initialized = false;
static bool s_usbx_host_stack_initialized = false;
static bool s_usb_opened = false;

/* Private function */
static UINT ux_host_usr_event_notification(ULONG event, UX_HOST_CLASS * host_class, VOID * instance);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the USBX HCDC ACM example application.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void usbx_hcdc_acm_example_app_run(void)
{
    UINT status = UX_SUCCESS;
    fsp_err_t err = FSP_SUCCESS;
    ULONG actual_flags = RESET_VALUE;
    uint16_t count = RESET_VALUE;

    /* Wait for the terminal thread to be ready before printing */
    term_thread_init_check();

    /* Print the EP banner and info */
    term_print_data(TERM_OP_MSG_BANNER, RESET_VALUE, NULL);

    /* Initialize USBX system */
    status = ux_system_initialize(s_ux_pool_memory, MEMPOOL_SIZE, UX_NULL, RESET_VALUE);
    if (UX_SUCCESS != status)
    {
        PRINT_ERR_STR("ux_system_initialize API failed");
        ERROR_TRAP(status);
        return;
    }
    s_usbx_system_initialized = true;
    PRINT_INFO_STR("USBX system initialized successfully");

    /* Initialize USBX host stack */
    status = ux_host_stack_initialize(ux_host_usr_event_notification);
    if (UX_SUCCESS != status)
    {
        PRINT_ERR_STR("ux_host_stack_initialize API failed");
        ERROR_TRAP(status);
        return;
    }
    s_usbx_host_stack_initialized = true;
    PRINT_INFO_STR("USBX host stack initialized successfully");

    /* Open USB driver */
    err = usb_init();
    if (FSP_SUCCESS != err)
    {
        PRINT_ERR_STR("usb_init failed");
        ERROR_TRAP(err);
        return;
    }
    s_usb_opened = true;
    PRINT_INFO_STR("USB driver opened successfully");

    /* Fill the write buffer */
    for (count = RESET_VALUE; count < DATA_LEN; count++)
    {
        s_write_buf[count] = (uint8_t)count;
    }

    while (true)
    {
        /* Retrieves event flags from the specified event flags group */
        tx_event_flags_get(&g_cdcacm_activate_event_flags0, CDCACM_FLAG, TX_OR, &actual_flags, TX_WAIT_FOREVER);
        if (UX_NULL != sp_cdc_acm)
        {
            /* Read the data from device */
            status = ux_host_class_cdc_acm_read(sp_cdc_acm, s_read_buf, READ_LEN, &s_read_actual_length);
            if (UX_SUCCESS != status)
            {
                PRINT_ERR_STR("ux_host_class_cdc_acm_read API failed");
                ERROR_TRAP(status);
            }

            /* Print data received from peripheral device */
            PRINT_INFO_STR("USBX HCDC received a data request from USBX PCDC");

            /* Send the data to device */
            status = ux_host_class_cdc_acm_write(sp_cdc_acm, s_write_buf, DATA_LEN, &s_write_actual_length);
            if (UX_SUCCESS != status)
            {
                PRINT_ERR_STR("ux_host_class_cdc_acm_write API failed");
                ERROR_TRAP(status);
            }

            /* Clear the buffer */
            memset(s_read_buf, RESET_VALUE, sizeof(s_read_buf));

            /* Read loop-back data from USBX PCDC */
            status = ux_host_class_cdc_acm_read(sp_cdc_acm, s_read_buf, DATA_LEN, &s_read_actual_length);
            if (UX_SUCCESS != status)
            {
                PRINT_ERR_STR("ux_host_class_cdc_acm_read API failed");
                ERROR_TRAP(status);
            }

            /* Print loop-back reception status */
            PRINT_INFO_STR("Loop-back data received from USBX PCDC");

            /* Compare loop-back data */
            if (0U == (memcmp(s_read_buf, s_write_buf, DATA_LEN)))
            {
                PRINT_INFO_STR("USBX HCDC data compared successfully");
            }
            else
            {
                PRINT_ERR_STR("USBX HCDC data received is incorrect");
                status = UX_ERROR;
                ERROR_TRAP(status);
            }

            /* Wait time is provided here to print data through terminal thread framework */
            tx_thread_sleep(WAIT_TIME);
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     This function un-initializes the USB module, USBX Host stack, and USBX system.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void usbx_hcdc_acm_uninit(void)
{
    fsp_err_t err = FSP_SUCCESS;
    UINT status = UX_SUCCESS;

    if (s_usb_opened)
    {
        err = usb_uninit();
        if ((FSP_SUCCESS == err) || (FSP_ERR_USB_NOT_OPEN == err))
        {
            s_usb_opened = false;
        }
    }

    if (s_usbx_host_stack_initialized)
    {
        status = ux_host_stack_uninitialize();
        if (UX_SUCCESS == status)
        {
            s_usbx_host_stack_initialized = false;
        }
    }

    if (s_usbx_system_initialized)
    {
        status = ux_system_uninitialize();
        if (UX_SUCCESS == status)
        {
            s_usbx_system_initialized = false;
        }
    }
}

/*******************************************************************************************************************//**
 * @brief     This function handles USB host device insertion and removal events.
 * @param[in] event                     USB host event.
 * @param[in] host_class                Pointer to the USB host class.
 * @param[in] instance                  Pointer to the USB host class instance.
 * @retval    UX_SUCCESS                Event handled successfully.
 **********************************************************************************************************************/
static UINT ux_host_usr_event_notification(ULONG event, UX_HOST_CLASS * host_class, VOID * instance)
{
    if (_ux_utility_memory_compare(_ux_system_host_class_cdc_acm_name, host_class,
                                   _ux_utility_string_length_get(_ux_system_host_class_cdc_acm_name)) == UX_SUCCESS)
    {
        /* Check if there is a device insertion */
        if (UX_FSP_DEVICE_INSERTION == event)
        {
            sp_cdc_acm = (UX_HOST_CLASS_CDC_ACM *)instance;

            /* Check interface data class */
            if (sp_cdc_acm->ux_host_class_cdc_acm_interface->ux_interface_descriptor.bInterfaceClass !=
                UX_HOST_CLASS_CDC_DATA_CLASS)
            {
                if (UX_NULL != sp_cdc_acm->ux_host_class_cdc_acm_next_instance)
                {
                    /* It seems the DATA class is on the second interface. Or we hope */
                    sp_cdc_acm = sp_cdc_acm->ux_host_class_cdc_acm_next_instance;

                    /* Check again this interface, if this is not the data interface, we give up */
                    if (sp_cdc_acm->ux_host_class_cdc_acm_interface->ux_interface_descriptor.bInterfaceClass !=
                        UX_HOST_CLASS_CDC_DATA_CLASS)
                    {
                        /* We did not find a proper data interface */
                        sp_cdc_acm = UX_NULL;
                    }
                }
                else
                {
                    sp_cdc_acm = UX_NULL;
                }
            }

            if (UX_NULL != sp_cdc_acm)
            {
                /* This sets or clears event flags in an event flags group */
                tx_event_flags_set(&g_cdcacm_activate_event_flags0, CDCACM_FLAG, TX_OR);
            }
        }

        /* Check if there is a device removal */
        else if (UX_FSP_DEVICE_REMOVAL == event)
        {
            /* This sets or clears event flags in an event flags group */
            tx_event_flags_set(&g_cdcacm_activate_event_flags0, ~CDCACM_FLAG, TX_AND);
            sp_cdc_acm = UX_NULL;
        }
        else
        {
            /* Do nothing */
        }
    }
    return UX_SUCCESS;
}
