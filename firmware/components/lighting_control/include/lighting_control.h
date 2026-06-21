#pragma once
#include <stdint.h>
#include <stdbool.h>

/*
 * lighting_control.h — Top-level lighting control API
 * Owned requirements: REQ-FW-010, REQ-FW-011, REQ-FW-012, REQ-FW-013, REQ-FW-014
 *                     REQ-ELEC-010, REQ-ELEC-011, REQ-ELEC-022, REQ-ELEC-023
 *                     REQ-PHOT-004, REQ-PHOT-005, REQ-PHOT-008, REQ-PHOT-014, REQ-PHOT-015
 */

/* Initialise LEDC timer, channels, and apply power-on state from device_state. */
/* REQ-FW-010 REQ-FW-012 REQ-ELEC-022 */
void lighting_control_init(void);

/* Set CCT mode. transition_ms=0 for immediate. REQ-FW-011 REQ-PHOT-004 */
void lighting_control_set_cct(uint16_t kelvin, uint8_t brightness_percent, uint32_t transition_ms);

/* Set RGB colour mode. REQ-PHOT-008 */
void lighting_control_set_rgb(uint8_t r, uint8_t g, uint8_t b, uint8_t brightness_percent, uint32_t transition_ms);

/* Set HSV colour mode (Matter Color Control HSV path). REQ-MATTER-006 */
void lighting_control_set_hsv(uint8_t hue, uint8_t sat, uint8_t val, uint32_t transition_ms);

/* Set XY colour (Matter Color Control XY path). REQ-MATTER-006 */
void lighting_control_set_xy(uint16_t x_fixed, uint16_t y_fixed, uint8_t brightness_percent, uint32_t transition_ms);

/* Set brightness only (current colour mode unchanged). REQ-FW-011 */
void lighting_control_set_brightness(uint8_t brightness_percent, uint32_t transition_ms);

/* Turn off LED output (does not cut mains power). REQ-ELEC-011 */
void lighting_control_off(uint32_t transition_ms);

/* Turn on LED output, restoring current mode/brightness. REQ-PHOT-014 */
void lighting_control_on(uint32_t transition_ms);

/* Matter Identify command — visible blink sequence. REQ-FW-014 */
void lighting_control_identify(uint16_t duration_s);

/* Query current on/off state. */
bool lighting_control_is_on(void);
