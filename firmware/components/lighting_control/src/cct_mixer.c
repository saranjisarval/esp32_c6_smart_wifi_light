/*
 * cct_mixer.c — Warm White / Cool White channel mixing for target CCT
 * REQ-PHOT-004: tunable 2700K–6500K continuous
 * REQ-PHOT-005: ±200K accuracy of target CCT
 *
 * Mixing model: linear interpolation of WW and CW duty across the CCT range.
 * Brightness is applied after mixing via the CIE dimming curve.
 *
 *   ww_ratio = (APP_CCT_COOL_K - kelvin) / (APP_CCT_COOL_K - APP_CCT_WARM_K)
 *   cw_ratio = 1.0 - ww_ratio
 *   ww_duty  = dimming_curve_percent_to_duty(brightness) * ww_ratio
 *   cw_duty  = dimming_curve_percent_to_duty(brightness) * cw_ratio
 */

#include "cct_mixer.h"
#include "dimming_curve.h"
#include "app_config.h"

/* REQ-PHOT-004 REQ-PHOT-005 */
cct_mix_t cct_mixer_compute(uint16_t kelvin, uint8_t brightness_percent)
{
    cct_mix_t result;

    /* Clamp to supported CCT range */
    if (kelvin < APP_CCT_WARM_K) kelvin = APP_CCT_WARM_K;
    if (kelvin > APP_CCT_COOL_K) kelvin = APP_CCT_COOL_K;

    uint16_t base_duty = dimming_curve_percent_to_duty(brightness_percent);

    /* ww_ratio: 1.0 at 2700K, 0.0 at 6500K — scaled to 0–1000 for integer math */
    uint32_t span    = (uint32_t)(APP_CCT_COOL_K - APP_CCT_WARM_K);
    uint32_t ww_frac = (uint32_t)(APP_CCT_COOL_K - kelvin) * 1000U / span;
    uint32_t cw_frac = 1000U - ww_frac;

    result.ww_duty = (uint16_t)((uint32_t)base_duty * ww_frac / 1000U);
    result.cw_duty = (uint16_t)((uint32_t)base_duty * cw_frac / 1000U);

    return result;
}

uint16_t cct_mired_to_kelvin(uint16_t mired)
{
    if (mired == 0U) return APP_CCT_COOL_K;
    return (uint16_t)(1000000UL / mired);
}

uint16_t cct_kelvin_to_mired(uint16_t kelvin)
{
    if (kelvin == 0U) return APP_MIRED_WARM;
    return (uint16_t)(1000000UL / kelvin);
}
