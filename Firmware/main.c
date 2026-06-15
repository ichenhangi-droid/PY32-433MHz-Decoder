/**
 * PY32-433MHz-Decoder Main Program
 * 
 * Decodes PT2262 and EV1527 protocols from VI521 receiver
 * Outputs results via UART at 9600 baud
 * 
 * Hardware:
 * - MCU: PY32MD310K
 * - Receiver: VI521 (433MHz)
 * - Data Pin: PA0 (with EXTI interrupt)
 * - UART: PA1 (TX) / PA0 (RX) - using USART1
 */

#include "py32f0xx.h"
#include "py32f0xx_gpio.h"
#include "py32f0xx_rcc.h"
#include "py32f0xx_tim.h"
#include "vi521_driver.h"
#include "uart_output.h"

/* System tick for timeout management */
static volatile uint32_t system_ticks = 0;

/* Get current system time in milliseconds */
uint32_t get_system_time_ms(void)
{
    return system_ticks;
}

/* SysTick Handler - called every 1ms */
void SysTick_Handler(void)
{
    system_ticks++;
}

/* Initialize system clock and SysTick */
void SystemInit_Custom(void)
{
    /* Configure SysTick to generate interrupt every 1ms */
    SysTick_Config(SystemCoreClock / 1000);
}

/* Main application */
int main(void)
{
    DecoderResult_t result;
    uint32_t last_check_time = 0;
    
    /* Initialize system */
    SystemInit_Custom();
    
    /* Initialize UART for output */
    UART_Init(9600);
    
    /* Initialize VI521 receiver */
    VI521_Init();
    VI521_Start();
    
    /* Welcome message */
    UART_SendString("\r\n");
    UART_SendString("=====================================\r\n");
    UART_SendString("PY32-433MHz Decoder Started\r\n");
    UART_SendString("PT2262/EV1527 Protocol Decoder\r\n");
    UART_SendString("Waiting for remote signals...\r\n");
    UART_SendString("=====================================\r\n");
    
    /* Main loop */
    while (1) {
        /* Check if data is ready */
        if (VI521_GetData(&result)) {
            if (result.valid) {
                UART_PrintDecodeResult(result.protocol, 
                                      result.address, 
                                      result.data, 
                                      result.bit_length);
            }
        }
        
        /* Check for frame timeout every 10ms */
        if ((system_ticks - last_check_time) >= 10) {
            VI521_CheckTimeout(5);  /* 5ms timeout */
            last_check_time = system_ticks;
        }
    }
    
    return 0;
}

/* Fault handlers */
void HardFault_Handler(void)
{
    /* Infinite loop on hard fault */
    while (1);
}

void NMI_Handler(void)
{
    /* NMI handler */
}