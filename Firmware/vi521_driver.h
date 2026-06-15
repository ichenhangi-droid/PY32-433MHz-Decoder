#ifndef __VI521_DRIVER_H__
#define __VI521_DRIVER_H__

#include <stdint.h>

/* VI521 Configuration */
#define VI521_DATA_PIN          GPIO_PIN_0          // PA0
#define VI521_DATA_PORT         GPIOA
#define VI521_RCC_ENABLE()      RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE)

/* Pulse Width Thresholds (in microseconds) */
#define PT2262_SHORT_PULSE_MIN  500     // PT2262 short pulse: ~600us
#define PT2262_SHORT_PULSE_MAX  800
#define PT2262_LONG_PULSE_MIN   1200    // PT2262 long pulse: ~1500us
#define PT2262_LONG_PULSE_MAX   1800

#define EV1527_SHORT_PULSE_MIN  200     // EV1527 short pulse: ~300us
#define EV1527_SHORT_PULSE_MAX  400
#define EV1527_LONG_PULSE_MIN   800     // EV1527 long pulse: ~1000us
#define EV1527_LONG_PULSE_MAX   1200

/* Maximum pulse count in a frame */
#define MAX_PULSE_COUNT         128

/* Protocol Types */
typedef enum {
    PROTOCOL_UNKNOWN = 0,
    PROTOCOL_PT2262 = 1,
    PROTOCOL_EV1527 = 2
} ProtocolType_t;

/* Decoder Result Structure */
typedef struct {
    ProtocolType_t protocol;
    uint32_t raw_code;
    uint32_t address;
    uint32_t data;
    uint8_t bit_length;
    uint8_t valid;
} DecoderResult_t;

/* Function Prototypes */
void VI521_Init(void);
void VI521_Start(void);
void VI521_Stop(void);
uint8_t VI521_GetData(DecoderResult_t *result);
void VI521_Reset(void);

#endif /* __VI521_DRIVER_H__ */