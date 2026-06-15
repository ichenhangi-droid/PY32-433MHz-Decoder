#include "pt2262_decoder.h"

/**
 * Classify a single bit based on pulse durations
 * PT2262 uses pulse width encoding:
 * - Bit 0: Short HIGH, Long LOW
 * - Bit 1: Long HIGH, Short LOW
 * - Float: Short HIGH, Short LOW
 */
int PT2262_ClassifyBit(uint32_t high_pulse, uint32_t low_pulse)
{
    int is_high_short = (high_pulse >= PT2262_SHORT_PULSE_MIN && 
                         high_pulse <= PT2262_SHORT_PULSE_MAX);
    int is_high_long = (high_pulse >= PT2262_LONG_PULSE_MIN && 
                        high_pulse <= PT2262_LONG_PULSE_MAX);
    int is_low_short = (low_pulse >= PT2262_SHORT_PULSE_MIN && 
                        low_pulse <= PT2262_SHORT_PULSE_MAX);
    int is_low_long = (low_pulse >= PT2262_LONG_PULSE_MIN && 
                       low_pulse <= PT2262_LONG_PULSE_MAX);
    
    /* Bit 0: Short HIGH, Long LOW */
    if (is_high_short && is_low_long) {
        return PT2262_BIT_0;
    }
    
    /* Bit 1: Long HIGH, Short LOW */
    if (is_high_long && is_low_short) {
        return PT2262_BIT_1;
    }
    
    /* Float state: Short HIGH, Short LOW */
    if (is_high_short && is_low_short) {
        return PT2262_BIT_FLOAT;
    }
    
    /* Invalid pulse combination */
    return -1;
}

/**
 * Decode PT2262 protocol
 * 
 * PT2262 frame structure:
 * - Sync bit (always present)
 * - Address bits (8-12 bits, tri-state)
 * - Data bits (4 bits, binary: only 0 or 1)
 * - Total: 12-16 bits
 */
int PT2262_Decode(const uint32_t *pulses, uint8_t count,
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
    
    if (bit_count < PT2262_MIN_BITS || bit_count > PT2262_MAX_BITS) {
        return -1;
    }
    
    /* Decode each bit */
    for (i = 0; i < bit_count; i++) {
        uint32_t high_pulse = pulses[i * 2];
        uint32_t low_pulse = pulses[i * 2 + 1];
        
        bit_value = PT2262_ClassifyBit(high_pulse, low_pulse);
        
        if (bit_value < 0) {
            return -1;  /* Invalid pulse */
        }
        
        /* For PT2262, treat float as 0 (or can be configured differently) */
        if (bit_value == PT2262_BIT_FLOAT) {
            bit_value = 0;
        }
        
        /* First 8-12 bits are address */
        if (i < bit_count - 4) {
            addr = (addr << 1) | bit_value;
        } else {
            /* Last 4 bits are data */
            dat = (dat << 1) | (bit_value & 1);
        }
    }
    
    *address = addr;
    *data = dat;
    
    return 0;
}