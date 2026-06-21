#pragma once

/*
 * app_config.h — Board-level hardware configuration
 *
 * THIS IS THE ONLY FILE THAT CHANGES BETWEEN DEV BOARD AND PRODUCTION PCB.
 * All GPIO, LEDC, and board-specific constants live here.
 * No other source file may contain literal GPIO numbers or board-specific magic values.
 *
 * Current target: ESP32-C6 DevKit (official Espressif development board)
 */

#include <driver/ledc.h>

/* ── LED PWM channel GPIO assignments ──────────────────────────────────────
 * REQ-ELEC-020: 5-channel RGBCCT (Red, Green, Blue, Warm White, Cool White)
 * Adjust GPIOs to match your LED driver board wiring on the DevKit.
 */
#define APP_LED_RED_GPIO        3   /* LEDC channel 0 */
#define APP_LED_GREEN_GPIO      4   /* LEDC channel 1 */
#define APP_LED_BLUE_GPIO       5   /* LEDC channel 2 */
#define APP_LED_WW_GPIO         6   /* LEDC channel 3 — Warm White ≈2700K */
#define APP_LED_CW_GPIO         7   /* LEDC channel 4 — Cool White ≈6500K */

/* ── LEDC (PWM) configuration ────────────────────────────────────────────
 * REQ-ELEC-022: PWM frequency ≥1000 Hz; 2000 Hz chosen to eliminate camera flicker
 * REQ-ELEC-023: 14-bit resolution (16384 steps) for smooth gradients
 */
#define APP_LEDC_SPEED_MODE     LEDC_LOW_SPEED_MODE
#define APP_LEDC_TIMER          LEDC_TIMER_0
#define APP_LEDC_DUTY_RES       LEDC_TIMER_14_BIT
#define APP_LEDC_FREQUENCY_HZ   2000U
#define APP_LEDC_MAX_DUTY       ((1U << 14) - 1U)   /* 16383 */

/* LEDC channel index per LED colour — must be contiguous starting at 0 */
#define APP_LEDC_CH_RED         0
#define APP_LEDC_CH_GREEN       1
#define APP_LEDC_CH_BLUE        2
#define APP_LEDC_CH_WW          3
#define APP_LEDC_CH_CW          4
#define APP_LEDC_CHANNEL_COUNT  5

/* ── Status / indicator LED (on-board RGB LED of ESP32-C6 DevKit) ────────
 * Used by Matter Identify cluster (REQ-FW-014) and commissioning UX.
 * Not present on production PCB — guarded by #ifdef for portability.
 */
#define APP_STATUS_LED_GPIO     8
#define APP_STATUS_LED_ACTIVE_HIGH  1

/* ── CCT colour temperature limits ──────────────────────────────────────
 * REQ-PHOT-004: tunable 2700K–6500K
 * REQ-MATTER-006: Color Control cluster uses mireds (1,000,000 / K)
 */
#define APP_CCT_WARM_K          2700U
#define APP_CCT_COOL_K          6500U
#define APP_MIRED_WARM          370U    /* 1000000 / 2700 ≈ 370 */
#define APP_MIRED_COOL          153U    /* 1000000 / 6500 ≈ 153 */

/* ── Dimming limits ───────────────────────────────────────────────────────
 * REQ-ELEC-011: 1%–100% perceptible smooth dimming
 */
#define APP_DIM_MIN_PERCENT     1U
#define APP_DIM_MAX_PERCENT     100U
