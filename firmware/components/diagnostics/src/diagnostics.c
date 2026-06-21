/*
 * diagnostics.c — Matter General/Software Diagnostics cluster support
 * REQ-FW-020: uptime, reboot count, reboot reason, network fault counters
 * REQ-FW-022: factory reset triggers
 */

#include "diagnostics.h"
#include "crash_log.h"
#include <esp_log.h>
#include <esp_system.h>

static const char *TAG = "diagnostics";

/* REQ-FW-020 REQ-FW-021 */
void diagnostics_init(void)
{
    crash_log_record_reboot();  /* record reason before anything else */

    esp_reset_reason_t reason = esp_reset_reason();
    ESP_LOGI(TAG, "Boot — reset reason: %d, reboot count: %lu",
             reason, (unsigned long)diagnostics_get_reboot_count());

    if (reason == ESP_RST_TASK_WDT || reason == ESP_RST_WDT) {
        ESP_LOGW(TAG, "Watchdog reset detected — check crash_log NVS entry");
    }
}

uint32_t diagnostics_get_reboot_count(void)
{
    return crash_log_get_count();
}

/* REQ-FW-022 */
void diagnostics_factory_reset(void)
{
    ESP_LOGW(TAG, "Factory reset triggered");
    /* device_state_factory_reset() must be called by the caller after this */
    /* Matter fabric bindings cleared by Matter SDK GeneralCommissioning handler */
}
