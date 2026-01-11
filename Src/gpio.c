#include "stm32g070xx.h"

void led_init(void)
{
    // LED connected to PA5
    // Enable clock access to GPIOA
    RCC->IOPENR |= RCC_IOPENR_GPIOAEN;
    // General purpose output mode - set MODE5[1:0] to 01 - bit 11 to 0 & bit 10 to 1
    GPIOA->MODER |= GPIO_MODER_MODE5_0;
    GPIOA->MODER &= ~GPIO_MODER_MODE5_1;
}

void led_on(void)
{
    GPIOA->BSRR |= GPIO_BSRR_BS5;
}

void led_off(void)
{
    GPIOA->BSRR |= GPIO_BSRR_BR5;
}

void button_init(void)
{
    // User button is connected to PC13
    // Enable clock access to GPIOC
    RCC->IOPENR |= RCC_IOPENR_GPIOCEN;
    // Input mode - set MODE13[1:0] to 00 - bit 27 to 0 & bit 26 to 0
    GPIOC->MODER &= ~GPIO_MODER_MODE13_0;
    GPIOC->MODER &= ~GPIO_MODER_MODE13_1;
    // Enable clock access to SYSCFG
    RCC->APBENR2 |= RCC_APBENR2_SYSCFGEN;
    // Select PORTC in EXTI_EXTICR4 register
    EXTI->EXTICR[3] |= EXTI_EXTICR4_EXTI13_1;
    // Unmask EXTI line 13
    EXTI->IMR1 |= EXTI_IMR1_IM13;
    // Clear pending 'rising edge' for line 13
    EXTI->RPR1 |= EXTI_RPR1_RPIF13;
    // Disable 'rising edge' trigger - button release - for line 13
    EXTI->RTSR1 &= ~EXTI_RTSR1_RT13;
    // Clear pending 'falling edge' for line 13
    EXTI->FPR1 |= EXTI_FPR1_FPIF13;
    // Enable 'falling edge' trigger - button press - for line 13
    EXTI->FTSR1 |= EXTI_FTSR1_FT13;
    // Clear pending NVIC interrupt for EXTI Line 4 to 15.
    NVIC_ClearPendingIRQ(EXTI4_15_IRQn);
    // Set lowest priority for NVIC interrupt EXTI Line 4 to 15
    NVIC_SetPriority(EXTI4_15_IRQn, 3U);
    // Enable NVIC interrupt EXTI Line 4 to 15
    NVIC_EnableIRQ(EXTI4_15_IRQn);
}

void EXTI4_15_IRQHandler(void)
{
    if (EXTI->FPR1 && EXTI_FTSR1_FT13) // Is this IRQ from line 13?
    {
        EXTI->FPR1 |= EXTI_FPR1_FPIF13; // Clear pending 'falling edge' for line 13
        static volatile uint8_t led_is_on = 0;
        if (led_is_on)
        {
            led_off();
        }
        else
        {
            led_on();
        }
        led_is_on = !led_is_on;
    }
}