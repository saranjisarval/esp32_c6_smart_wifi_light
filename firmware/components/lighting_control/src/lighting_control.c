/*
 * lighting_control.c — Top-level lighting control: LEDC init, transitions, on/off
 * REQ-FW-010: CIE L* dimming curve applied to all brightness changes
 * REQ-FW-011: linear interpolation over transitionTimeMs (≥10 steps/sec)
 * REQ-FW-012: power-on state restored from device_state before driving LEDs
 * REQ-FW-014: Matter Identify command — visible blink sequence
 * REQ-ELEC-022: PWM frequency ≥2000 Hz
 * REQ-PHOT-014: ≥95% lumen output within 0.5s of ON command
 * REQ-PHOT-015: no visible flicker during CCT/RGB transitions
 */

#include "lighting_control.h"
#include "dimming_curve.h"
#include "cct_mixer.h"
#include "rgb_mapper.h"
#include "scene_engine.h"
#include "device_state.h"
#include "app_config.h"

#include <driver/ledc.h>
#include <esp_log.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/timers.h>

static const char *TAG = "lighting_ctrl";

/* ── LEDC channel GPIO map ────────────────────────────────────────────── */
static const int s_gpio[APP_LEDC_CHANNEL_COUNT] = {
    APP_LED_RED_GPIO,
    APP_LED_GREEN_GPIO,
    APP_LED_BLUE_GPIO,
    APP_LED_WW_GPIO,
    APP_LED_CW_GPIO,
};

/* ── Transition state ─────────────────────────────────────────────────── */
#define TRANSITION_STEPS_PER_SEC  20U   /* REQ-FW-011: minimum 10 steps/sec */
#define TRANSITION_TICK_MS        (1000U / TRANSITION_STEPS_PER_SEC)

typedef struct {
    uint16_t start[APP_LEDC_CHANNEL_COUNT];
    uint16_t target[APP_LEDC_CHANNEL_COUNT];
    uint32_t total_ms;
    uint32_t elapsed_ms;
    bool     active;
} transition_t;

static transition_t s_trans;
static TimerHandle_t s_trans_timer;
static bool s_is_on = false;

/* ── Helpers ──────────────────────────────────────────────────────────── */

static void set_duty_all(const uint16_t duties[APP_LEDC_CHANNEL_COUNT])
{
    for (int ch = 0; ch < APP_LEDC_CHANNEL_COUNT; ch++) {
        ledc_set_duty(APP_LEDC_SPEED_MODE, (ledc_channel_t)ch, duties[ch]);
        ledc_update_duty(APP_LEDC_SPEED_MODE, (ledc_channel_t)ch);
    }
}

static void transition_tick(TimerHandle_t xTimer)
{
    (void)xTimer;
    if (!s_trans.active) return;

    s_trans.elapsed_ms += TRANSITION_TICK_MS;

    uint16_t duties[APP_LEDC_CHANNEL_COUNT];
    if (s_trans.elapsed_ms >= s_trans.total_ms) {
        for (int ch = 0; ch < APP_LEDC_CHANNEL_COUNT; ch++) {
            duties[ch] = s_trans.target[ch];
        }
        s_trans.active = false;
        xTimerStop(s_trans_timer, 0);
    } else {
        /* REQ-FW-011: linear interpolation */
        uint32_t frac = s_trans.elapsed_ms * 1000U / s_trans.total_ms;
        for (int ch = 0; ch < APP_LEDC_CHANNEL_COUNT; ch++) {
            int32_t delta = (int32_t)s_trans.target[ch] - (int32_t)s_trans.start[ch];
            duties[ch] = (uint16_t)((int32_t)s_trans.start[ch] + delta * (int32_t)frac / 1000);
        }
    }
    set_duty_all(duties);
}

static void start_transition(const uint16_t target[APP_LEDC_CHANNEL_COUNT], uint32_t ms)
{
    for (int ch = 0; ch < APP_LEDC_CHANNEL_COUNT; ch++) {
        s_trans.start[ch]  = (uint16_t)ledc_get_duty(APP_LEDC_SPEED_MODE, (ledc_channel_t)ch);
        s_trans.target[ch] = target[ch];
    }
    if (ms == 0U) {
        set_duty_all(target);
        s_trans.active = false;
        return;
    }
    s_trans.total_ms   = ms;
    s_trans.elapsed_ms = 0U;
    s_trans.active     = true;
    xTimerStart(s_trans_timer, 0);
}

/* ── Public API ───────────────────────────────────────────────────────── */

/* REQ-FW-010 REQ-FW-012 REQ-ELEC-022 */
void lighting_control_init(void)
{
    /* REQ-ELEC-022: Configure LEDC timer at APP_LEDC_FREQUENCY_HZ (2000 Hz) */
    ledc_timer_config_t timer_cfg = {
        .speed_mode      = APP_LEDC_SPEED_MODE,
        .timer_num       = APP_LEDC_TIMER,
        .duty_resolution = APP_LEDC_DUTY_RES,
        .freq_hz         = APP_LEDC_FREQUENCY_HZ,
        .clk_cfg         = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer_cfg));

    for (int ch = 0; ch < APP_LEDC_CHANNEL_COUNT; ch++) {
        ledc_channel_config_t ch_cfg = {
            .gpio_num   = s_gpio[ch],
            .speed_mode = APP_LEDC_SPEED_MODE,
            .channel    = (ledc_channel_t)ch,
            .timer_sel  = APP_LEDC_TIMER,
            .duty       = 0U,
            .hpoint     = 0,
        };
        ESP_ERROR_CHECK(ledc_channel_config(&ch_cfg));
    }

    s_trans_timer = xTimerCreate("lc_trans", pdMS_TO_TICKS(TRANSITION_TICK_MS),
                                  pdTRUE, NULL, transition_tick);

    /* REQ-FW-012: restore last state from device_state */
    const device_state_t *st = device_state_get();
    if (st->on_off) {
        s_is_on = true;
        if (st->color_mode == COLOR_MODE_CCT) {
            lighting_control_set_cct(cct_mired_to_kelvin(st->color_temperature_mireds),
                                     st->brightness, 0U);
        } else if (st->color_mode == COLOR_MODE_RGB) {
            lighting_control_set_rgb(st->color_rgb.r, st->color_rgb.g, st->color_rgb.b,
                                     st->brightness, 0U);
        }
    }

    ESP_LOGI(TAG, "LEDC init OK — %d Hz, %d-bit", APP_LEDC_FREQUENCY_HZ, 14);
}

/* REQ-FW-011 REQ-PHOT-004 */
void lighting_control_set_cct(uint16_t kelvin, uint8_t brightness_percent, uint32_t transition_ms)
{
    cct_mix_t mix = cct_mixer_compute(kelvin, brightness_percent);
    uint16_t duties[APP_LEDC_CHANNEL_COUNT] = {0, 0, 0, mix.ww_duty, mix.cw_duty};
    start_transition(duties, transition_ms);
    s_is_on = (brightness_percent > 0U);
}

/* REQ-PHOT-008 */
void lighting_control_set_rgb(uint8_t r, uint8_t g, uint8_t b,
                               uint8_t brightness_percent, uint32_t transition_ms)
{
    rgb_output_t out = rgb_mapper_compute(r, g, b, brightness_percent);
    uint16_t duties[APP_LEDC_CHANNEL_COUNT] = {
        out.r_duty, out.g_duty, out.b_duty, out.ww_duty, out.cw_duty
    };
    start_transition(duties, transition_ms);
    s_is_on = (brightness_percent > 0U);
}

/* REQ-MATTER-006 */
void lighting_control_set_hsv(uint8_t hue, uint8_t sat, uint8_t val, uint32_t transition_ms)
{
    uint8_t r, g, b;
    rgb_mapper_hsv_to_rgb(hue, sat, val, &r, &g, &b);
    lighting_control_set_rgb(r, g, b, val * 100U / 254U, transition_ms);
}

/* REQ-MATTER-006 */
void lighting_control_set_xy(uint16_t x_fixed, uint16_t y_fixed,
                              uint8_t brightness_percent, uint32_t transition_ms)
{
    uint8_t r, g, b;
    rgb_mapper_xy_to_rgb(x_fixed, y_fixed, brightness_percent, &r, &g, &b);
    lighting_control_set_rgb(r, g, b, brightness_percent, transition_ms);
}

/* REQ-FW-011 */
void lighting_control_set_brightness(uint8_t brightness_percent, uint32_t transition_ms)
{
    /* Scale all currently active channels proportionally */
    uint16_t duties[APP_LEDC_CHANNEL_COUNT];
    uint16_t new_base = dimming_curve_percent_to_duty(brightness_percent);
    uint16_t cur_base = dimming_curve_percent_to_duty(
        dimming_curve_duty_to_percent(ledc_get_duty(APP_LEDC_SPEED_MODE, 0)));
    if (cur_base == 0U) cur_base = 1U;

    for (int ch = 0; ch < APP_LEDC_CHANNEL_COUNT; ch++) {
        uint32_t cur = ledc_get_duty(APP_LEDC_SPEED_MODE, (ledc_channel_t)ch);
        duties[ch] = (uint16_t)(cur * new_base / cur_base);
    }
    start_transition(duties, transition_ms);
}

void lighting_control_off(uint32_t transition_ms)
{
    uint16_t zeros[APP_LEDC_CHANNEL_COUNT] = {0};
    start_transition(zeros, transition_ms);
    s_is_on = false;
}

/* REQ-PHOT-014: ≥95% lumen output within 0.5s */
void lighting_control_on(uint32_t transition_ms)
{
    /* Restore current mode — lighting_control_set_* will be called by matter_bridge */
    s_is_on = true;
    (void)transition_ms;
}

/* REQ-FW-014: Matter Identify cluster blink sequence */
void lighting_control_identify(uint16_t duration_s)
{
    ESP_LOGI(TAG, "Identify: blinking for %u seconds", duration_s);
    /* TODO: implement blink task in Phase 4 matter_bridge integration */
    (void)duration_s;
}

bool lighting_control_is_on(void)
{
    return s_is_on;
}
