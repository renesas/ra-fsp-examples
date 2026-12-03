/***********************************************************************************************************************
 * File Name    : usb_composite_ep.c
 * Description  : Contains data structures and functions used in usb_composite_ep.c.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "usb_composite_ep.h"

/* Global variables */
volatile bool g_err_flag = false;

/* Configuration and instance of the custom block media used by the USB PMSC module */
const rm_block_media_cfg_t g_rm_block_media_cfg =
{
    .p_extend = NULL,
    .p_callback = r_usb_pmsc_block_media_event_callback,
    .p_context = NULL,
};

rm_block_media_instance_t g_rm_block_media =
{
    .p_api = &g_rm_block_media_on_user_media,
    .p_ctrl = NULL,
    .p_cfg = &g_rm_block_media_cfg,
};

/* Private variable */
static bool s_usb_opened = false;

/*******************************************************************************************************************//**
 * @brief     This function opens the USB module.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Opened successfully.
 * @retval    Any other error codes     Failed to open.
 **********************************************************************************************************************/
fsp_err_t usb_init(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Open the USB module */
    err = R_USB_Open(&g_basic_ctrl, &g_basic_cfg);
    if (FSP_SUCCESS == err)
    {
        s_usb_opened = true;
    }

    return err;
}

/*******************************************************************************************************************//**
 * @brief      This function requests a USB read.
 * @param[in]  p_api_ctrl                Pointer to the control structure.
 * @param[out] p_buf                     Pointer to the buffer storing the data read.
 * @param[in]  size                      Number of bytes to read.
 * @param[in]  destination               USB device class used for the read.
 * @retval     FSP_SUCCESS               Requested successfully.
 * @retval     Any other error codes     Failed to request.
 **********************************************************************************************************************/
fsp_err_t usb_read(usb_ctrl_t * const p_api_ctrl, uint8_t * p_buf, uint32_t size, uint8_t destination)
{
    fsp_err_t err = FSP_SUCCESS;

    err = R_USB_Read(p_api_ctrl, p_buf, size, destination);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function requests a USB write.
 * @param[in] p_api_ctrl                Pointer to the control structure.
 * @param[in] p_buf                     Pointer to the buffer storing the data to write.
 * @param[in] size                      Number of bytes to write.
 * @param[in] destination               USB device class used for the write.
 * @retval    FSP_SUCCESS               Requested successfully.
 * @retval    Any other error codes     Failed to request.
 **********************************************************************************************************************/
fsp_err_t usb_write(usb_ctrl_t * const p_api_ctrl, uint8_t const * const p_buf, uint32_t size, uint8_t destination)
{
    fsp_err_t err = FSP_SUCCESS;

    err = R_USB_Write(p_api_ctrl, p_buf, size, destination);

    return err;
}

/*******************************************************************************************************************//**
 * @brief      This function gets the data of a USB class request from the host.
 * @param[in]  p_api_ctrl               Pointer to the control structure.
 * @param[out] p_buf                    Pointer to the buffer storing the data of the class request.
 * @param[in]  size                     Number of bytes to get.
 * @retval     FSP_SUCCESS              Got successfully.
 * @retval     Any other error codes    Failed to get.
 **********************************************************************************************************************/
fsp_err_t usb_control_data_get(usb_ctrl_t * const p_api_ctrl, uint8_t * p_buf, uint32_t size)
{
    fsp_err_t err = FSP_SUCCESS;

    err = R_USB_PeriControlDataGet(p_api_ctrl, p_buf, size);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function sets the data of a USB class request to the host.
 * @param[in] p_api_ctrl                Pointer to the control structure.
 * @param[in] p_buf                     Pointer to the buffer storing the data of the class request.
 * @param[in] size                      Number of bytes to set.
 * @retval    FSP_SUCCESS               Set successfully.
 * @retval    Any other error codes     Failed to set.
 **********************************************************************************************************************/
fsp_err_t usb_control_data_set(usb_ctrl_t * const p_api_ctrl, uint8_t * p_buf, uint32_t size)
{
    fsp_err_t err = FSP_SUCCESS;

    err = R_USB_PeriControlDataSet(p_api_ctrl, p_buf, size);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function sets the status stage response of a USB class request.
 * @param[in] p_api_ctrl                Pointer to the control structure.
 * @param[in] status                    Status stage response (ACK or STALL).
 * @retval    FSP_SUCCESS               Set successfully.
 * @retval    Any other error codes     Failed to set.
 **********************************************************************************************************************/
fsp_err_t usb_control_status_set(usb_ctrl_t * const p_api_ctrl, usb_setup_status_t status)
{
    fsp_err_t err = FSP_SUCCESS;

    err = R_USB_PeriControlStatusSet(p_api_ctrl, status);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function toggles the on-board LED and waits for the user to observe the state change.
 * @param[in] None.
 * @retval    FSP_SUCCESS               Toggled successfully.
 * @retval    Any other error codes     Failed to toggle.
 **********************************************************************************************************************/
fsp_err_t led_toggle(void)
{
    fsp_err_t err = FSP_SUCCESS;
    bsp_io_level_t pin_level = BSP_IO_LEVEL_LOW;
    bsp_io_port_pin_t led_pin = (bsp_io_port_pin_t)g_bsp_leds.p_leds[RESET_VALUE];

    /* Read the LED pin level */
    err = R_IOPORT_PinRead(&g_ioport_ctrl, led_pin, &pin_level);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Toggle on-board LED when the host sets or changes the control line state */
    pin_level = (BSP_IO_LEVEL_LOW == pin_level) ? BSP_IO_LEVEL_HIGH : BSP_IO_LEVEL_LOW;

    /* Write the toggled level to the LED pin */
    err = R_IOPORT_PinWrite(&g_ioport_ctrl, led_pin, pin_level);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Delay for the user to observe the LED state change */
    R_BSP_SoftwareDelay(TOGGLE_DELAY, BSP_DELAY_UNITS_MILLISECONDS);

    return err;
}

/*******************************************************************************************************************//**
 * @brief     This function closes the USB module if it is opened.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void usb_deinit(void)
{
    /* Close the USB module only if it is opened */
    if (s_usb_opened)
    {
        R_USB_Close(&g_basic_ctrl);
        s_usb_opened = false;
    }
}

/*******************************************************************************************************************//**
 * @brief      This function waits for a USB event sent by the callback to the queue.
 * @param[out] pp_event                 Pointer to the variable storing the pointer to the received USB event.
 * @retval     FSP_SUCCESS              Received successfully.
 * @retval     FSP_ERR_ABORTED          Failed to receive the USB event from the queue.
 **********************************************************************************************************************/
fsp_err_t queue_receive(usb_event_info_t ** pp_event)
{
    if (pdTRUE != xQueueReceive(g_event_queue, pp_event, portMAX_DELAY))
    {
        return FSP_ERR_ABORTED;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief     This function is a callback for USB Composite module.
 * @param[in] p_event_info              Pointer to the USB event information.
 * @param[in] handler                   Handle to the calling task.
 * @param[in] on_off                    USB on/off state.
 * @retval    None.
 **********************************************************************************************************************/
void usb_composite_callback(usb_event_info_t * p_event_info, usb_hdl_t handler, usb_onoff_t on_off)
{
    FSP_PARAMETER_NOT_USED(handler);
    FSP_PARAMETER_NOT_USED(on_off);

    /* Send the received event to the queue */
    if (pdTRUE != xQueueSend(g_event_queue, (const void *)&p_event_info, (TickType_t)(RESET_VALUE)))
    {
        g_err_flag = true;
    }
}
