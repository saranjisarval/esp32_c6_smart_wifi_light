/*
 * test_cct_mixer.c — Host-side unit tests for CCT channel mixing
 * REQ-PHOT-004, REQ-PHOT-005
 */

#include "unity.h"
#include "cct_mixer.h"
#include "app_config.h"

void test_full_warm_at_2700k(void)
{
    /* At 2700K: WW should dominate, CW should be near 0 */
    cct_mix_t mix = cct_mixer_compute(APP_CCT_WARM_K, 100);
    TEST_ASSERT_GREATER_THAN(0, mix.ww_duty);
    TEST_ASSERT_EQUAL_UINT16(0, mix.cw_duty);
}

void test_full_cool_at_6500k(void)
{
    /* At 6500K: CW should dominate, WW should be near 0 */
    cct_mix_t mix = cct_mixer_compute(APP_CCT_COOL_K, 100);
    TEST_ASSERT_GREATER_THAN(0, mix.cw_duty);
    TEST_ASSERT_EQUAL_UINT16(0, mix.ww_duty);
}

void test_midpoint_is_balanced(void)
{
    uint16_t mid_k = (APP_CCT_WARM_K + APP_CCT_COOL_K) / 2U;
    cct_mix_t mix = cct_mixer_compute(mid_k, 100);
    /* Both channels should be roughly equal (±5%) */
    int diff = (int)mix.ww_duty - (int)mix.cw_duty;
    if (diff < 0) diff = -diff;
    TEST_ASSERT_LESS_THAN((int)(mix.ww_duty / 20 + 1), diff);
}

void test_brightness_scaling(void)
{
    cct_mix_t mix100 = cct_mixer_compute(3000, 100);
    cct_mix_t mix50  = cct_mixer_compute(3000, 50);
    /* 50% brightness should yield roughly half the duty of 100% */
    TEST_ASSERT_LESS_THAN(mix100.ww_duty, mix50.ww_duty * 2 + 100);
}

void test_out_of_range_clamped(void)
{
    cct_mix_t lo = cct_mixer_compute(1000, 100);  /* below 2700K */
    cct_mix_t hi = cct_mixer_compute(9000, 100);  /* above 6500K */
    cct_mix_t warm = cct_mixer_compute(APP_CCT_WARM_K, 100);
    cct_mix_t cool = cct_mixer_compute(APP_CCT_COOL_K, 100);
    TEST_ASSERT_EQUAL_UINT16(warm.ww_duty, lo.ww_duty);
    TEST_ASSERT_EQUAL_UINT16(cool.cw_duty, hi.cw_duty);
}

void test_mired_kelvin_round_trip(void)
{
    uint16_t mired = cct_kelvin_to_mired(3000);
    uint16_t back  = cct_mired_to_kelvin(mired);
    TEST_ASSERT_INT_WITHIN(20, 3000, back);
}

void app_main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_full_warm_at_2700k);
    RUN_TEST(test_full_cool_at_6500k);
    RUN_TEST(test_midpoint_is_balanced);
    RUN_TEST(test_brightness_scaling);
    RUN_TEST(test_out_of_range_clamped);
    RUN_TEST(test_mired_kelvin_round_trip);
    UNITY_END();
}
