#include "vi521_driver.h"
#include "py32f0xx.h"
#include "py32f0xx_gpio.h"
#include "py32f0xx_rcc.h"
#include "py32f0xx_exti.h"
#include "py32f0xx_tim.h"
#include "misc.h"
#include "pt2262_decoder.h"
#include "ev1527_decoder.h"

/* Global Variables */
static volatile uint32_t pulse_width[MAX_PULSE_COUNT];
static volatile uint8_t pulse_count = 0;
static volatile uint32_t last_time = 0;
static volatile uint8_t data_ready = 0;
static volatile DecoderResult_t decode_result = {0};

/* Timer for pulse width measurement */
static TIM_TypeDef *measurement_timer = TIM1;

/* Initialize VI521 driver */
void VI521_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    
    /* Enable GPIO clock */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);
    
    /* Configure PA0 as input with external interrupt */
    GPIO_InitStructure.GPIO_Pin = VI521_DATA_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(VI521_DATA_PORT, &GPIO_InitStructure);
    
    /* Enable Timer1 clock for pulse measurement */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
    
    /* Configure Timer1 (prescaler for 1us resolution) */
    TIM_TimeBaseStructure.TIM_Period = 0xFFFF;
    TIM_TimeBaseStructure.TIM_Prescaler = (SystemCoreClock / 1000000) - 1; // 1us tick
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure);
    TIM_Cmd(TIM1, ENABLE);
    
    /* Configure EXTI for PA0 */
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource0);
    
    EXTI_InitStructure.EXTI_Line = EXTI_Line0;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling; // Both edges
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);
    
    /* Enable EXTI0 interrupt */
    NVIC_InitStructure.NVIC_IRQChannel = EXTI0_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    
    pulse_count = 0;
    data_ready = 0;
}

/* Start receiving */
void VI521_Start(void)
{
    pulse_count = 0;
    data_ready = 0;
    last_time = 0;
}

/* Stop receiving */
void VI521_Stop(void)
{
    // Stop capturing new pulses
}

/* Reset VI521 state */
void VI521_Reset(void)
{
    pulse_count = 0;
    data_ready = 0;
    last_time = 0;
}

/* Get decoded data */
uint8_t VI521_GetData(DecoderResult_t *result)
{
    if (data_ready && result != NULL) {
        *result = decode_result;
        data_ready = 0;
        return 1;
    }
    return 0;
}

/* Internal function to detect protocol and decode */
static void ProcessPulses(void)
{
    if (pulse_count < 12) {
        return; // Too few pulses, likely noise
    }
    
    /* Try PT2262 first */
    if (PT2262_Decode(pulse_width, pulse_count, 
                      &decode_result.address, &decode_result.data) == 0) {
        decode_result.protocol = PROTOCOL_PT2262;
        decode_result.bit_length = pulse_count;
        decode_result.valid = 1;
        data_ready = 1;
        return;
    }
    
    /* Try EV1527 */
    if (EV1527_Decode(pulse_width, pulse_count,
                      &decode_result.address, &decode_result.data) == 0) {
        decode_result.protocol = PROTOCOL_EV1527;
        decode_result.bit_length = pulse_count;
        decode_result.valid = 1;
        data_ready = 1;
        return;
    }
    
    /* Unknown protocol */
    decode_result.protocol = PROTOCOL_UNKNOWN;
    decode_result.valid = 0;
}

/* External Interrupt Handler for EXTI0 (PA0) */
void EXTI0_IRQHandler(void)
{
    uint32_t current_time;
    uint32_t pulse_duration;
    
    if (EXTI_GetITStatus(EXTI_Line0) != RESET) {
        current_time = TIM_GetCounter(TIM1);
        
        if (last_time == 0) {
            /* First edge detected, initialize */
            last_time = current_time;
        } else {
            /* Calculate pulse width */
            pulse_duration = (current_time > last_time) ? 
                           (current_time - last_time) : 
                           (0xFFFF - last_time + current_time);
            
            last_time = current_time;
            
            /* Store pulse width (ignore very short pulses < 100us) */
            if (pulse_duration > 100) {
                if (pulse_count < MAX_PULSE_COUNT) {
                    pulse_width[pulse_count] = pulse_duration;
                    pulse_count++;
                }
            }
            
            /* Check if frame is complete (silence > 5ms) */
            /* This is handled in the main loop with a timeout check */
        }
        
        EXTI_ClearITPendingBit(EXTI_Line0);
    }
}

/* Call this in main loop to check for frame timeout */
void VI521_CheckTimeout(uint32_t timeout_ms)
{
    static uint32_t last_pulse_time = 0;
    uint32_t current_ms = get_system_time_ms(); // User must implement this
    
    if (pulse_count > 0) {
        if ((current_ms - last_pulse_time) > timeout_ms) {
            /* Frame timeout, process collected pulses */
            ProcessPulses();
            VI521_Reset();
        }
    }
    
    if (pulse_count > 0) {
        last_pulse_time = current_ms;
    }
}