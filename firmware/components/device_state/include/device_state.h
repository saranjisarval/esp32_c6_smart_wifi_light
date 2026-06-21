#pragma once
#include <stdint.h>
#include <stdbool.h>

/*
 * device_state.h — C representation of the SmartBulbState JSON schema (spec §8.3)
 * REQ-FW-012: persistent state restored on power-on
 *
 * Field names mirror the JSON schema exactly so integration tools can map 1:1.
 * schemas/device_state.json is the canonical schema source.
 */

typedef enum {
    COLOR_MODE_CCT    = 0,
    COLOR_MODE_RGB    = 1,
    COLOR_MODE_EFFECT = 2,
} color_mode_t;

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} color_rgb_t;

typedef struct {
    char         device_id[32];          /* unique device identifier */
    bool         on_off;
    uint8_t      brightness;             /* 0–100 percent */
    color_mode_t color_mode;
    uint16_t     color_temperature_mireds; /* 153 (6500K) – 370 (2700K) */
    color_rgb_t  color_rgb;
    char         effect[32];             /* effect identifier or empty string */
    uint32_t     transition_time_ms;
    bool         reachable;
    char         firmware_version[16];
    bool         matter_enabled;
} device_state_t;

/* REQ-FW-012 */
void device_state_init(void);

/* Get pointer to current in-memory state (read-only). */
const device_state_t *device_state_get(void);

/* Update state and persist to NVS. Thread-safe. */
void device_state_set_on_off(bool on);
void device_state_set_brightness(uint8_t percent);
void device_state_set_cct(uint16_t mireds);
void device_state_set_rgb(uint8_t r, uint8_t g, uint8_t b);
void device_state_set_color_mode(color_mode_t mode);
void device_state_set_effect(const char *effect_id);
void device_state_set_transition(uint32_t ms);

/* Factory reset — wipe all persisted state. REQ-FW-022 */
void device_state_factory_reset(void);
