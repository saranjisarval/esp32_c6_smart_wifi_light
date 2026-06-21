/*
 * manifest_parser.c — Parse and validate OTA manifest JSON
 * REQ-OTA-006: machine-readable manifest per schemas/ota_manifest.json
 * REQ-OTA-003: verify imageSha256 and signature fields are present before applying
 *
 * Phase 6: add 'espressif/json' via idf_component.yml and restore full cJSON impl.
 * In IDF v6.0 cJSON moved to the IDF Component Manager (no longer built-in).
 */

#include "ota_manager.h"
#include <esp_log.h>

static const char *TAG = "ota_manifest";

/* REQ-OTA-006 */
bool ota_manifest_parse(const char *json_str, ota_manifest_t *out)
{
    /* TODO Phase 6: add espressif/json to idf_component.yml and implement cJSON parsing */
    ESP_LOGW(TAG, "manifest_parser stub — cJSON not yet wired (Phase 6)");
    (void)json_str;
    (void)out;
    return false;
}
