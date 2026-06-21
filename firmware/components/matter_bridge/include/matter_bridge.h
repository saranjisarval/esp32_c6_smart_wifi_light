#pragma once
#include <stdint.h>

/*
 * matter_bridge.h — Matter stack initialisation and cluster registration
 * REQ-MATTER-001: Matter Extended Color Light device type (0x010D)
 * REQ-MATTER-002: Matter 1.4 minimum
 * REQ-MATTER-004: multi-fabric support (up to CONFIG_MATTER_MULTI_FABRIC_MAX fabrics)
 * REQ-MATTER-006: On/Off, Level Control, Color Control (HSV+CT+XY), OTA Requestor
 * REQ-MATTER-008: PASE/CASE security (handled by Matter SDK)
 * REQ-MATTER-009: Device Attestation Certificate (DAC) provisioned in mfg partition
 */

/* REQ-MATTER-001 REQ-MATTER-002 REQ-MATTER-006 */
void matter_bridge_init(void);

/* Called by Matter stack callbacks to sync state into device_state and lighting_control */
void matter_bridge_on_attribute_change(uint32_t endpoint_id, uint32_t cluster_id,
                                        uint32_t attribute_id, void *value);
