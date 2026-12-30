/* This is UART program Allows us to trasmit and receive data .*/
#include "gpio.h"
#include "uart.h"

GPIO_Config usart_tx={
.pin=9,.Mode=GPIO_AF,.pull=NOPULL,.speed=HIGHSPEED,.otype=PUSHPULL,.af=7
};

GPIO_Config usart_rx={
.pin=10,.Mode=GPIO_AF,.pull=NOPULL,.speed=HIGHSPEED,.otype=PUSHPULL,.af=7
};

UART_Handle handle;

UART_Config uart={
.baud_rate=9600,.parity=UART_NO_PARITY,.word_length=UART_8BIT,.stop_bits=UART_1STOPBIT,.rx_enable=UART_ENABLE,.tx_enable=UART_ENABLE
};

int main(void)
{
GPIO_Init(GPIOA,&usart_tx);
GPIO_Init(GPIOA,&usart_rx);
UART_Init(&handle,UART_PORT_USART1,&uart);
uint8_t msg;

while (1)
{
UART_ReceiveByte(&handle,&msg);
UART_TransmitByte(&handle,msg);
}
UART_DeInit(&handle);
}
