/*
 * rgb_mapper.c — RGB/HSV/XY → 5-channel RGBCCT PWM output mapping
 * REQ-PHOT-008: 16M addressable colour combinations (8-bit per channel)
 * REQ-ELEC-023: independent per-channel control with brightness scaling
 */

#include "rgb_mapper.h"
#include "dimming_curve.h"
#include "app_config.h"

/* REQ-PHOT-008 REQ-ELEC-023 */
rgb_output_t rgb_mapper_compute(uint8_t r, uint8_t g, uint8_t b, uint8_t brightness_percent)
{
    rgb_output_t out;
    uint16_t base_duty = dimming_curve_percent_to_duty(brightness_percent);

    /* Scale each channel by brightness, then by channel value (0–255) */
    out.r_duty  = (uint16_t)((uint32_t)base_duty * r  / 255U);
    out.g_duty  = (uint16_t)((uint32_t)base_duty * g  / 255U);
    out.b_duty  = (uint16_t)((uint32_t)base_duty * b  / 255U);
    /* WW/CW are off in pure RGB mode */
    out.ww_duty = 0U;
    out.cw_duty = 0U;

    return out;
}

/* REQ-MATTER-006: Matter Color Control cluster HSV colour mode */
void rgb_mapper_hsv_to_rgb(uint8_t hue, uint8_t sat, uint8_t val,
                            uint8_t *r_out, uint8_t *g_out, uint8_t *b_out)
{
    /* Matter hue: 0–254 maps to 0°–360°; sat/val: 0–254 */
    if (sat == 0U) {
        *r_out = val; *g_out = val; *b_out = val;
        return;
    }

    uint16_t h_deg = (uint16_t)((uint32_t)hue * 360U / 254U);
    uint8_t  s     = sat;
    uint8_t  v     = val;

    uint8_t  region  = (uint8_t)(h_deg / 60U);
    uint16_t frac    = (uint16_t)(((uint32_t)h_deg - (uint32_t)region * 60U) * 255U / 60U);
    uint8_t  p       = (uint8_t)((uint32_t)v * (255U - s) / 255U);
    uint8_t  q       = (uint8_t)((uint32_t)v * (255U - ((uint32_t)s * frac / 255U)) / 255U);
    uint8_t  t_val   = (uint8_t)((uint32_t)v * (255U - ((uint32_t)s * (255U - frac) / 255U)) / 255U);

    switch (region) {
        case 0: *r_out = v;     *g_out = t_val; *b_out = p;     break;
        case 1: *r_out = q;     *g_out = v;     *b_out = p;     break;
        case 2: *r_out = p;     *g_out = v;     *b_out = t_val; break;
        case 3: *r_out = p;     *g_out = q;     *b_out = v;     break;
        case 4: *r_out = t_val; *g_out = p;     *b_out = v;     break;
        default: *r_out = v;    *g_out = p;     *b_out = q;     break;
    }
}

/* REQ-MATTER-006: Matter Color Control cluster XY colour mode
 * x_fixed and y_fixed are in Matter's fixed-point format (divide by 65536 for float).
 * Converts CIE 1931 xy chromaticity to sRGB via the D65-adapted matrix. */
void rgb_mapper_xy_to_rgb(uint16_t x_fixed, uint16_t y_fixed, uint8_t brightness_percent,
                           uint8_t *r_out, uint8_t *g_out, uint8_t *b_out)
{
    /* xy chromaticity → XYZ → sRGB (D65 white point)
     * Using integer arithmetic scaled by 1000 */
    uint32_t x1000 = (uint32_t)x_fixed * 1000U / 65536U;
    uint32_t y1000 = (uint32_t)y_fixed * 1000U / 65536U;

    if (y1000 == 0U) {
        *r_out = 0U; *g_out = 0U; *b_out = 0U;
        return;
    }

    uint32_t bri   = (uint32_t)brightness_percent * 255U / 100U;
    uint32_t z1000 = 1000U - x1000 - y1000;

    /* XYZ normalised to Y=1 */
    uint32_t X = x1000 * bri / y1000;
    uint32_t Y = bri;
    uint32_t Z = z1000 * bri / y1000;

    /* sRGB matrix (D65), coefficients × 1000:
     * R =  3.2404*X - 1.5371*Y - 0.4985*Z
     * G = -0.9693*X + 1.8760*Y + 0.0416*Z
     * B =  0.0556*X - 0.2040*Y + 1.0572*Z */
    int32_t r32 = (int32_t)(3240U * X - 1537U * Y - 499U * Z) / 1000;
    int32_t g32 = (int32_t)(2U * 1000U * bri + 416U * Z - 969U * X) / 1000;
    int32_t b32 = (int32_t)(1057U * Z - 204U * Y + 56U * X) / 1000;

    /* Clamp to [0, 255] */
    *r_out = (uint8_t)(r32 < 0 ? 0 : (r32 > 255 ? 255 : (uint8_t)r32));
    *g_out = (uint8_t)(g32 < 0 ? 0 : (g32 > 255 ? 255 : (uint8_t)g32));
    *b_out = (uint8_t)(b32 < 0 ? 0 : (b32 > 255 ? 255 : (uint8_t)b32));
}
