#include <stdint.h>

extern uint32_t _estack;
extern uint32_t _etext;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

/* Function prototypes */

void Reset_Handler(void);
int main(void);

/* Exception and Interrupt Handlers */
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WWDG_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RTC_TAMP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void FLASH_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RCC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI0_1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI2_3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI4_15_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel2_3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Ch4_7_DMAMUX1_OVR_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void ADC1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_BRK_UP_TRG_COM_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_CC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM6_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM7_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM14_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM15_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM16_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM17_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART3_4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));

typedef void (*pHandler)(void);

__attribute__((section(".isr_vector_tbl")))
pHandler vector_tbl[] = {
    (pHandler)&_estack,                /* Initial Stack Pointer (casted to match array type) */
    Reset_Handler,                     /* Reset Handler */
    NMI_Handler,                       /* NMI Handler */
    HardFault_Handler,                 /* Hard Fault Handler */
    0,                                 /* Reserved */
    0,                                 /* Reserved */
    0,                                 /* Reserved */
    0,                                 /* Reserved */
    0,                                 /* Reserved */
    0,                                 /* Reserved */
    0,                                 /* Reserved */
    SVC_Handler,                       /* SVC Handler */
    0,                                 /* Reserved */
    0,                                 /* Reserved */
    PendSV_Handler,                    /* PendSV Handler */
    SysTick_Handler,                   /* SysTick Handler */
    WWDG_IRQHandler,                   /* Window Watchdog */
    0,                                 /* Reserved */
    RTC_TAMP_IRQHandler,               /* RTC and Tamper */
    FLASH_IRQHandler,                  /* Flash Global */
    RCC_IRQHandler,                    /* RCC Global */
    EXTI0_1_IRQHandler,                /* EXTI Line 0 and 1 */
    EXTI2_3_IRQHandler,                /* EXTI Line 2 and 3 */
    EXTI4_15_IRQHandler,               /* EXTI Line 4 to 15 */
    0,                                 /* Reserved */
    DMA1_Channel1_IRQHandler,          /* DMA1 Channel 1 */
    DMA1_Channel2_3_IRQHandler,        /* DMA1 Channel 2 and 3 */
    DMA1_Ch4_7_DMAMUX1_OVR_IRQHandler, /* DMA1 Channel 4 to 7, DMAMUX1 Overrun */
    ADC1_IRQHandler,                   /* ADC1 */
    TIM1_BRK_UP_TRG_COM_IRQHandler,    /* TIM1 Break, Update, Trigger and Commutation */
    TIM1_CC_IRQHandler,                /* TIM1 Capture Compare */
    0,                                 /* Reserved */
    TIM3_IRQHandler,                   /* TIM3 Global */
    TIM6_IRQHandler,                   /* TIM6 Global */
    TIM7_IRQHandler,                   /* TIM7 Global */
    TIM14_IRQHandler,                  /* TIM14 Global */
    TIM15_IRQHandler,                  /* TIM15 Global */
    TIM16_IRQHandler,                  /* TIM16 Global */
    TIM17_IRQHandler,                  /* TIM17 Global */
    I2C1_IRQHandler,                   /* I2C1 Event/Error */
    I2C2_IRQHandler,                   /* I2C2 Event/Error */
    SPI1_IRQHandler,                   /* SPI1 Global */
    SPI2_IRQHandler,                   /* SPI2 Global */
    USART1_IRQHandler,                 /* USART1 Global */
    USART2_IRQHandler,                 /* USART2 Global */
    USART3_4_IRQHandler,               /* USART3 and 4 Global */
};

void Default_Handler(void)
{
    while (1)
    {
    }
}

void Reset_Handler(void)
{

    uint32_t data_mem_size = (uint32_t)&_edata - (uint32_t)&_sdata;
    uint32_t bss_mem_size = (uint32_t)&_ebss - (uint32_t)&_sbss;

    data_mem_size /= 4;
    bss_mem_size /= 4;

    uint32_t *p_src_mem = (uint32_t *)&_etext;
    uint32_t *p_dest_mem = (uint32_t *)&_sdata;

    for (uint32_t i = 0; i < data_mem_size; i++)
    {

        *p_dest_mem++ = *p_src_mem++;
    }

    p_dest_mem = (uint32_t *)&_sbss;

    for (uint32_t i = 0; i < bss_mem_size; i++)
    {
        *p_dest_mem++ = 0;
    }

    main();

    while (1)
    {
    }
}
