/*
 * device_state.c — In-memory device state machine and NVS persistence bridge
 * REQ-FW-012: restore last state on power-on
 * REQ-FW-022: factory reset clears all state
 */

#include "device_state.h"
#include <string.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <esp_log.h>

/* Forward declarations from nvs_persistence.c */
void nvs_persistence_load(device_state_t *state);
void nvs_persistence_save(const device_state_t *state);
void nvs_persistence_erase(void);

static const char *TAG = "device_state";

static device_state_t s_state;
static SemaphoreHandle_t s_mutex;

/* Default power-on state (used if NVS is empty) */
static const device_state_t s_default_state = {
    .on_off                    = true,
    .brightness                = 100,
    .color_mode                = COLOR_MODE_CCT,
    .color_temperature_mireds  = 370,   /* 2700K warm white */
    .color_rgb                 = {255, 255, 255},
    .effect                    = "",
    .transition_time_ms        = 500,
    .reachable                 = false,
    .matter_enabled            = true,
};

/* REQ-FW-012 */
void device_state_init(void)
{
    s_mutex = xSemaphoreCreateMutex();
    memcpy(&s_state, &s_default_state, sizeof(s_state));
    nvs_persistence_load(&s_state);   /* overwrite defaults with saved state */
    ESP_LOGI(TAG, "State init complete");
}

const device_state_t *device_state_get(void)
{
    return &s_state;
}

static void save(void)
{
    nvs_persistence_save(&s_state);
}

void device_state_set_on_off(bool on)
{
    xSemaphoreTake(s_mutex, portMAX_DELAY);
    s_state.on_off = on;
    save();
    xSemaphoreGive(s_mutex);
}

void device_state_set_brightness(uint8_t percent)
{
    if (percent > 100U) percent = 100U;
    xSemaphoreTake(s_mutex, portMAX_DELAY);
    s_state.brightness = percent;
    save();
    xSemaphoreGive(s_mutex);
}

void device_state_set_cct(uint16_t mireds)
{
    xSemaphoreTake(s_mutex, portMAX_DELAY);
    s_state.color_temperature_mireds = mireds;
    s_state.color_mode = COLOR_MODE_CCT;
    save();
    xSemaphoreGive(s_mutex);
}

void device_state_set_rgb(uint8_t r, uint8_t g, uint8_t b)
{
    xSemaphoreTake(s_mutex, portMAX_DELAY);
    s_state.color_rgb.r = r;
    s_state.color_rgb.g = g;
    s_state.color_rgb.b = b;
    s_state.color_mode  = COLOR_MODE_RGB;
    save();
    xSemaphoreGive(s_mutex);
}

void device_state_set_color_mode(color_mode_t mode)
{
    xSemaphoreTake(s_mutex, portMAX_DELAY);
    s_state.color_mode = mode;
    save();
    xSemaphoreGive(s_mutex);
}

void device_state_set_effect(const char *effect_id)
{
    xSemaphoreTake(s_mutex, portMAX_DELAY);
    strncpy(s_state.effect, effect_id ? effect_id : "", sizeof(s_state.effect) - 1U);
    s_state.color_mode = COLOR_MODE_EFFECT;
    save();
    xSemaphoreGive(s_mutex);
}

void device_state_set_transition(uint32_t ms)
{
    xSemaphoreTake(s_mutex, portMAX_DELAY);
    s_state.transition_time_ms = ms;
    xSemaphoreGive(s_mutex);
    /* transition_ms is not persisted — it's per-command only */
}

/* REQ-FW-022 */
void device_state_factory_reset(void)
{
    ESP_LOGW(TAG, "Factory reset — erasing all persisted state");
    nvs_persistence_erase();
    xSemaphoreTake(s_mutex, portMAX_DELAY);
    memcpy(&s_state, &s_default_state, sizeof(s_state));
    xSemaphoreGive(s_mutex);
}
