/*
 * nvs_persistence.c — NVS serialisation/deserialisation for device_state_t
 * REQ-FW-012: persist and restore last state across power cycles
 * REQ-SEC-003: NVS encryption is enabled in sdkconfig.defaults — this module
 *              reads/writes plaintext; encryption is handled by the NVS layer.
 */

#include "device_state.h"
#include <nvs_flash.h>
#include <nvs.h>
#include <esp_log.h>
#include <string.h>

static const char *TAG        = "nvs_persist";
static const char *NVS_NS     = "bulb_state";

/* NVS key names — kept short (≤15 chars per NVS key limit) */
static const char *KEY_ON_OFF    = "on_off";
static const char *KEY_BRIGHT    = "brightness";
static const char *KEY_MODE      = "color_mode";
static const char *KEY_MIREDS    = "ct_mireds";
static const char *KEY_R         = "rgb_r";
static const char *KEY_G         = "rgb_g";
static const char *KEY_B         = "rgb_b";
static const char *KEY_EFFECT    = "effect";
static const char *KEY_TRANS_MS  = "trans_ms";

/* REQ-FW-012 */
void nvs_persistence_load(device_state_t *state)
{
    nvs_handle_t h;
    esp_err_t err = nvs_open(NVS_NS, NVS_READONLY, &h);
    if (err == ESP_ERR_NVS_NOT_FOUND) {
        ESP_LOGI(TAG, "No saved state — using defaults");
        return;
    }
    ESP_ERROR_CHECK(err);

    uint8_t  u8  = 0;
    uint16_t u16 = 0;
    uint32_t u32 = 0;
    size_t   len = sizeof(state->effect);

    if (nvs_get_u8(h, KEY_ON_OFF,  &u8)  == ESP_OK) state->on_off    = (bool)u8;
    if (nvs_get_u8(h, KEY_BRIGHT,  &u8)  == ESP_OK) state->brightness = u8;
    if (nvs_get_u8(h, KEY_MODE,    &u8)  == ESP_OK) state->color_mode = (color_mode_t)u8;
    if (nvs_get_u16(h, KEY_MIREDS, &u16) == ESP_OK) state->color_temperature_mireds = u16;
    if (nvs_get_u8(h, KEY_R, &u8)        == ESP_OK) state->color_rgb.r = u8;
    if (nvs_get_u8(h, KEY_G, &u8)        == ESP_OK) state->color_rgb.g = u8;
    if (nvs_get_u8(h, KEY_B, &u8)        == ESP_OK) state->color_rgb.b = u8;
    if (nvs_get_u32(h, KEY_TRANS_MS, &u32) == ESP_OK) state->transition_time_ms = u32;
    nvs_get_str(h, KEY_EFFECT, state->effect, &len);

    nvs_close(h);
    ESP_LOGI(TAG, "State loaded — on=%d bright=%d mode=%d", state->on_off, state->brightness, state->color_mode);
}

void nvs_persistence_save(const device_state_t *state)
{
    nvs_handle_t h;
    ESP_ERROR_CHECK(nvs_open(NVS_NS, NVS_READWRITE, &h));

    nvs_set_u8(h,  KEY_ON_OFF,  (uint8_t)state->on_off);
    nvs_set_u8(h,  KEY_BRIGHT,  state->brightness);
    nvs_set_u8(h,  KEY_MODE,    (uint8_t)state->color_mode);
    nvs_set_u16(h, KEY_MIREDS,  state->color_temperature_mireds);
    nvs_set_u8(h,  KEY_R,       state->color_rgb.r);
    nvs_set_u8(h,  KEY_G,       state->color_rgb.g);
    nvs_set_u8(h,  KEY_B,       state->color_rgb.b);
    nvs_set_u32(h, KEY_TRANS_MS, state->transition_time_ms);
    nvs_set_str(h, KEY_EFFECT,  state->effect);

    nvs_commit(h);
    nvs_close(h);
}

void nvs_persistence_erase(void)
{
    nvs_handle_t h;
    if (nvs_open(NVS_NS, NVS_READWRITE, &h) == ESP_OK) {
        nvs_erase_all(h);
        nvs_commit(h);
        nvs_close(h);
    }
}
