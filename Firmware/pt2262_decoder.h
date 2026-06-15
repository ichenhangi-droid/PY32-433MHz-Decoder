#ifndef __PT2262_DECODER_H__
#define __PT2262_DECODER_H__

#include <stdint.h>

/* PT2262 Protocol Parameters */
#define PT2262_MIN_BITS         12
#define PT2262_MAX_BITS         16

/* Bit definitions */
#define PT2262_BIT_0            0
#define PT2262_BIT_1            1
#define PT2262_BIT_FLOAT        2  // Floating state (tri-state)

/* Pulse width thresholds in microseconds */
#define PT2262_SHORT_PULSE_MIN  500
#define PT2262_SHORT_PULSE_MAX  800
#define PT2262_LONG_PULSE_MIN   1200
#define PT2262_LONG_PULSE_MAX   1800

/* PT2262 uses tri-state logic:
 * Bit 0: Short HIGH (~600us), Long LOW (~1500us)
 * Bit 1: Long HIGH (~1500us), Short LOW (~600us)
 * Float: Short HIGH (~600us), Short LOW (~600us)
 */

/**
 * Decode PT2262 protocol from pulse widths
 * 
 * @param pulses: Array of pulse widths in microseconds
 * @param count: Number of pulses
 * @param address: Pointer to store decoded address (8-12 bits)
 * @param data: Pointer to store decoded data (4 bits)
 * 
 * @return: 0 if successful, -1 if failed
 */
int PT2262_Decode(const uint32_t *pulses, uint8_t count,
                  uint32_t *address, uint32_t *data);

/**
 * Classify a pulse duration into PT2262 bit value
 * 
 * @param high_pulse: Duration of HIGH signal in microseconds
 * @param low_pulse: Duration of LOW signal in microseconds
 * 
 * @return: PT2262_BIT_0, PT2262_BIT_1, or PT2262_BIT_FLOAT
 */
int PT2262_ClassifyBit(uint32_t high_pulse, uint32_t low_pulse);

#endif /* __PT2262_DECODER_H__ */