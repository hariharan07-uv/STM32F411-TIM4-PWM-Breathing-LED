#include <stdint.h>

// Base addresses for STM32F411
#define RCC_BASE        0x40023800UL
#define GPIOD_BASE      0x40020C00UL
#define TIM4_BASE       0x40000800UL

// RCC registers
#define RCC_AHB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x40))

// GPIOD registers (PD12 -> TIM4_CH1 on Alternate Function AF2)
#define GPIOD_MODER     (*(volatile uint32_t *)(GPIOD_BASE + 0x00))
#define GPIOD_AFRH      (*(volatile uint32_t *)(GPIOD_BASE + 0x24)) // Alternate Function High Reg (Pins 8..15)

// TIM4 registers (16-bit General-Purpose Timer on APB1)
#define TIM4_CR1        (*(volatile uint32_t *)(TIM4_BASE + 0x00)) // Control Register 1
#define TIM4_EGR        (*(volatile uint32_t *)(TIM4_BASE + 0x14)) // Event Generation Register
#define TIM4_CCMR1      (*(volatile uint32_t *)(TIM4_BASE + 0x18)) // Capture/Compare Mode Reg 1
#define TIM4_CCER       (*(volatile uint32_t *)(TIM4_BASE + 0x20)) // Capture/Compare Enable Reg
#define TIM4_PSC        (*(volatile uint32_t *)(TIM4_BASE + 0x28)) // Prescaler Register
#define TIM4_ARR        (*(volatile uint32_t *)(TIM4_BASE + 0x2C)) // Auto-Reload Register
#define TIM4_CCR1       (*(volatile uint32_t *)(TIM4_BASE + 0x34)) // Capture/Compare Reg 1 (Duty Cycle)

static void delay(volatile uint32_t count) {
    while (count--) {
        __asm__("nop");
    }
}

int main(void) {
    // 1. Enable clocks for GPIOD (AHB1 bit 3) and TIM4 (APB1 bit 2)
    RCC_AHB1ENR |= (1U << 3);
    RCC_APB1ENR |= (1U << 2);

    // 2. Configure PD12 as Alternate Function Mode (Bits 25:24 = 10)
    GPIOD_MODER &= ~(3U << (12 * 2));
    GPIOD_MODER |=  (2U << (12 * 2));

    // 3. Select AF2 (TIM4_CH1) for PD12 in GPIOD_AFRH
    // AFRH controls pins 8..15 (4 bits per pin). PD12 = (12 - 8) * 4 = Bit 16..19
    GPIOD_AFRH &= ~(0xFU << 16);
    GPIOD_AFRH |=  (2U   << 16); // AF2 = 0010

    // 4. Configure TIM4 Timebase for 1 kHz PWM (16 MHz HSI clock)
    // Prescaler = 16 - 1 -> Timer tick = 16,000,000 / 16 = 1 MHz (1 us per tick)
    TIM4_PSC = 16U - 1U;

    // Auto-Reload = 1000 - 1 -> PWM period = 1000 ticks * 1 us = 1 ms (1 kHz PWM frequency)
    TIM4_ARR = 1000U - 1U;

    // Initial duty cycle = 0 (LED OFF)
    TIM4_CCR1 = 0U;

    // 5. Configure Channel 1 in PWM Mode 1 (OC1M = 110 in Bits 6:4) + Preload Enable (OC1PE = Bit 3)
    TIM4_CCMR1 &= ~(7U << 4);
    TIM4_CCMR1 |=  (6U << 4); // 110 = PWM Mode 1 (HIGH while CNT < CCR1, LOW otherwise)
    TIM4_CCMR1 |=  (1U << 3); // Enable CCR1 preload register

    // Enable Auto-Reload Preload (ARPE = Bit 7 in TIM4_CR1)
    TIM4_CR1 |= (1U << 7);

    // 6. Enable Capture/Compare Channel 1 Output (CC1E = Bit 0 in TIM4_CCER)
    TIM4_CCER |= (1U << 0);

    // Force an update event to load PSC, ARR, and CCR1 immediately
    TIM4_EGR = (1U << 0);

    // 7. Start TIM4 counter (CEN = Bit 0 in TIM4_CR1)
    TIM4_CR1 |= (1U << 0);

    // 8. Smoothly ramp duty cycle up (0 -> 999) and down (999 -> 0)
    int32_t duty = 0;
    int32_t step = 10;

    for (;;) {
        TIM4_CCR1 = (uint32_t)duty;
        delay(20000);

        duty += step;
        if (duty >= 999) {
            duty = 999;
            step = -10;
        } else if (duty <= 0) {
            duty = 0;
            step = 10;
        }
    }
}
