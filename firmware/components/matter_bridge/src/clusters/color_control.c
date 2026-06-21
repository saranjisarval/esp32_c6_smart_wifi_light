/*
 * clusters/color_control.c — Matter Color Control cluster (0x0300) handler
 * REQ-MATTER-006: HSV + CT (mired) + XY colour space support required
 * REQ-PHOT-004: CT range 2700K–6500K (mireds 153–370)
 */

#include "matter_bridge.h"
#include "device_state.h"
#include "lighting_control.h"
#include "cct_mixer.h"
#include <esp_log.h>

static const char *TAG = "cluster_color";

/* REQ-MATTER-006 REQ-PHOT-004 — Color Temperature Mireds attribute */
void color_control_handle_color_temperature(uint16_t mireds, uint16_t transition_time_10ms)
{
    uint16_t kelvin   = cct_mired_to_kelvin(mireds);
    uint32_t trans_ms = (uint32_t)transition_time_10ms * 100U;

    ESP_LOGI(TAG, "CT → %u mireds (%uK) transition=%lums", mireds, kelvin, (unsigned long)trans_ms);
    device_state_set_cct(mireds);
    lighting_control_set_cct(kelvin, device_state_get()->brightness, trans_ms);
}

/* REQ-MATTER-006 — HSV colour mode */
void color_control_handle_hsv(uint8_t hue, uint8_t sat, uint16_t transition_time_10ms)
{
    uint32_t trans_ms = (uint32_t)transition_time_10ms * 100U;
    uint8_t  val      = device_state_get()->brightness * 254U / 100U;

    ESP_LOGI(TAG, "HSV → h=%u s=%u v=%u", hue, sat, val);
    device_state_set_color_mode(COLOR_MODE_RGB);
    lighting_control_set_hsv(hue, sat, val, trans_ms);
}

/* REQ-MATTER-006 — XY colour mode */
void color_control_handle_xy(uint16_t x_fixed, uint16_t y_fixed, uint16_t transition_time_10ms)
{
    uint32_t trans_ms = (uint32_t)transition_time_10ms * 100U;

    ESP_LOGI(TAG, "XY → x=0x%04X y=0x%04X", x_fixed, y_fixed);
    device_state_set_color_mode(COLOR_MODE_RGB);
    lighting_control_set_xy(x_fixed, y_fixed, device_state_get()->brightness, trans_ms);
}
