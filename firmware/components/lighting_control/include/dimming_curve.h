#pragma once
#include <stdint.h>

/*
 * dimming_curve.h — Perceptually linear (CIE 1931 L*) dimming
 * REQ-FW-010: logarithmic dimming response, not linear PWM duty-cycle mapping
 * REQ-ELEC-011: 1%–100% perceptible smooth dimming
 */

/* REQ-FW-010 REQ-ELEC-011 */
uint16_t dimming_curve_percent_to_duty(uint8_t percent);

/* Inverse: 14-bit duty → perceptual percent (0–100). Used for state readback. */
uint8_t dimming_curve_duty_to_percent(uint16_t duty);
