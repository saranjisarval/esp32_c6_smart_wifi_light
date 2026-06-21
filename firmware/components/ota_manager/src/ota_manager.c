/*
 * ota_manager.c — Dual-bank A/B OTA update manager
 * REQ-OTA-001: A/B partition swap + automatic rollback watchdog
 * REQ-OTA-002: Matter OTA Requestor primary; HTTPS fallback secondary
 * REQ-OTA-003: image signature verification before flash (Phase 6)
 * REQ-OTA-004: power-loss safe — esp_ota_ops handles atomicity via otadata partition
 * REQ-OTA-005: update window enforcement via ota_scheduler
 */

#include "ota_manager.h"
#include <esp_ota_ops.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "sdkconfig.h"

static const char *TAG = "ota_manager";

/* Forward declaration from ota_scheduler.c */
bool ota_scheduler_is_in_window(void);

#define OTA_CHECK_PERIOD_MS  (30UL * 60UL * 1000UL)   /* check every 30 min */

static void ota_task(void *arg)
{
    (void)arg;

    /* REQ-OTA-001: mark firmware valid after health-check timeout */
    vTaskDelay(pdMS_TO_TICKS(CONFIG_OTA_ROLLBACK_TIMEOUT_MS));
    ota_manager_mark_valid();

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(OTA_CHECK_PERIOD_MS));

        if (!ota_scheduler_is_in_window()) {
            ESP_LOGD(TAG, "Outside OTA window — skipping check");
            continue;
        }

        ESP_LOGI(TAG, "OTA check (Phase 6: full implementation pending)");
        /* TODO Phase 6:
         * 1. Query Matter OTA Provider for new firmware
         * 2. Download image to inactive OTA partition
         * 3. Verify SHA-256 and ECDSA P-256 signature (REQ-OTA-003)
         * 4. esp_ota_set_boot_partition() + esp_restart()
         * Rollback is handled automatically by bootloader if mark_valid
         * is not called within CONFIG_OTA_ROLLBACK_TIMEOUT_MS.
         */
    }
}

/* REQ-OTA-001 REQ-OTA-002 REQ-OTA-003 REQ-OTA-005 */
void ota_manager_init(void)
{
    xTaskCreate(ota_task, "ota_manager", 4096, NULL, 5, NULL);
    ESP_LOGI(TAG, "OTA manager started (window %dh–%dh, rollback timeout %lus)",
             CONFIG_OTA_SCHEDULED_WINDOW_START_HOUR,
             CONFIG_OTA_SCHEDULED_WINDOW_END_HOUR,
             (unsigned long)(CONFIG_OTA_ROLLBACK_TIMEOUT_MS / 1000UL));
}

/* REQ-OTA-001 */
void ota_manager_mark_valid(void)
{
    esp_ota_mark_app_valid_cancel_rollback();
    ESP_LOGI(TAG, "Firmware marked valid — rollback cancelled");
}

void ota_manager_check_now(void)
{
    ESP_LOGI(TAG, "Manual OTA check triggered");
    /* Signal ota_task to run immediately via event group (Phase 6) */
}
