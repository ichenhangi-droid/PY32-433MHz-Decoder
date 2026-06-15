#include "uart_output.h"
#include "py32f0xx.h"
#include "py32f0xx_gpio.h"
#include "py32f0xx_rcc.h"
#include "py32f0xx_usart.h"
#include <stdio.h>
#include <stdarg.h>

/* UART initialization */
void UART_Init(uint32_t baudrate)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    
    /* Enable GPIO and USART clocks */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    
    /* Configure PA1 as UART TX (Alternate function push-pull) */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    /* Configure PA0 as UART RX (Input floating) - if needed */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    /* Configure USART1 */
    USART_InitStructure.USART_BaudRate = baudrate;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx;  /* TX only */
    USART_Init(USART1, &USART_InitStructure);
    
    /* Enable USART1 */
    USART_Cmd(USART1, ENABLE);
}

/* Send single character */
void UART_SendChar(uint8_t c)
{
    USART_SendData(USART1, c);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
}

/* Send string */
void UART_SendString(const char *str)
{
    if (str == NULL) return;
    
    while (*str) {
        UART_SendChar(*str++);
    }
}

/* Printf-like output (basic implementation) */
void UART_Printf(const char *format, ...)
{
    va_list args;
    char buffer[256];
    int len;
    
    va_start(args, format);
    len = vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    if (len > 0) {
        UART_SendString(buffer);
    }
}

/* Print decode result */
void UART_PrintDecodeResult(uint8_t protocol, uint32_t address, 
                            uint32_t data, uint8_t bit_length)
{
    UART_SendString("\r\n");
    UART_SendString("================================\r\n");
    
    if (protocol == 1) {  /* PT2262 */
        UART_Printf("[PT2262 Protocol]\r\n");
    } else if (protocol == 2) {  /* EV1527 */
        UART_Printf("[EV1527 Protocol]\r\n");
    } else {
        UART_Printf("[Unknown Protocol]\r\n");
    }
    
    UART_Printf("Address: 0x%X\r\n", address);
    UART_Printf("Data: 0x%X\r\n", data);
    UART_Printf("Bit Length: %d\r\n", bit_length);
    
    UART_SendString("================================\r\n");
}