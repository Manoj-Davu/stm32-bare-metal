#include "gpio.h"
#include "delay.h"
#include "adc.h"
#include "uart.h"

GPIO_Config uart_tx =
{
 .pin=9, .Mode=GPIO_AF, .pull=NOPULL, .speed=MEDIUMSPEED, .otype=PUSHPULL, .af=7
};

UART_Config uart={
.baud_rate=9600,.parity=UART_NO_PARITY,.word_length=UART_8BIT,.stop_bits=UART_1STOPBIT,.rx_enable=UART_ENABLE,.tx_enable=UART_ENABLE
};

UART_Handle handle;


adc_Config adc=
{
.channel=7, .res=ADC_10_BIT, .type=ADC_REGULAR_CHANNEL, .conversions=1, .sample_time=ST_480CYCLES, .prescaler=ADC_PCLK2_4
};

void UART_TransmitADCValue(uint16_t value)
{
    uint8_t digits[4];
    uint8_t i = 0;

    if (value == 0)
    {
        UART_TransmitByte(&handle, '0');
    }
    else
    {
        while (value > 0)
        {
            digits[i++] = (value % 10) + '0';
            value /= 10;
        }

        while (i > 0)
        {
            UART_TransmitByte(&handle, digits[--i]);
        }
    }

    UART_TransmitByte(&handle, '\r');
    UART_TransmitByte(&handle, '\n');
if(!Delay_us(1000000))
   { return;}
}

int main(void)
{
if(!GPIO_Init(GPIOA,&uart_tx))
    return 0;

if(!UART_Init(&handle,UART_PORT_USART1,&uart))
    return 0;

if (!ADC_Init(&adc))
    return 0;

uint16_t msg;

while (1)
{
    if(!ADC_Getvalue(&msg,ADC_REGULAR_CHANNEL))
        return 0;
    UART_TransmitADCValue(msg);
}
return 1;
}


