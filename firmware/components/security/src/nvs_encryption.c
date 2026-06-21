/*
 * nvs_encryption.c — NVS key partition initialisation
 * REQ-SEC-003: credentials stored in encrypted NVS, not plaintext
 *
 * The nvs_key partition (see partitions.csv) holds the AES-XTS key used by
 * ESP-IDF NVS encryption. The key is generated once on first boot and written
 * to the nvs_key partition using esp_partition_write with eFuse-based protection.
 */

#include "security.h"
#include <nvs_flash.h>
#include <esp_log.h>
#include <esp_partition.h>

static const char *TAG = "nvs_enc";

/* REQ-SEC-003 */
void security_nvs_encryption_init(void)
{
#ifdef CONFIG_NVS_ENCRYPTION
    const esp_partition_t *key_part = esp_partition_find_first(
        ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_NVS_KEYS, "nvs_key");

    if (key_part == NULL) {
        ESP_LOGE(TAG, "nvs_key partition not found — cannot enable NVS encryption");
        return;
    }

    nvs_sec_cfg_t cfg;
    esp_err_t err = nvs_flash_read_security_cfg(key_part, &cfg);
    if (err == ESP_ERR_NVS_KEYS_NOT_INITIALIZED) {
        ESP_LOGI(TAG, "Generating NVS encryption key (first boot)");
        ESP_ERROR_CHECK(nvs_flash_generate_keys(key_part, &cfg));
    } else {
        ESP_ERROR_CHECK(err);
    }

    ESP_ERROR_CHECK(nvs_flash_secure_init(&cfg));
    ESP_LOGI(TAG, "NVS encryption enabled");
#else
    ESP_LOGW(TAG, "NVS encryption disabled (dev build) — enable CONFIG_NVS_ENCRYPTION for production");
#endif
}
