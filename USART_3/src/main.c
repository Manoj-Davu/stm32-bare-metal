#include "gpio.h"
#include<stdint.h>

#define RCC_APB2EN (*(volatile uint32_t *)0x40023844U)

#define USART1_BASE 0x40011000
#define USART1_SR (*(volatile uint32_t *)USART1_BASE)
#define USART1_DR (*(volatile uint32_t *)(USART1_BASE+0x04))
#define USART1_BRR (*(volatile uint32_t *)(USART1_BASE+0x08))
#define USART1_CR1 (*(volatile uint32_t *)(USART1_BASE+0x0c))
#define USART1_CR2 (*(volatile uint32_t *)(USART1_BASE+0x10))
#define USART1_CR3 (*(volatile uint32_t *)(USART1_BASE+0x14))
#define USART1_GTPR (*(volatile uint32_t *)(USART1_BASE+0x18))

GPIO_Config uart_tx=
{
.pin=9,
.Mode=GPIO_AF,
.pull=NOPULL,
.speed=HIGHSPEED,
.otype=PUSHPULL,
.af=7
};

GPIO_Config uart_rx=
{
.pin=10,
.Mode=GPIO_AF,
.pull=NOPULL,
.speed=HIGHSPEED,
.otype=PUSHPULL,
.af=7
};

GPIO_Config led=
{
.pin=13,
.Mode=GPIO_OUTPUT,
.pull=NOPULL,
.speed=HIGHSPEED,
.otype=PUSHPULL,
.af=0
};

void error_message(uint8_t *msg)
{
while(*msg!='\0')
	{
		while(!(USART1_SR&(1<<7)))
		{}
		USART1_DR=*msg;
		msg++;
	}

}

void status(void)
{
uint8_t on_msg[]="LED turned ON\r\n";
uint8_t off_msg[]="LED turned OFF\r\n";
uint8_t i=0;

if(!GPIO_Read(GPIOC,13))
	{
		while(on_msg[i]!='\0')
		{
			while(!(USART1_SR&(1<<7)))
			{}
			USART1_DR=on_msg[i];
			i++;
		}
	}
else
	{	i=0;
		while(off_msg[i]!='\0')
		{
			while(!(USART1_SR&(1<<7)))
			{}
			USART1_DR=off_msg[i];
			i++;
		}
	}

}

int main(void)
{

RCC_APB2EN|=(1<<4);
GPIO_Init(GPIOC,&led);
GPIO_Init(GPIOA,&uart_tx);
GPIO_Init(GPIOA,&uart_rx);

USART1_BRR= (104<<4)|3;
USART1_CR1|=(1<<3);
USART1_CR1|=(1<<2);
USART1_CR1|=(1<<13);

uint8_t err_msg[]="Please enter a valid command\n1 - LED_ON\n0 - LED_OFF\ns - sataus \r\n";
uint8_t *p=&err_msg[0];
uint8_t cmd;
while(1)
{
	while(!(USART1_SR&(1<<5)))
	{}
	cmd=USART1_DR;
	switch(cmd)
	{
		case '1':GPIO_Write(GPIOC,13,GPIO_PINHIGH);
			 status();
				break;
		case '0':GPIO_Write(GPIOC,13,GPIO_PINLOW);
			 status();
				break;
		case 's':status();
				break;
		case 'S':status();
				break;
		default:error_message(p);
	}
}


}


