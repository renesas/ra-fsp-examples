/***********************************************************************************************************************
 * File Name    : kint_example_app.c
 * Description  : Example application layer for the KINT EP.
 *                - All printing via printf (routed to UART via user stdio library).
 *                - hal_entry.c calls a single function: kint_example_app_run().
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include <stdio.h>
#include "console/uart_console.h"
#include "kint_example_app.h"

/* Private functions */
static void process_row_identification(uint8_t kint_pin);
static void handle_error(fsp_err_t err, const char * err_str);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the KINT example application.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void kint_example_app_run(void)
{
    fsp_err_t err = FSP_SUCCESS;
    fsp_pack_version_t version = {RESET_VALUE};
    uint32_t captured_kint_sig = RESET_VALUE;

    /* Get FLEX pack version information */
    R_FSP_VersionGet(&version);

    uint32_t status = uart_console_init();
    if (FSP_SUCCESS != status)
    {
        return;     /* UART failed to open - cannot print anything */
    }

    /* Example project information printed on the terminal */
    printf(BANNER_INFO, EP_VERSION, version.version_id_b.major, version.version_id_b.minor, version.version_id_b.patch);
    printf(EP_INFO);

    /* Open KINT module and enable KINT interrupt */
    err = kint_init();
    handle_error(err, "kint_init failed");

    printf("\r\nKINT is open and enabled now. Press a key on the keypad attached to the MCU.");

    while (true)
    {
        /* Get the KINT channel mask information */
        captured_kint_sig = kint_signal_get();

        if (RESET_VALUE != captured_kint_sig)
        {
            switch (captured_kint_sig)
            {
                case COL_A_CH_MASK:
                {
                    process_row_identification(COL_A_BIT);
                    break;
                }

                case COL_B_CH_MASK:
                {
                    process_row_identification(COL_B_BIT);
                    break;
                }

                default:
                {
                    break;
                }
            }

            /* Restore initial row pins level */
            err = kint_pin_write(ROW_A, BSP_IO_LEVEL_HIGH);
            handle_error(err, "kint_pin_write failed");

            err = kint_pin_write(ROW_B, BSP_IO_LEVEL_HIGH);
            handle_error(err, "kint_pin_write failed");
        }

        /* Wait time for key processing */
        R_BSP_SoftwareDelay(400, BSP_DELAY_UNITS_MILLISECONDS);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function scans rows when channel mask received.
 * @param[in] kint_pin                  Bit position of the KINT column pin.
 * @retval    None.
 **********************************************************************************************************************/
static void process_row_identification(uint8_t kint_pin)
{
    fsp_err_t err = FSP_SUCCESS;
    ioport_size_t port_data = PORT_RAW_DATA;
    bool b_row_a_key = false;
    bool b_row_b_key = false;
    uint8_t col_disp_pin = RESET_VALUE;

    /* Scan for the row to detect the particular key press */
    err = kint_pin_write(ROW_A, BSP_IO_LEVEL_LOW);
    handle_error(err, "kint_pin_write failed");

    /* Reset port_data before reading from port */
    port_data = PORT_RAW_DATA;
    err = kint_port_read(KEYPAD_PORT, &port_data);
    handle_error(err, "kint_port_read failed");

    /* Verify the row for this column */
    if (READ_BIT(port_data, kint_pin) == READ_BIT(port_data, ROW_A_BIT))
    {
        b_row_a_key = true;
    }

    /* Check KINT pin state when ROW_B is set as low */
    err = kint_pin_write(ROW_A, BSP_IO_LEVEL_HIGH);
    handle_error(err, "kint_pin_write failed");

    err = kint_pin_write(ROW_B, BSP_IO_LEVEL_LOW);
    handle_error(err, "kint_pin_write failed");

    /* Reset port_data before reading from port */
    port_data = PORT_RAW_DATA;
    err = kint_port_read(KEYPAD_PORT, &port_data);
    handle_error(err, "kint_port_read failed");

    /* Verify the row for this column */
    if (READ_BIT(port_data, kint_pin) == READ_BIT(port_data, ROW_B_BIT))
    {
        b_row_b_key = true;
    }

    /* col_disp_pin is updated with ASCII value for column to display on the terminal */
    if (COL_A_BIT == kint_pin)
    {
        col_disp_pin = 'A';
    }

    if (COL_B_BIT == kint_pin)
    {
        col_disp_pin = 'B';
    }

    /*  On key press, detect the key by matching column state with row state.
     *  FAULTY SCENARIO: In case of GLITCH (which can occur) lead to false KINT event generation.
     *  In this case KINT pin logic state will always be low regardless of row pin change.
     *  Setting each row pins as "LOW" one by one and comparing it with KINT pin
     *  results in both flags getting set as true. To avoid this scenario, used both flags
     *  to validate the valid key */
    if ((true == b_row_a_key) && (false == b_row_b_key))
    {
        printf("\r\n\r\n** Column %c and Row A **", col_disp_pin);
    }

    if ((true == b_row_b_key) && (false == b_row_a_key))
    {
        printf("\r\n\r\n** Column %c and Row B **", col_disp_pin);
    }
}

/*******************************************************************************************************************//**
 * @brief     This function handles an error by printing error message and code, de-initializing the related modules,
 *            and entering a trap state.
 * @param[in] err                       Error code.
 * @param[in] err_str                   Error message.
 * @retval    None.
 **********************************************************************************************************************/
static void handle_error(fsp_err_t err, const char * err_str)
{
    if (FSP_SUCCESS != err)
    {
        printf("\r\n\r\n[ERR] %s", err_str);
        printf("\r\nReturned Error Code: 0x%x", (unsigned int)err);
        uart_console_flush();
        kint_deinit();
        __BKPT(0);
    }
}
