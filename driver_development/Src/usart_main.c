#include "gpio_driver.h"
#include "usart_driver.h"

void inline __attribute__((always_inline)) delay(uint32_t delay) {
  while (delay--)
    __asm("");
}

int main()
{
    GPIO_Handle_t gpioA;
    gpioA.pGPIOx = GPIOA;
    GPIO_PeriClockControl(GPIOA, ENABLE);
    GPIO_PinConfig_t configGPIO;
    configGPIO.GPIO_PinNumber = GPIO_PIN_NO_9;
    configGPIO.GPIO_PinMode = GPIO_MODE_ALTERNATE;
    configGPIO.GPIO_PinSpeed = GPIO_SPEED_HIGH;
    configGPIO.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    configGPIO.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    configGPIO.GPIO_PinAltFunMode = 7;
    gpioA.GPIO_PinConfig = configGPIO;
    GPIO_Init(&gpioA);
    configGPIO.GPIO_PinNumber = GPIO_PIN_NO_10;
    configGPIO.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    gpioA.GPIO_PinConfig = configGPIO;
    GPIO_Init(&gpioA);

    USART_Handle_t usart1;
    usart1.pUSARTx = USART1;
    USART_Config_t configUSART1;
    configUSART1.USART_Mode = USART_MODE_TXRX;
    configUSART1.USART_Baud = USART_STD_BAUD_115200;
    configUSART1.USART_NoOfStopBits = USART_STOPBITS_1;
    configUSART1.USART_WordLength = USART_WORDLEN_8BITS;
    configUSART1.USART_ParityControl = USART_PARITY_DISABLE;
    configUSART1.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
    usart1.USART_Config = configUSART1;
    USART_Init(&usart1);
    USART_SetBaudRate(usart1.pUSARTx, configUSART1.USART_Baud);

    uint8_t test[] = "hello world1\n";
    const uint32_t howManyBytesToSend = sizeof(test) - 1U;
    while(1){
        USART_SendData(&usart1, test, howManyBytesToSend);
        delay(500000);
    }
}