#pragma once

// XL6001: Iled = (0.22 V * 21 - Vpwm) / (20 * (R7 || R10)).
// R8 + R9 = 20 * R6. At 5 V, 95% current reduction needs 4.389 V.
enum { PWM_PERIOD = 1000, DIM_LIMIT = 878, ADC_MAX = 4095 };

static inline unsigned pwm_ticks(unsigned adc)
{
    return (adc * DIM_LIMIT + ADC_MAX / 2) / ADC_MAX;
}
