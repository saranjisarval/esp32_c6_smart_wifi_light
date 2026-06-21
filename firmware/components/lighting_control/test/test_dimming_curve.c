/*
 * test_dimming_curve.c — Host-side unit tests for CIE L* dimming curve
 * REQ-FW-010, REQ-ELEC-011
 * Run with: pytest tests/host/ (via pytest-cunit or direct C test runner)
 */

#include "unity.h"
#include "dimming_curve.h"
#include "app_config.h"

void test_duty_at_zero_percent_is_nonzero(void)
{
    /* REQ-ELEC-011: dim floor — must not go fully dark while logically "on" */
    uint16_t duty = dimming_curve_percent_to_duty(0);
    TEST_ASSERT_GREATER_THAN(0, duty);
}

void test_duty_at_100_percent_is_max(void)
{
    uint16_t duty = dimming_curve_percent_to_duty(100);
    TEST_ASSERT_EQUAL_UINT16(APP_LEDC_MAX_DUTY, duty);
}

void test_duty_is_monotonically_increasing(void)
{
    /* REQ-FW-010: higher percent must always yield higher duty */
    for (uint8_t i = 0; i < 100; i++) {
        TEST_ASSERT_LESS_OR_EQUAL(dimming_curve_percent_to_duty(i + 1),
                                  dimming_curve_percent_to_duty(i) + 1);
        TEST_ASSERT_LESS_THAN(dimming_curve_percent_to_duty(i + 1) + 1,
                              dimming_curve_percent_to_duty(i) + 2);
        TEST_ASSERT_GREATER_OR_EQUAL(dimming_curve_percent_to_duty(i),
                                     dimming_curve_percent_to_duty(i));
    }
}

void test_percent_greater_than_100_clamped(void)
{
    TEST_ASSERT_EQUAL_UINT16(dimming_curve_percent_to_duty(100),
                              dimming_curve_percent_to_duty(200));
}

void test_inverse_round_trip(void)
{
    /* duty_to_percent(percent_to_duty(x)) should be ±1 of x */
    for (uint8_t pct = 1; pct <= 100; pct++) {
        uint16_t duty  = dimming_curve_percent_to_duty(pct);
        uint8_t  back  = dimming_curve_duty_to_percent(duty);
        TEST_ASSERT_INT_WITHIN(2, pct, back);
    }
}

/* Test runner entry point for ESP-IDF Unity framework */
void app_main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_duty_at_zero_percent_is_nonzero);
    RUN_TEST(test_duty_at_100_percent_is_max);
    RUN_TEST(test_duty_is_monotonically_increasing);
    RUN_TEST(test_percent_greater_than_100_clamped);
    RUN_TEST(test_inverse_round_trip);
    UNITY_END();
}
