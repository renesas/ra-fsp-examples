/***********************************************************************************************************************
 * File Name    : console.c
 * Description  : Contains macros, data structures and functions used in console.c
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

#include "console.h"
#include "filex_exfat_ep.h"
#include "filex_exfat_example_app.h"

/* Private functions */
static UINT console_handle(menu_t * p_menu, uint8_t * p_input, ULONG * p_request);

/*******************************************************************************************************************//**
 * @brief     Single entry-point for the Console Thread.
 * @param[in] None.
 * @retval    None.
 **********************************************************************************************************************/
void console_thread_entry_run(void)
{
    UINT status = TX_SUCCESS;
    UINT read_data = RESET_VALUE;
    CHAR input_buff[TERM_IP_MAX_SIZE] = {NULL_CHAR};
    ULONG actual_event = RESET_VALUE;
    ULONG request = RESET_VALUE;
    uint8_t input = RESET_VALUE;
    menu_t menu = MENU_MAIN;

    /* Suspend thread until received start console event flag */
    status = tx_event_flags_get(&g_request_event, REQUEST_START_CONSOLE, TX_OR_CLEAR, &actual_event, TX_WAIT_FOREVER);
    TERM_ERR_TRAP(TX_SUCCESS != status, status, "tx_event_flags_get for REQUEST_START_CONSOLE failed");

    /* Send a output queue to the Terminal Thread to display EP information */
    term_print_data(TERM_OP_MSG_BANNER, RESET_VALUE, NULL);
    tx_thread_sleep(1U);

    /* Send a start file system event to the FileX thread */
    status = tx_event_flags_set(&g_request_event, REQUEST_START_FILE_SYSTEM, TX_OR);
    TERM_ERR_TRAP(TX_SUCCESS != status, status, "tx_event_flags_set for REQUEST_START_FILE_SYSTEM failed");
    tx_thread_sleep(1U);

    while (true)
    {
        /* Send a output queue to the Terminal Thread to display menu */
        term_print_data(TERM_OP_MSG_MENU, sizeof(menu), &menu);

        /* Wait for user input */
        do
        {
            status = term_ip_get(input_buff, sizeof(input_buff));
        } while (TX_SUCCESS != status);

        read_data = (UINT) atoi(input_buff);
        input = (uint8_t) read_data;

        status = console_handle(&menu, &input, &request);
        TERM_ERR_TRAP(TX_SUCCESS != status, status, "console_handle failed");

        /* Handle valid user request */
        if (RESET_VALUE != (request & FILE_SYSTEM_REQUEST_MASK))
        {
            /* Send a request event to the FileX Thread */
            status = tx_event_flags_set(&g_request_event, (request & FILE_SYSTEM_REQUEST_MASK), TX_OR);
            TERM_ERR_TRAP(TX_SUCCESS != status, status, "tx_event_flags_set for user request failed");

            /* Wait for request completed event from the FileX Thread */
            status = tx_event_flags_get(&g_request_event, REQUEST_COMPLETED,
                                        TX_OR_CLEAR, &actual_event, TX_WAIT_FOREVER);
            TERM_ERR_TRAP(TX_SUCCESS != status, status, "tx_event_flags_get for REQUEST_COMPLETED failed");
        }
        tx_thread_sleep(1U);
    }
}

/*******************************************************************************************************************//**
 * @brief      This function takes input data to process the menu state and returns the user request.
 * @param[in]  p_menu                   Pointer to menu state.
 * @param[in]  p_input                  Pointer to user input.
 * @param[out] p_request                Pointer to user request.
 * @retval     TX_SUCCESS               Operated successfully.
 * @retval     Any other error codes    Failed to operate.
 **********************************************************************************************************************/
static UINT console_handle(menu_t * p_menu, uint8_t * p_input, ULONG * p_request)
{
    /* Check null pointer */
    if ((NULL == p_menu) || (NULL == p_input) || (NULL == p_request))
    {
        return TX_PTR_ERROR;
    }

    /* Clean request value */
    *p_request = (request_event_t) RESET_VALUE;

    switch (*p_menu)
    {
        case MENU_MAIN:
        {
            switch (*p_input)
            {
                case SELECT_MEDIA_OPERATION:
                {
                    *p_menu = MENU_MEDIA;
                    break;
                }

                case SELECT_DIR_OPERATION:
                {
                    *p_menu = MENU_DIR;
                    break;
                }

                case SELECT_FILE_OPERATION:
                {
                    *p_menu = MENU_FILE;
                    break;
                }

                default:
                {
                    PRINT_INFO_STR("\r\nInvalid selection\r\n");
                    break;
                }
            }
            break;
        }

        case MENU_MEDIA:
        {
            switch (*p_input)
            {
                case SELECT_MEDIA_OPEN:
                {
                    *p_request = REQUEST_MEDIA_OPEN;
                    break;
                }

                case SELECT_MEDIA_PROPERTY:
                {
                    *p_request = REQUEST_MEDIA_PROPERTY;
                    break;
                }

                case SELECT_MEDIA_FORMAT:
                {
                    *p_request = REQUEST_MEDIA_FORMAT;
                    break;
                }

                case SELECT_MEDIA_CLOSE:
                {
                    *p_request = REQUEST_MEDIA_CLOSE;
                    break;
                }

                case SELECT_MEDIA_GO_BACK:
                {
                    *p_menu = MENU_MAIN;
                    break;
                }

                default:
                {
                    PRINT_INFO_STR("\r\nInvalid selection\r\n");
                    break;
                }
            }
            break;
        }

        case MENU_DIR:
        {
            switch (*p_input)
            {
                case SELECT_DIR_CREATE:
                {
                    *p_request = REQUEST_DIR_CREATE;
                    break;
                }

                case SELECT_DIR_PROPERTY:
                {
                    *p_request = REQUEST_DIR_PROPERTY;
                    break;
                }

                case SELECT_DIR_DELETE:
                {
                    *p_request = REQUEST_DIR_DELETE;
                    break;
                }

                case SELECT_DIR_GO_BACK:
                {
                    *p_menu = MENU_MAIN;
                    break;
                }

                default:
                {
                    PRINT_INFO_STR("\r\nInvalid selection\r\n");
                    break;
                }
            }
            break;
        }

        case MENU_FILE:
        {
            switch (*p_input)
            {
                case SELECT_FILE_CREATE:
                {
                    *p_request = REQUEST_FILE_CREATE;
                    break;
                }

                case SELECT_FILE_WRITE:
                {
                    *p_request = REQUEST_FILE_WRITE;
                    break;
                }

                case SELECT_FILE_READ:
                {
                    *p_request = REQUEST_FILE_READ;
                    break;
                }

                case SELECT_FILE_DELETE:
                {
                    *p_request = REQUEST_FILE_DELETE;
                    break;
                }

                case SELECT_FILE_GO_BACK:
                {
                    *p_menu = MENU_MAIN;
                    break;
                }

                default:
                {
                    PRINT_INFO_STR("\r\nInvalid selection\r\n");
                    break;
                }
            }
            break;
        }

        default:
        {
            PRINT_INFO_STR("\r\nInvalid selection\r\n");
            break;
        }
    }

    return TX_SUCCESS;
}
