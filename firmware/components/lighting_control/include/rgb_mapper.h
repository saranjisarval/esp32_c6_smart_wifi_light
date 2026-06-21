#pragma once
#include <stdint.h>

/*
 * rgb_mapper.h — RGB (0-255 per channel) → 5-channel RGBCCT PWM duties
 * REQ-PHOT-008: 16M addressable colour combinations (8-bit per channel RGB)
 * REQ-ELEC-023: independent per-channel control with brightness scaling
 */

typedef struct {
    uint16_t r_duty;
    uint16_t g_duty;
    uint16_t b_duty;
    uint16_t ww_duty;   /* blended warm white contribution */
    uint16_t cw_duty;   /* blended cool white contribution */
} rgb_output_t;

/* REQ-PHOT-008 REQ-ELEC-023 */
rgb_output_t rgb_mapper_compute(uint8_t r, uint8_t g, uint8_t b, uint8_t brightness_percent);

/* HSV → RGB helper (for Matter Color Control HSV mode) */
void rgb_mapper_hsv_to_rgb(uint8_t hue, uint8_t sat, uint8_t val,
                            uint8_t *r_out, uint8_t *g_out, uint8_t *b_out);

/* XY (CIE 1931 chromaticity) → RGB helper (for Matter Color Control XY mode) */
void rgb_mapper_xy_to_rgb(uint16_t x_fixed, uint16_t y_fixed, uint8_t brightness_percent,
                           uint8_t *r_out, uint8_t *g_out, uint8_t *b_out);
