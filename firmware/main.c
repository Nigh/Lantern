#include "py32f0xx.h"
#include "dimming.h"

static void delay_us(unsigned us)
{
    SysTick->LOAD = 8 * us - 1; // SDK starts HSI at 8 MHz
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;
    while (!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk)) {}
    SysTick->CTRL = 0;
}

static unsigned read_pot(void)
{
    unsigned sum = 0;
    for (unsigned i = 0; i < 16; ++i) {
        // Single conversion clears ADEN on this board.
        ADC1->CR = ADC_CR_ADEN;
        delay_us(10);
        ADC1->CR = ADC_CR_ADSTART;
        while (!(ADC1->ISR & ADC_ISR_EOC)) {}
        sum += ADC1->DR;
    }
    return (sum + 8) / 16;
}

int main(void)
{
    RCC->IOPENR |= RCC_IOPENR_GPIOAEN;
    RCC->APBENR2 |= RCC_APBENR2_ADCEN | RCC_APBENR2_TIM1EN;

    // PA0 analog, PA3 AF13 TIM1_CH1, PA4 LED_EN initially low. Keep SWD.
    GPIOA->AFR[0] = (GPIOA->AFR[0] & ~(15u << 12)) | (13u << 12);
    GPIOA->MODER = (GPIOA->MODER & ~((3u << 6) | (3u << 8)))
                 | 3u | (2u << 6) | (1u << 8);

    ADC1->CR = ADC_CR_ADCAL;
    while (ADC1->CR & ADC_CR_ADCAL) {}
    delay_us(10);
    ADC1->SMPR = ADC_SMPR_SMP;
    ADC1->CHSELR = ADC_CHSELR_CHSEL0;
    delay_us(10000); // RV1 and C3 settle

    TIM1->ARR = PWM_PERIOD - 1;
    TIM1->CCR1 = pwm_ticks(read_pot());
    TIM1->CCMR1 = TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1PE;
    TIM1->CCER = TIM_CCER_CC1E;
    TIM1->BDTR = TIM_BDTR_MOE;
    TIM1->EGR = TIM_EGR_UG;
    TIM1->CR1 = TIM_CR1_CEN;

    delay_us(160000); // Charge C11 before enabling the boost converter.
    GPIOA->BSRR = 1u << 4;
    for (;;) {
        TIM1->CCR1 = pwm_ticks(read_pot());
    }
}
