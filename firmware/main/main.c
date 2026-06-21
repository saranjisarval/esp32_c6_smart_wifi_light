/*
 * main.c — Application entry point
 * REQ-FW-003: This file only orchestrates component init in the prescribed order.
 *             No business logic lives here.
 */

#include <esp_log.h>
#include <esp_err.h>
#include <nvs_flash.h>

#include "diagnostics.h"
#include "security.h"
#include "device_state.h"
#include "lighting_control.h"
#include "matter_bridge.h"
#include "connectivity.h"
#include "ota_manager.h"

static const char *TAG = "app_main";

void app_main(void)
{
    /*
     * Init order is load-bearing — see CLAUDE.md "Component Dependency Order".
     * REQ-SEC-002: Secure boot has already verified this image before reaching here.
     */

    /* REQ-FW-020: Capture prior crash/watchdog reason before any state is modified */
    diagnostics_init();

    /* NVS init — prerequisite for WiFi, Matter, device_state, and NVS encryption */
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);

    /* REQ-SEC-003: Initialise NVS encryption key partition */
    security_nvs_encryption_init();

    /* REQ-FW-012: Restore last known state from NVS before driving any LEDs */
    device_state_init();

    /* REQ-FW-010..014: Lighting control engine — LEDC PWM channels configured here */
    lighting_control_init();

    /* REQ-MATTER-001..009: Matter stack init, cluster registration, fabric load */
    matter_bridge_init();

    /* REQ-CONN-001..010: WiFi + Thread + mDNS */
    connectivity_init();

    /* REQ-OTA-001..008: OTA background task — checks manifest, applies on schedule */
    ota_manager_init();

    ESP_LOGI(TAG, "Smart LED Bulb v%s started", CONFIG_APP_FIRMWARE_VERSION);
}
