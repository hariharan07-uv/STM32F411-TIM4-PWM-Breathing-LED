# STM32F411 – TIM4 PWM Breathing LED

## Overview

This project demonstrates hardware-based Pulse Width Modulation (PWM) on the **STM32F411 (ARM Cortex-M4)** using direct memory-mapped register programming without STM32 HAL or LL libraries.

The project uses **TIM4 Channel 1 (CH1)** to generate a 1 kHz PWM signal on GPIO PD12. By continuously varying the PWM duty cycle, the LED brightness smoothly increases and decreases, creating a breathing LED effect.

## Features

- Bare-metal STM32 programming.
- Direct peripheral register access.
- RCC clock configuration.
- GPIO Alternate Function configuration.
- TIM4 hardware timer configuration.
- PWM Generation using PWM Mode 1.
- PWM frequency configuration.
- Duty-cycle control.
- CCR1 preload configuration.
- Smooth LED brightness transitions.
- No STM32 HAL or LL libraries.

## Hardware Requirements

| Component | Description |
|---|---|
| Microcontroller | STM32F411 |
| Architecture | ARM Cortex-M4 |
| Timer | TIM4 |
| Timer Channel | Channel 1 |
| GPIO Pin | PD12 |
| Alternate Function | AF2 |
| Debugger | ST-LINK |
| Clock Source | HSI (16 MHz assumed) |

## Working Principle

1. Enable GPIOD and TIM4 peripheral clocks.
2. Configure PD12 in Alternate Function mode.
3. Select AF2 to connect PD12 with TIM4_CH1.
4. Configure the TIM4 prescaler and auto-reload registers.
5. Configure Channel 1 in PWM Mode 1.
6. Enable the channel output and preload functionality.
7. Start the TIM4 counter.
8. Continuously update CCR1 to change the PWM duty cycle.
9. Increase and decrease the duty cycle to create a breathing LED effect.

## PWM Configuration

Assuming the TIM4 input clock is **16 MHz**:

**Prescaler (PSC):**

$$
PSC = 16 - 1 = 15
$$

**Timer counter frequency:**

$$
f_{counter} = \frac{16\,000\,000}{15 + 1} = 1\,000\,000 \text{ Hz}
$$

Each timer tick is **1 µs**.

**Auto-reload register (ARR):**

$$
ARR = 1000 - 1 = 999
$$

**PWM frequency:**

$$
f_{PWM} = \frac{1\,000\,000}{999 + 1} = 1 \text{ kHz}
$$

## Duty Cycle Calculation

The duty cycle is set by the TIM4 capture/compare register 1 (CCR1):

$$
\text{Duty Cycle} = \frac{CCR1}{ARR + 1} \times 100\%
$$

Example: `CCR1 = 500` gives 500 / 1000 = **50%**.

Examples:

| CCR1 | Duty Cycle | LED Brightness |
|---:|---:|---|
| 0 | 0% | OFF |
| 250 | 25% | Low |
| 500 | 50% | Medium |
| 750 | 75% | High |
| 999 | 99.9% | Almost Maximum |

## Register Configuration

| Register | Purpose |
|---|---|
| RCC_AHB1ENR | Enable GPIOD clock |
| RCC_APB1ENR | Enable TIM4 clock |
| GPIOD_MODER | Configure PD12 Alternate Function |
| GPIOD_AFRH | Select AF2 for TIM4_CH1 |
| TIM4_PSC | Configure prescaler |
| TIM4_ARR | Set PWM period |
| TIM4_CCMR1 | Configure PWM Mode 1 |
| TIM4_CCER | Enable Channel 1 output |
| TIM4_CCR1 | Control PWM duty cycle |
| TIM4_EGR | Generate update event |
| TIM4_CR1 | Configure and start timer |

## Important Concepts Learned

- Understanding hardware PWM generation.
- Configuring STM32 GPIO Alternate Functions.
- Understanding timer channels and output compare.
- PWM Mode 1 operation.
- Understanding prescaler and auto-reload calculations.
- Controlling LED brightness using duty cycle.
- Using CCR preload for smoother PWM updates.
- Implementing software-controlled brightness transitions.

## Code Structure

```text
STM32F411-TIM4-PWM-Breathing-LED/
│
├── Core/
│   └── Src/
│       └── main.c
│
├── startup/
│   └── startup_stm32f411vetx.s
│
└── README.md
```

## Learning Outcome

This project helped me understand how STM32 hardware timers generate PWM signals and how duty-cycle manipulation can control external hardware without continuously toggling GPIO pins in software.

**Next Step:** Explore PWM-based motor speed control, servo positioning, and multi-channel PWM applications.

---

## <img width="486" height="404" alt="image" src="https://github.com/user-attachments/assets/8dcf2aef-d1cb-4749-b6da-0b7ec3c46c68" />



**Platform:** STM32F411  
**Programming Language:** Embedded C  
**Programming Approach:** Bare-Metal Register-Level Programming  
**Peripheral:** TIM4 – PWM Generation
