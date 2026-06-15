#include "ev1527_decoder.h"

/**
 * Classify a single bit based on pulse durations
 * EV1527 uses binary pulse width encoding:
 * - Bit 0: Short HIGH (~300us), Long LOW (~1000us)
 * - Bit 1: Long HIGH (~1000us), Short LOW (~300us)
 */
int EV1527_ClassifyBit(uint32_t high_pulse, uint32_t low_pulse)
{
    int is_high_short = (high_pulse >= EV1527_SHORT_PULSE_MIN && 
                         high_pulse <= EV1527_SHORT_PULSE_MAX);
    int is_high_long = (high_pulse >= EV1527_LONG_PULSE_MIN && 
                        high_pulse <= EV1527_LONG_PULSE_MAX);
    int is_low_short = (low_pulse >= EV1527_SHORT_PULSE_MIN && 
                        low_pulse <= EV1527_SHORT_PULSE_MAX);
    int is_low_long = (low_pulse >= EV1527_LONG_PULSE_MIN && 
                       low_pulse <= EV1527_LONG_PULSE_MAX);
    
    /* Bit 0: Short HIGH, Long LOW */
    if (is_high_short && is_low_long) {
        return EV1527_BIT_0;
    }
    
    /* Bit 1: Long HIGH, Short LOW */
    if (is_high_long && is_low_short) {
        return EV1527_BIT_1;
    }
    
    /* Invalid pulse combination */
    return -1;
}

/**
 * Decode EV1527 protocol
 * 
 * EV1527 frame structure:
 * - Sync bit (1 bit, usually always 1)
 * - Address bits (20 bits, binary encoding)
 * - Data bits (4 bits, binary encoding)
 * - Total: 25 bits
 */
int EV1527_Decode(const uint32_t *pulses, uint8_t count,
                  uint32_t *address, uint32_t *data)
{
    uint32_t addr = 0;
    uint32_t dat = 0;
    int bit_value;
    int i;
    int bit_count = count / 2;  /* Each bit is represented by 2 pulses (HIGH + LOW) */
    
    /* Validate input */
    if (pulses == NULL || address == NULL || data == NULL) {
        return -1;
    }
    
    /* EV1527 should have exactly 25 bits (or close to it) */
    if (bit_count < EV1527_TOTAL_BITS - 2 || bit_count > EV1527_TOTAL_BITS + 2) {
        return -1;
    }
    
    /* Skip sync bit (first bit) */
    int start_idx = 1;
    
    /* Decode address bits (20 bits) */
    for (i = start_idx; i < start_idx + EV1527_ADDRESS_BITS; i++) {
        if (i * 2 + 1 >= count) {
            return -1;
        }
        
        uint32_t high_pulse = pulses[i * 2];
        uint32_t low_pulse = pulses[i * 2 + 1];
        
        bit_value = EV1527_ClassifyBit(high_pulse, low_pulse);
        
        if (bit_value < 0) {
            return -1;  /* Invalid pulse */
        }
        
        addr = (addr << 1) | bit_value;
    }
    
    /* Decode data bits (4 bits) */
    for (i = start_idx + EV1527_ADDRESS_BITS; 
         i < start_idx + EV1527_ADDRESS_BITS + EV1527_DATA_BITS; i++) {
        if (i * 2 + 1 >= count) {
            return -1;
        }
        
        uint32_t high_pulse = pulses[i * 2];
        uint32_t low_pulse = pulses[i * 2 + 1];
        
        bit_value = EV1527_ClassifyBit(high_pulse, low_pulse);
        
        if (bit_value < 0) {
            return -1;  /* Invalid pulse */
        }
        
        dat = (dat << 1) | bit_value;
    }
    
    *address = addr;
    *data = dat;
    
    return 0;
}