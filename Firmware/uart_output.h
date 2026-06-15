#ifndef __UART_OUTPUT_H__
#define __UART_OUTPUT_H__

#include <stdint.h>

/* UART Configuration */
#define UART_PORT               UART1
#define UART_TX_PIN             GPIO_PIN_1      // PA1
#define UART_RX_PIN             GPIO_PIN_0      // PA0 (if needed)
#define UART_TX_PORT            GPIOA
#define UART_BAUDRATE           9600

/**
 * Initialize UART for output
 * 
 * @param baudrate: Baud rate (e.g., 9600, 115200)
 */
void UART_Init(uint32_t baudrate);

/**
 * Send a single character over UART
 * 
 * @param c: Character to send
 */
void UART_SendChar(uint8_t c);

/**
 * Send a string over UART
 * 
 * @param str: Pointer to null-terminated string
 */
void UART_SendString(const char *str);

/**
 * Printf-like function for UART output
 * 
 * @param format: Format string (supports basic formats: %d, %x, %s, %c)
 */
void UART_Printf(const char *format, ...);

/**
 * Print decode result from VI521
 * 
 * @param protocol: Protocol type (1=PT2262, 2=EV1527)
 * @param address: Decoded address
 * @param data: Decoded data
 * @param bit_length: Total bit length
 */
void UART_PrintDecodeResult(uint8_t protocol, uint32_t address, 
                            uint32_t data, uint8_t bit_length);

#endif /* __UART_OUTPUT_H__ */