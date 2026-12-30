#include "gpio.h"
#include "delay.h"

GPIO_Config Led=
{

    .pin   = 13,
    .Mode  = GPIO_OUTPUT,
    .pull  = NOPULL,
    .speed = LOWSPEED,
    .otype = PUSHPULL,
    .af    = 0
};


int main(void)
{

if(!GPIO_Init(GPIOC,&Led))
    return 0;
if (!Delay_Init())
    return 0;

while(1)
{
GPIO_Toggle (GPIOC,Led.pin);
if(!Delay_us(1000000))
    return 0;
}
return 1;
}


