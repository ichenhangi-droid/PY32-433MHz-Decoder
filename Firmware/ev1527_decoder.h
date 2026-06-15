#ifndef __EV1527_DECODER_H__
#define __EV1527_DECODER_H__

#include <stdint.h>

/* EV1527 Protocol Parameters */
#define EV1527_TOTAL_BITS       25      // 20 address + 4 data + 1 sync
#define EV1527_ADDRESS_BITS     20
#define EV1527_DATA_BITS        4

/* Bit definitions */
#define EV1527_BIT_0            0
#define EV1527_BIT_1            1

/* Pulse width thresholds in microseconds */
#define EV1527_SHORT_PULSE_MIN  200
#define EV1527_SHORT_PULSE_MAX  400
#define EV1527_LONG_PULSE_MIN   800
#define EV1527_LONG_PULSE_MAX   1200

/* EV1527 uses binary logic (only 0 and 1, no floating state):
 * Bit 0: Short HIGH (~300us), Long LOW (~1000us)
 * Bit 1: Long HIGH (~1000us), Short LOW (~300us)
 * 
 * Frame: Sync bit + Address (20 bits) + Data (4 bits)
 */

/**
 * Decode EV1527 protocol from pulse widths
 * 
 * @param pulses: Array of pulse widths in microseconds
 * @param count: Number of pulses
 * @param address: Pointer to store decoded address (20 bits)
 * @param data: Pointer to store decoded data (4 bits)
 * 
 * @return: 0 if successful, -1 if failed
 */
int EV1527_Decode(const uint32_t *pulses, uint8_t count,
                  uint32_t *address, uint32_t *data);

/**
 * Classify a pulse duration into EV1527 bit value
 * 
 * @param high_pulse: Duration of HIGH signal in microseconds
 * @param low_pulse: Duration of LOW signal in microseconds
 * 
 * @return: EV1527_BIT_0 or EV1527_BIT_1, or -1 if invalid
 */
int EV1527_ClassifyBit(uint32_t high_pulse, uint32_t low_pulse);

#endif /* __EV1527_DECODER_H__ */