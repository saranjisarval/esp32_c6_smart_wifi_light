/*
 * crash_log.c — NVS-backed reboot count and crash reason logging
 * REQ-FW-021: crash/watchdog reset logging with reason code, retrievable via diagnostic API
 */

#include "crash_log.h"
#include <nvs_flash.h>
#include <nvs.h>
#include <esp_system.h>
#include <esp_log.h>

static const char *TAG      = "crash_log";
static const char *NVS_NS   = "crash_log";
static const char *KEY_COUNT = "reboot_cnt";
static const char *KEY_LAST  = "last_reason";

void crash_log_record_reboot(void)
{
    nvs_handle_t h;
    if (nvs_open(NVS_NS, NVS_READWRITE, &h) != ESP_OK) return;

    uint32_t count = 0;
    nvs_get_u32(h, KEY_COUNT, &count);
    count++;
    nvs_set_u32(h, KEY_COUNT, count);

    uint8_t reason = (uint8_t)esp_reset_reason();
    nvs_set_u8(h, KEY_LAST, reason);

    nvs_commit(h);
    nvs_close(h);

    ESP_LOGD(TAG, "Reboot #%lu reason=%d", (unsigned long)count, reason);
}

uint32_t crash_log_get_count(void)
{
    nvs_handle_t h;
    uint32_t count = 0;
    if (nvs_open(NVS_NS, NVS_READONLY, &h) == ESP_OK) {
        nvs_get_u32(h, KEY_COUNT, &count);
        nvs_close(h);
    }
    return count;
}
