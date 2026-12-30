/***********************************************************************************************************************
 * File Name    : gptp_thread_entry.c
 * Description  : Entry function for the RA-Configurator-generated "gPTP Thread".
 *
 *   This thread initializes the gPTP middleware once, then idles while the
 *   FreeRTOS gPTP worker tasks drive Sync, Announce and Pdelay.
 **********************************************************************************************************************/
#include "gptp_thread.h"
#include "gptp_ep.h"

#include <stdbool.h>

/* Non-static, matches ra_gen/gptp_thread.c's `TaskHandle_t gptp_thread;`
 * (external linkage, just not declared in gptp_thread.h -- "do not edit"
 * generated file, so declare our own extern instead of adding to it). */
extern TaskHandle_t gptp_thread;

static volatile bool s_start_requested = false;

void gptp_thread_entry(void *pvParameters)
{
    FSP_PARAMETER_NOT_USED (pvParameters);

    /* NOT vTaskSuspend(NULL) here -- that races against gptp_feature_start()'s
     * vTaskResume(gptp_thread): this thread and the one calling
     * app_feature_registry_init() both start at boot with no ordering
     * guarantee between them. A polling flag has no such race: it doesn't
     * matter whether gptp_feature_start() sets it before or after this loop
     * starts checking it. */
    while (!s_start_requested)
    {
        vTaskDelay(pdMS_TO_TICKS(50));
    }

    if (FSP_SUCCESS == gptp_gm_init())
    {
        gptp_service_tick();
    }

    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void gptp_feature_start(void)
{
    s_start_requested = true;   /* races safely with the polling loop above */
    vTaskResume(gptp_thread);   /* also un-suspends after a prior gptp_feature_stop() */
}

