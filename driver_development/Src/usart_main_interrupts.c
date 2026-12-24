#include "gpio_driver.h"
#include "usart_driver.h"

void inline __attribute__((always_inline)) delay(uint32_t delay) {
  while (delay--)
    __asm("");
}

void config_gpio_onboard_button(GPIO_Handle_t *pGPIOHandle){
    GPIO_PeriClockControl(GPIOC,ENABLE);
    pGPIOHandle->pGPIOx = GPIOC;
    pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_13;
    pGPIOHandle->GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_IT_FT;
    pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_HIGH;
    pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    GPIO_Init(pGPIOHandle);
}

volatile uint8_t slave_interruption = 0;
USART_Handle_t usart1;

int main()
{
    GPIO_Handle_t gpioButton;
    config_gpio_onboard_button(&gpioButton);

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

    GPIO_IRQConfig(IRQ_NO_EXTI10_15, 5, ENABLE);
    GPIO_IRQConfig(IRQ_NO_USART1, 5, ENABLE);
      
    uint8_t test[] = "hello world interrupt\n";
    const uint32_t howManyBytesToSend = sizeof(test) - 1U;
    uint8_t buffer[100];
    memset(buffer, 0, 100);
    while(1){
        while(slave_interruption)
        {
            while( USART_SendDataIT(&usart1, test, howManyBytesToSend) == USART_BUSY_IN_TX);
            while( USART_ReceiveDataIT(&usart1, buffer, howManyBytesToSend) == USART_BUSY_IN_RX);
            slave_interruption = 0;
            delay(500000);
        }
    }
}

void EXTI15_10_IRQHandler(void){ 
    slave_interruption = 1;
    GPIO_IRQHandling(GPIO_PIN_NO_13);
}

void USART1_EXTI25_IRQHandler(void)
{
    USART_IRQHandling(&usart1);
}