/*
 * matter_bridge.c — Matter stack init, endpoint/cluster registration
 * REQ-MATTER-001: Extended Color Light device type 0x010D
 * REQ-MATTER-004: multi-fabric support
 * REQ-MATTER-006: required cluster set
 * REQ-MATTER-007: proprietary app control must not desynchronise state
 *
 * Implementation note: Uses Espressif esp-matter SDK (connectedhomeip wrapper).
 * Full cluster implementation in clusters/ subdirectory.
 * TODO (Phase 4): wire up esp_matter_attribute_callback to matter_bridge_on_attribute_change.
 */

#include "matter_bridge.h"
#include "device_state.h"
#include "lighting_control.h"
#include <esp_log.h>

static const char *TAG = "matter_bridge";

/* REQ-MATTER-001 REQ-MATTER-002 REQ-MATTER-006 */
void matter_bridge_init(void)
{
    ESP_LOGI(TAG, "Matter bridge init (stub — full implementation in Phase 4)");
    /*
     * Phase 4 implementation will:
     * 1. esp_matter::start() with Extended Color Light node descriptor
     * 2. Register On/Off cluster (0x0006)
     * 3. Register Level Control cluster (0x0008) with log dimming bridge
     * 4. Register Color Control cluster (0x0300) — HSV + CT + XY modes
     * 5. Register OTA Software Update Requestor cluster
     * 6. Register General Diagnostics + Software Diagnostics clusters
     * 7. Load DAC from mfg NVS partition (REQ-MATTER-009)
     * 8. Restore fabric bindings (REQ-MATTER-004)
     */
}

void matter_bridge_on_attribute_change(uint32_t endpoint_id, uint32_t cluster_id,
                                        uint32_t attribute_id, void *value)
{
    /* REQ-MATTER-007: keep device_state and lighting_control in sync with Matter state */
    ESP_LOGD(TAG, "Attribute change ep=%lu cl=0x%04lX attr=0x%04lX",
             endpoint_id, cluster_id, attribute_id);
    /* TODO Phase 4: dispatch to clusters/on_off.c, level_control.c, color_control.c */
    (void)value;
}
