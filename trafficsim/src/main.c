#define RCC (*(volatile unsigned int *)0x40023830)
#define MODE (*(volatile unsigned int*)0x40020000)
#define OUT (*(volatile unsigned int*)0x40020014 )


void delay(void)
{
for(volatile unsigned int i=0;i<10000000;i++)
{}
}

int main(void)
{

RCC|=(1<<0);
MODE&=~(3<<(5*2));
MODE|=(1<<(5*2));
MODE&=~(3<<(4*2));
MODE|=(1<<(4*2));

while (1)
{

OUT^=(1<<4);
delay();
OUT^=(1<<5);
delay();
}
}
