#include "gpio.h"

int main(void)
{
    GPIO_Config led = {
        .pin = 5,
        .Mode = GPIO_OUTPUT,
        .pull = NOPULL,
        .speed = LOWSPEED,
        .otype = PUSHPULL,
        .af = 0
    };

    GPIO_Init(GPIOA, &led);

    while (1)
    {
        GPIO_Toggle(GPIOA, 5);

        for (volatile uint32_t i = 0; i < 500000; i++);
    }
}
