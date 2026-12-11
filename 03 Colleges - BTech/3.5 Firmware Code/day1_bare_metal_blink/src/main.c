/*
 * NeoPathShala "Under the Hood" - DAY 1 part 2: BARE-METAL BLINK FROM THE DATASHEET
 * ----------------------------------------------------------------------------------
 * No Arduino. No HAL. Just you, RM0383 (STM32F411 reference manual) and 3 registers:
 *   RCC_AHB1ENR  (section 6.3.9)  - switch ON the clock of GPIO port C and B
 *   GPIOx_MODER  (section 8.4.1)  - make the pin an OUTPUT (2 bits per pin, "01")
 *   GPIOx_BSRR   (section 8.4.7)  - set / reset the pin without read-modify-write
 *
 * Fill the four TODO(student) lines. The answers are in the INSTRUCTOR_SOLUTION block.
 * Build with -D INSTRUCTOR_SOLUTION (or uncomment the #define) to run the reference version.
 */
#include "stm32f4xx.h"

/* #define INSTRUCTOR_SOLUTION */

static void delay_loops(volatile uint32_t n) { while (n--) { } }

int main(void)
{
#ifdef INSTRUCTOR_SOLUTION
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN | RCC_AHB1ENR_GPIOBEN;   /* clocks for port B and C   */
    (void)RCC->AHB1ENR;                                          /* errata: wait 2 cycles      */
    GPIOC->MODER = (GPIOC->MODER & ~(3U << (13 * 2))) | (1U << (13 * 2));   /* PC13 output  */
    GPIOB->MODER = (GPIOB->MODER & ~(3U << (12 * 2))) | (1U << (12 * 2));   /* PB12 output  */
    GPIOB->OSPEEDR |= (3U << (12 * 2));                                     /* PB12 fastest */
#else
    RCC->AHB1ENR |= 0; /* TODO(student): which bits enable GPIOB and GPIOC clocks? */
    (void)RCC->AHB1ENR;
    GPIOC->MODER  = GPIOC->MODER;  /* TODO(student): PC13 -> general purpose output (01) */
    GPIOB->MODER  = GPIOB->MODER;  /* TODO(student): PB12 -> general purpose output (01) */
    GPIOB->OSPEEDR |= 0;           /* TODO(student): PB12 -> very high speed (11)        */
#endif

    while (1) {
        GPIOC->BSRR = (1U << (13 + 16));   /* PC13 LOW  -> on-board LED ON (active low) */
        for (int i = 0; i < 1000; i++) {   /* a burst on PB12 for the logic analyser    */
            GPIOB->BSRR = (1U << 12);
            GPIOB->BSRR = (1U << (12 + 16));
        }
        delay_loops(400000);
        GPIOC->BSRR = (1U << 13);          /* PC13 HIGH -> LED OFF */
        delay_loops(400000);
    }
}

/*
 * QUESTIONS for the worksheet
 * 1. What happens if you forget the RCC line? (Try it: comment it out, flash, look at MODER in the debugger.)
 * 2. Why do we write MODER with "& ~(3 << ...)" first?
 * 3. At 16 MHz, the analyser shows the PB12 burst. Measure one period. How many CPU cycles is that?
 *    Compare with the Arduino-framework project that runs at ~96-100 MHz. Same code style, different clock.
 * 4. Why can't PC13 toggle as fast as PB12? (Hint: RM0383 / datasheet, "PC13-PC15 ... limited")
 */
