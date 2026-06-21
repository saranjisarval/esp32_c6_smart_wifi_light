#pragma once
#include <stdint.h>
#include <stdbool.h>

/*
 * scene_engine.h — Built-in and user-defined scene management
 * REQ-APP-004: minimum 8 built-in scene presets
 * REQ-FW-013: on-device dynamic effects (candle, colour loop, breathing, etc.)
 */

#define SCENE_MAX_USER_SCENES   20      /* REQ-APP-004: ≥20 user-savable custom scenes */
#define SCENE_BUILTIN_COUNT     8

typedef enum {
    SCENE_RELAX = 0,
    SCENE_FOCUS,
    SCENE_READING,
    SCENE_MOVIE,
    SCENE_ENERGISE,
    SCENE_SUNRISE,
    SCENE_SUNSET,
    SCENE_NIGHTLIGHT,
    SCENE_BUILTIN_MAX = SCENE_BUILTIN_COUNT,
} scene_builtin_id_t;

typedef enum {
    EFFECT_NONE = 0,
    EFFECT_CANDLE_FLICKER,      /* REQ-FW-013 */
    EFFECT_COLOUR_LOOP,
    EFFECT_BREATHING,
    EFFECT_MUSIC_SYNC_STUB,     /* stub — requires external beat trigger */
} effect_id_t;

typedef struct {
    bool    is_rgb;
    uint8_t r, g, b;
    uint16_t kelvin;
    uint8_t brightness_percent;
    uint32_t transition_ms;
} scene_state_t;

/* REQ-APP-004 */
const scene_state_t *scene_engine_get_builtin(scene_builtin_id_t id);

/* REQ-FW-013 */
void scene_engine_start_effect(effect_id_t effect);
void scene_engine_stop_effect(void);
effect_id_t scene_engine_current_effect(void);
