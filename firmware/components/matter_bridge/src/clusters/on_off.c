/*
 * clusters/on_off.c — Matter On/Off cluster (0x0006) attribute handler
 * REQ-MATTER-006, REQ-FW-012 (StartUpOnOff attribute for power-on behaviour)
 */

#include "matter_bridge.h"
#include "device_state.h"
#include "lighting_control.h"
#include <esp_log.h>

static const char *TAG = "cluster_on_off";

/* REQ-MATTER-006 REQ-FW-012 */
void on_off_handle_on_off_attribute(bool on_off)
{
    ESP_LOGI(TAG, "On/Off → %s", on_off ? "ON" : "OFF");
    device_state_set_on_off(on_off);
    if (on_off) {
        lighting_control_on(device_state_get()->transition_time_ms);
    } else {
        lighting_control_off(device_state_get()->transition_time_ms);
    }
}
