#define RCC (*(volatile unsigned int*)0x40023830)
#define MODE (*(volatile unsigned int*)0x40020000)
#define IN (*(volatile unsigned int*)0X40020010)
#define OUT (*(volatile unsigned int*)0x40020014)
#define PUD (*(volatile unsigned int*)0x4002000c)



#define EXTI_IMR (*(volatile unsigned int*)0x40013c00)
#define EXTI_EMR (*(volatile unsigned int*)0x40013c04)
#define EXTI_RTSR (*(volatile unsigned int*)0x40013c08)
#define EXTI_FTSR (*(volatile unsigned int*)0x40013c0c)
#define EXTI_PR (*(volatile unsigned int*)0x40013c14)

#define SYSCFG_EXTICR1 (*(volatile unsigned int*)0x40013808)
#define NVIC_ISER0 (*(volatile unsigned int*)0xE000E100)



void delay(void)
	{
		for(volatile unsigned int i=0;i<1000000;i++)
			{ }
	}



void blink(void)
{
OUT|=((1<<5) | (1<<4) | (1<<3));
delay();
OUT&=~((1<<5) | (1<<4) | (1<<3));

}



void EXTI0_IRQHandler(void)
{
    /* Check whether EXTI0 caused the interrupt */
    if(EXTI_PR & (1 << 0))
    {
        /* Clear EXTI0 pending flag */
        EXTI_PR = (1 << 0);

        /* Run your action */
        blink();
    }
}


int main(void)
{

RCC|=(1<<0);/*Enabling clock to GPIOA*/
RCC|=(1<<14);/*Enabling clock to SYSCFG*/

/*Configuring pinA5 as output*/
MODE &=~(3<<(5*2));
MODE|=(1<<(5*2));
/*Configuring pinA4 as output*/
MODE &=~(3<<(4*2));
MODE|=(1<<(4*2));
/*Configuring pinA3 as output*/
MODE &=~(3<<(3*2));
MODE|=(1<<(3*2));
/*configuring pinA0 as input*/
MODE &=~(3<<(0*2));

PUD&=~(3<<(0*2));
PUD|=(2<<(0*2));

SYSCFG_EXTICR1 &= ~(0xF << 0);

/* Unmask EXTI0 */
EXTI_IMR |= (1 << 0);

/* Rising edge trigger */
EXTI_RTSR |= (1 << 0);

/* Disable falling edge trigger */
EXTI_FTSR &= ~(1 << 0);

NVIC_ISER0 |= (1 << 6);


while(1)
{
OUT|=(1<<5);
delay();
OUT&=~(1<<5);

OUT|=(1<<4);
delay();
OUT&=~(1<<4);

OUT|=(1<<3);
delay();
OUT&=~(1<<3);


}

}


