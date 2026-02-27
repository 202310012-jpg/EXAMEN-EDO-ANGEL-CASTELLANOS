#include <stdint.h>

const uint8_t display_hex[16] =
{
    0b0111111,
    0b0000110,
    0b1011011,
    0b1001111,
    0b1100110,
    0b1101101,
    0b1111101,
    0b0000111,
    0b1111111,
    0b1101111,
    0b1110111,
    0b1111100,
    0b0111001,
    0b1011110,
    0b1111001,
    0b1110001
};

int main(void)
{
    // AQUI ESTA LA MAGIA: Observa la palabra "volatile" en todos los punteros
    volatile uint32_t *RCC_AHB1ENR = (volatile uint32_t *)(0x40023800 + 0x30);
    *RCC_AHB1ENR |= 0b111;

    volatile uint32_t *GPIOA_MODER = (volatile uint32_t *)(0x40020000);
    *GPIOA_MODER &= ~0b111111111111111111;
    *GPIOA_MODER |=  0b010101010101010101;

    volatile uint32_t *GPIOB_MODER = (volatile uint32_t *)(0x40020400);
    *GPIOB_MODER &= ~0b1111;

    volatile uint32_t *GPIOC_MODER = (volatile uint32_t *)(0x40020800);
    *GPIOC_MODER &= ~0b1111;

    volatile uint32_t *GPIOA_ODR = (volatile uint32_t *)(0x40020000 + 0x14);
    volatile uint32_t *GPIOB_IDR = (volatile uint32_t *)(0x40020400 + 0x10);
    volatile uint32_t *GPIOC_IDR = (volatile uint32_t *)(0x40020800 + 0x10);

    while(1)
    {
        uint8_t b1 = (*GPIOB_IDR & (1 << 1)) >> 1;
        uint8_t b0 = (*GPIOB_IDR & (1 << 0));
        uint8_t c1 = (*GPIOC_IDR & (1 << 1)) >> 1;
        uint8_t c0 = (*GPIOC_IDR & (1 << 0));

        uint8_t numero = (b1 << 3) | (b0 << 2) | (c1 << 1) | (c0);

        if (numero % 2 != 0)
        {
            *GPIOA_ODR |= (1 << 0);
        }
        else
        {
            *GPIOA_ODR &= ~(1 << 0);
        }

        if ((numero > 0) && ((numero & (numero - 1)) == 0))
        {
            *GPIOA_ODR |= (1 << 1);
        }
        else
        {
            *GPIOA_ODR &= ~(1 << 1);
        }

        *GPIOA_ODR &= ~(0b1111111 << 2);
        *GPIOA_ODR |= (display_hex[numero] << 2);
    }
}
