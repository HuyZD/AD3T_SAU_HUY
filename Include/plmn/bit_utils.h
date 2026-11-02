#ifndef BIT_UTILS_H
#define BIT_UTILS_H

#include <stdint.h>

//static inline uint8_t swap_bytes(uint8_t x)
//{
//    x = (x & 0xF0) >> 4 | (x & 0x0F) << 4;
//    x = (x & 0xCC) >> 2 | (x & 0x33) << 2;
//    x = (x & 0xAA) >> 1 | (x & 0x55) << 1;
//    return x;
//}

static inline uint8_t swap_bytes(uint8_t x)
{
	uint8_t result = 0;
    for (int i = 0; i < 8; i++) {
        result |= ((x >> i) & 1) << (7 - i);
    }
    return result;
}
#endif
