#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(addr))

/* RCC */
#define RCC_BASE        0x40023800UL
#define RCC_AHB1ENR     REG32(RCC_BASE + 0x30UL)

/* GPIOA */
#define GPIOA_BASE      0x40020000UL
#define GPIOA_MODER     REG32(GPIOA_BASE + 0x00UL)
#define GPIOA_OTYPER    REG32(GPIOA_BASE + 0x04UL)
#define GPIOA_OSPEEDR   REG32(GPIOA_BASE + 0x08UL)
#define GPIOA_PUPDR     REG32(GPIOA_BASE + 0x0CUL)
#define GPIOA_ODR       REG32(GPIOA_BASE + 0x14UL)

#define LED_PIN         5U   /* LD2 auf NUCLEO-F446RE = PA5 */

static void delay(volatile uint32_t count)
{
    while (count--)
    {
        __asm__("nop");
    }
}

int main(void)
{
    /* Takt für GPIOA aktivieren */
    RCC_AHB1ENR |= (1U << 0);

    /* PA5 als Ausgang konfigurieren */
    GPIOA_MODER &= ~(3U << (LED_PIN * 2U));
    GPIOA_MODER |=  (1U << (LED_PIN * 2U));

    /* Push-Pull, keine Pull-Ups, geringe Geschwindigkeit */
    GPIOA_OTYPER  &= ~(1U << LED_PIN);
    GPIOA_PUPDR   &= ~(3U << (LED_PIN * 2U));
    GPIOA_OSPEEDR &= ~(3U << (LED_PIN * 2U));

    while (1)
    {
        GPIOA_ODR ^= (1U << LED_PIN);
        delay(800000);
    }
}
