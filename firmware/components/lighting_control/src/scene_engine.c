/*
 * scene_engine.c — Built-in scene presets and local dynamic effects
 * REQ-APP-004: minimum 8 built-in scene presets
 * REQ-FW-013: on-device effects computed without cloud/app streaming
 */

#include "scene_engine.h"
#include <stddef.h>

/* REQ-APP-004: 8 built-in scene definitions */
static const scene_state_t s_builtin_scenes[SCENE_BUILTIN_COUNT] = {
    [SCENE_RELAX]     = { .is_rgb=false, .kelvin=2700, .brightness_percent=40,  .transition_ms=500  },
    [SCENE_FOCUS]     = { .is_rgb=false, .kelvin=5000, .brightness_percent=100, .transition_ms=500  },
    [SCENE_READING]   = { .is_rgb=false, .kelvin=4000, .brightness_percent=80,  .transition_ms=500  },
    [SCENE_MOVIE]     = { .is_rgb=false, .kelvin=2700, .brightness_percent=20,  .transition_ms=1000 },
    [SCENE_ENERGISE]  = { .is_rgb=false, .kelvin=6500, .brightness_percent=100, .transition_ms=300  },
    [SCENE_SUNRISE]   = { .is_rgb=false, .kelvin=2700, .brightness_percent=1,   .transition_ms=1800000 }, /* 30-min ramp */
    [SCENE_SUNSET]    = { .is_rgb=false, .kelvin=2700, .brightness_percent=10,  .transition_ms=1800000 },
    [SCENE_NIGHTLIGHT]= { .is_rgb=true,  .r=255, .g=100, .b=0, .brightness_percent=5, .transition_ms=1000 },
};

static effect_id_t s_current_effect = EFFECT_NONE;

/* REQ-APP-004 */
const scene_state_t *scene_engine_get_builtin(scene_builtin_id_t id)
{
    if ((uint8_t)id >= SCENE_BUILTIN_COUNT) {
        return NULL;
    }
    return &s_builtin_scenes[id];
}

/* REQ-FW-013 */
void scene_engine_start_effect(effect_id_t effect)
{
    s_current_effect = effect;
    /* Effect tick task is driven by lighting_control.c's transition timer */
}

void scene_engine_stop_effect(void)
{
    s_current_effect = EFFECT_NONE;
}

effect_id_t scene_engine_current_effect(void)
{
    return s_current_effect;
}
