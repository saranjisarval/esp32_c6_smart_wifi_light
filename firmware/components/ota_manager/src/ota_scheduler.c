/*
 * ota_scheduler.c — OTA update time-window scheduling
 * REQ-OTA-005: updates scheduled for 2am–5am local time by default (configurable)
 *              Must not cause visible light disruption beyond <5s flicker/restart
 */

#include "ota_manager.h"
#include "sdkconfig.h"
#include <esp_log.h>
#include <time.h>

static const char *TAG = "ota_sched";

/* REQ-OTA-005 */
bool ota_scheduler_is_in_window(void)
{
    time_t now;
    struct tm timeinfo;
    time(&now);
    localtime_r(&now, &timeinfo);

    int hour = timeinfo.tm_hour;
    int start = CONFIG_OTA_SCHEDULED_WINDOW_START_HOUR;
    int end   = CONFIG_OTA_SCHEDULED_WINDOW_END_HOUR;

    bool in_window = (hour >= start && hour < end);
    ESP_LOGD(TAG, "OTA window check: hour=%d window=%d-%d in_window=%d",
             hour, start, end, in_window);
    return in_window;
}
