/* This is USART_L-2 project Allows us to trasmit and receive data .*/
#include<stdint.h>
#include "gpio.h"


#define USART_BASE 0x40011000
#define USART_SR    (*(volatile uint32_t *)USART_BASE)
#define USART_DR    (*(volatile uint32_t *)(USART_BASE+0x04))
#define USART_BRR   (*(volatile uint32_t *)(USART_BASE+0x08))
#define USART_CR1   (*(volatile uint32_t *)(USART_BASE+0x0c))
#define USART_CR2   (*(volatile uint32_t *)(USART_BASE+0x10))
#define USART_CR3   (*(volatile uint32_t *)(USART_BASE+0x14))
#define USART_GTPR  (*(volatile uint32_t *)(USART_BASE+0x18))


#define APB2 (*(volatile uint32_t *)0x40023844)

GPIO_Config usart_tx=
{
.pin=9,
.Mode=GPIO_AF,
.pull=NOPULL,
.speed=HIGHSPEED,
.otype=PUSHPULL,
.af=7
};



GPIO_Config usart_rx=
{
.pin=10,
.Mode=GPIO_AF,
.pull=NOPULL,
.speed=HIGHSPEED,
.otype=PUSHPULL,
.af=7
};


int main(void)
{
APB2|=(1<<4);
GPIO_Init(GPIOA,&usart_tx);
GPIO_Init(GPIOA,&usart_rx);
USART_BRR=(104<<4)|3;
USART_CR1|=(1<<3);
USART_CR1|=(1<<2);
USART_CR1|=(1<<13);

uint8_t msg;

while (1)
{
while(!(USART_SR&(1<<5)))
{

}
msg=USART_DR;

while(!(USART_SR&(1<<7)))
{
}
USART_DR=msg;

}


}
