#include "hardware/gpio.h"
#include "hardware/irq.h"
#include "hardware/uart.h"
#include "pico/stdlib.h"

#define UART_ID uart0
#define UART_BAUD_RATE 115200
#define UART_TX_PIN 0
#define UART_RX_PIN 1

static void uart_rx_irq_handler(void)
{
    while (uart_is_readable(UART_ID))
    {
        char received = (char)uart_getc(UART_ID);
        char converted = received;

        if (received >= 'A' && received <= 'Z')
        {
            converted = (char)(received + ('a' - 'A'));
        }
        else if (received >= 'a' && received <= 'z')
        {
            converted = (char)(received - ('a' - 'A'));
        }

        uart_putc_raw(UART_ID, converted);
    }
}

int main(void)
{
    stdio_init_all();

    uart_init(UART_ID, UART_BAUD_RATE);
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);

    uart_set_format(UART_ID, 8, 1, UART_PARITY_NONE);
    uart_set_fifo_enabled(UART_ID, true);

    irq_set_exclusive_handler(UART0_IRQ, uart_rx_irq_handler);
    irq_set_enabled(UART0_IRQ, true);
    uart_set_irq_enables(UART_ID, true, false);

    while (true)
    {
        sleep_ms(1000);
    }
}