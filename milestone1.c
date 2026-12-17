#include "stm32f4xx.h"

static void delay_ms(uint32_t ms) {
    for (uint32_t i = 0U; i < ms; i++) {
        volatile uint32_t count = 1600U; /* ~1 ms at 16 MHz; calibrate on scope */
        while (count > 0U) {
            count--;
        }
    }
}

int main(void) {
    /* 1. Enable AHB1 peripheral clock for GPIOA (bit 0) */
    RCC->AHB1ENR |= (1U << 0);

    /* 2. Clear MODER5 (bits 11:10), then set 01 (General purpose output) */
    GPIOA->MODER &= ~(3U << (5U * 2U));
    GPIOA->MODER |=  (1U << (5U * 2U));

    /* 3. Push-pull output type (OT5 = 0) & no pull-up/pull-down (PUPDR5 = 00) */
    GPIOA->OTYPER &= ~(1U << 5U);
    GPIOA->PUPDR  &= ~(3U << (5U * 2U));

    while (1) {
        GPIOA->BSRR = (1U << 5U);        /* Atomic set PA5 HIGH (LED ON) */
        delay_ms(500U);
        GPIOA->BSRR = (1U << (5U + 16U)); /* Atomic reset PA5 LOW (LED OFF) */
        delay_ms(500U);
    }
}
