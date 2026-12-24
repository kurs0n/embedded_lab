#include "hardware/gpio.h"
#include "hardware/uart.h"
#include "pico/stdlib.h"
#include <stdio.h>

#define UART_ID uart0
#define UART_BAUD_RATE 115200
#define UART_TX_PIN 0
#define UART_RX_PIN 1

int main(void)
{
    stdio_init_all();

    uart_init(UART_ID, UART_BAUD_RATE);
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);

    uart_set_format(UART_ID, 8, 1, UART_PARITY_NONE);
    uart_set_fifo_enabled(UART_ID, true);

    printf("Pico UART listener started: UART0, %d baud, 8N1\n",
           UART_BAUD_RATE);

    while (true)
    {
        if (uart_is_readable(UART_ID))
        {
            uint8_t data = uart_getc(UART_ID);
            printf("[RX] 0x%02X", data);

            if (data >= 32 && data <= 126)
            {
                printf(" ('%c')", data);
            }

            printf("\n");
        }

        sleep_ms(10);
    }
}