#include <assert.h>
#include "dimming.h"

int main(void)
{
    unsigned previous = 0;
    for (unsigned adc = 0; adc <= 4095; ++adc) {
        unsigned ticks = pwm_ticks(adc);
        assert(ticks >= previous);
        double current = 1.0 - 5.0 * ticks / PWM_PERIOD / (0.22 * 21);
        double target = 1.0 - 0.95 * adc / 4095;
        assert(current > target - 0.001 && current < target + 0.001);
        previous = ticks;
    }
}
