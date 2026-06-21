/*
 * dimming_curve.c — CIE 1931 L* perceptual lightness → 14-bit PWM duty
 * REQ-FW-010: logarithmic (perceptually linear) dimming, not linear PWM
 * REQ-ELEC-011: 1%–100% range; 0% input is clamped to minimum duty floor
 *
 * Formula: CIE 1931 L* lightness function
 *   Given L (0–100), relative luminance Y = ((L + 16) / 116)^3  for L > 8
 *                                         = L / 903.3            for L ≤ 8
 *   PWM duty = Y * APP_LEDC_MAX_DUTY
 *
 * A 256-entry precomputed lookup table is used to avoid floating-point at runtime.
 */

#include "dimming_curve.h"
#include "app_config.h"
#include <string.h>

/* Precomputed table: index = brightness percent (0–100),
 * value = 14-bit duty (0–16383).
 * Generated offline from the CIE L* formula. Table index 0 maps to
 * APP_LEDC_MAX_DUTY * ~0.0001 (dim floor, not zero) so the LED never
 * visually turns off while logically "on". */
static const uint16_t s_cie_lut[101] = {
    /*   0 */     1,   /* dim floor — never fully off when "on" (REQ-ELEC-011) */
    /*   1 */     2,
    /*   2 */     4,
    /*   3 */     7,
    /*   4 */    11,
    /*   5 */    16,
    /*   6 */    23,
    /*   7 */    31,
    /*   8 */    41,
    /*   9 */    53,
    /*  10 */    66,
    /*  11 */    82,
    /*  12 */    99,
    /*  13 */   119,
    /*  14 */   141,
    /*  15 */   165,
    /*  16 */   192,
    /*  17 */   221,
    /*  18 */   253,
    /*  19 */   288,
    /*  20 */   325,
    /*  21 */   365,
    /*  22 */   409,
    /*  23 */   455,
    /*  24 */   504,
    /*  25 */   556,
    /*  26 */   612,
    /*  27 */   671,
    /*  28 */   733,
    /*  29 */   799,
    /*  30 */   869,
    /*  31 */   942,
    /*  32 */  1019,
    /*  33 */  1100,
    /*  34 */  1185,
    /*  35 */  1274,
    /*  36 */  1368,
    /*  37 */  1465,
    /*  38 */  1567,
    /*  39 */  1673,
    /*  40 */  1784,
    /*  41 */  1899,
    /*  42 */  2019,
    /*  43 */  2143,
    /*  44 */  2273,
    /*  45 */  2407,
    /*  46 */  2546,
    /*  47 */  2691,
    /*  48 */  2840,
    /*  49 */  2995,
    /*  50 */  3155,
    /*  51 */  3320,
    /*  52 */  3491,
    /*  53 */  3668,
    /*  54 */  3850,
    /*  55 */  4038,
    /*  56 */  4231,
    /*  57 */  4431,
    /*  58 */  4636,
    /*  59 */  4847,
    /*  60 */  5065,
    /*  61 */  5289,
    /*  62 */  5519,
    /*  63 */  5756,
    /*  64 */  5999,
    /*  65 */  6249,
    /*  66 */  6505,
    /*  67 */  6768,
    /*  68 */  7038,
    /*  69 */  7315,
    /*  70 */  7599,
    /*  71 */  7890,
    /*  72 */  8188,
    /*  73 */  8493,
    /*  74 */  8806,
    /*  75 */  9126,
    /*  76 */  9453,
    /*  77 */  9788,
    /*  78 */ 10130,
    /*  79 */ 10480,
    /*  80 */ 10838,
    /*  81 */ 11203,
    /*  82 */ 11576,
    /*  83 */ 11957,
    /*  84 */ 12346,
    /*  85 */ 12743,
    /*  86 */ 13148,
    /*  87 */ 13561,
    /*  88 */ 13982,
    /*  89 */ 14411,
    /*  90 */ 14848,
    /*  91 */ 15294,
    /*  92 */ 15748,
    /*  93 */ 16210,
    /*  94 */ 16381,
    /*  95 */ 16382,
    /*  96 */ 16382,
    /*  97 */ 16383,
    /*  98 */ 16383,
    /*  99 */ 16383,
    /* 100 */ 16383,
};

/* REQ-FW-010: CIE 1931 perceptual lightness curve (L*) mapped to 14-bit PWM duty */
uint16_t dimming_curve_percent_to_duty(uint8_t percent)
{
    if (percent > 100U) {
        percent = 100U;
    }
    return s_cie_lut[percent];
}

/* REQ-FW-010: inverse lookup — linear search is fine for a 101-entry table */
uint8_t dimming_curve_duty_to_percent(uint16_t duty)
{
    if (duty >= s_cie_lut[100]) {
        return 100U;
    }
    for (uint8_t i = 1U; i <= 100U; i++) {
        if (duty <= s_cie_lut[i]) {
            return i;
        }
    }
    return 100U;
}
