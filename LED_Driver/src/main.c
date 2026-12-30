#include <stdint.h>
#include "gpio.h"
#include "uart.h"

/* RCC registers */
#define RCC_APB2ENR (*(volatile uint32_t *)0x40023844U)

/* ADC1 registers */
#define ADC_BASE    0x40012000U
#define ADC_SR      (*(volatile uint32_t *)(ADC_BASE + 0x00U))
#define ADC_CR1     (*(volatile uint32_t *)(ADC_BASE + 0x04U))
#define ADC_CR2     (*(volatile uint32_t *)(ADC_BASE + 0x08U))
#define ADC_SMPR2   (*(volatile uint32_t *)(ADC_BASE + 0x10U))
#define ADC_SQR1    (*(volatile uint32_t *)(ADC_BASE + 0x2CU))
#define ADC_SQR3    (*(volatile uint32_t *)(ADC_BASE + 0x34U))
#define ADC_DR      (*(volatile uint32_t *)(ADC_BASE + 0x4CU))
#define ADC_CCR     (*(volatile uint32_t *)(ADC_BASE + 0x300U))

/* GPIO configuration: PA0 as analog input */
GPIO_Config pot =
{
    .pin   = 0,
    .Mode  = GPIO_ANALOG,
    .pull  = NOPULL,
    .speed = HIGHSPEED,
    .otype = PUSHPULL,
    .af    = 0
};

/* USART1 TX: PA9, Alternate Function 7 */
GPIO_Config uart_tx =
{
    .pin   = 9,
    .Mode  = GPIO_AF,
    .pull  = NOPULL,
    .speed = HIGHSPEED,
    .otype = PUSHPULL,
    .af    = 7
};

/* UART configuration */
UART_Handle handle;

UART_Config uart =
{
    .baud_rate  = 9600,
    .parity     = UART_NO_PARITY,
    .word_length = UART_8BIT,
    .stop_bits  = UART_1STOPBIT,
    .rx_enable  = UART_DISABLE,
    .tx_enable  = UART_ENABLE
};

/* Convert ADC value to readable decimal text */
static void ADC_ToString(uint16_t value, char *buffer)
{
    char temp[5];
    uint8_t i = 0;
    uint8_t j = 0;

    do
    {
        temp[i++] = (char)('0' + (value % 10U));
        value /= 10U;
    }
    while (value != 0U);

    while (i > 0U)
    {
        buffer[j++] = temp[--i];
    }

    buffer[j++] = '\r';
    buffer[j++] = '\n';
    buffer[j] = '\0';
}

int main(void)
{
    uint16_t adc_value;
    char buffer[8];

    RCC_APB2ENR |= (1U << 8);

     GPIO_Init(GPIOA, &pot);
    GPIO_Init(GPIOA, &uart_tx);

    UART_Init(&handle, UART_PORT_USART1, &uart);

    ADC_CCR &= ~(3U << 16);
    ADC_CCR |=  (1U << 16);

 	 ADC_CR1 &= ~(1U << 8);
    ADC_CR2 &= ~(1U << 1);

    ADC_SQR1 &= ~(0xFU << 20);
    ADC_SQR3 &= ~(0x1FU);

    ADC_SMPR2 &= ~(7U << 0);
    ADC_SMPR2 |=  (7U << 0);

    ADC_CR2 |= (1U << 10);

    ADC_CR2 |= (1U << 0);

    while (1)
    {
        ADC_CR2 |= (1U << 30);

        while (!(ADC_SR & (1U << 1)))
        {
        }

         adc_value = (uint16_t)(ADC_DR & 0x0FFFU);

         ADC_ToString(adc_value, buffer);

         UART_TransmitString(&handle, buffer);

       for (volatile uint32_t delay = 0; delay < 300000U; delay++)
        {
        }
    }
}
