#pragma once
#include <stdint.h>

/*
 * cct_mixer.h — Warm White / Cool White channel ratio for target CCT
 * REQ-PHOT-004: tunable 2700K–6500K continuous
 * REQ-PHOT-005: ±200K accuracy of target CCT across range
 */

typedef struct {
    uint16_t ww_duty;   /* Warm White 14-bit PWM duty */
    uint16_t cw_duty;   /* Cool White 14-bit PWM duty */
} cct_mix_t;

/* REQ-PHOT-004 REQ-PHOT-005 */
cct_mix_t cct_mixer_compute(uint16_t kelvin, uint8_t brightness_percent);

/* Convert mired (Matter Color Control cluster unit) to Kelvin */
uint16_t cct_mired_to_kelvin(uint16_t mired);

/* Convert Kelvin to mired */
uint16_t cct_kelvin_to_mired(uint16_t kelvin);
