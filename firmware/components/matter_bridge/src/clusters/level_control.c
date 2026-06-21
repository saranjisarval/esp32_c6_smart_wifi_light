/*
 * clusters/level_control.c — Matter Level Control cluster (0x0008) handler
 * REQ-MATTER-006: Level Control cluster required
 * REQ-FW-010: maps Matter level (0–254) through CIE L* dimming curve
 * REQ-FW-011: respects transitionTime attribute for smooth dimming
 */

#include "matter_bridge.h"
#include "device_state.h"
#include "lighting_control.h"
#include "dimming_curve.h"
#include <esp_log.h>

static const char *TAG = "cluster_level";

/* REQ-MATTER-006 REQ-FW-010 REQ-FW-011 */
void level_control_handle_current_level(uint8_t level, uint16_t transition_time_10ms)
{
    /* Matter level 0–254 → percent 0–100 */
    uint8_t percent = (uint8_t)((uint32_t)level * 100U / 254U);
    uint32_t trans_ms = (uint32_t)transition_time_10ms * 100U;

    ESP_LOGI(TAG, "Level → %u (%.0f%%) transition=%lums", level, (double)percent, (unsigned long)trans_ms);
    device_state_set_brightness(percent);
    lighting_control_set_brightness(percent, trans_ms);
}
