#include "bit_operation.h"

void split_64_to_32(uint64_t src, uint32_t* N1, uint32_t* N2) {
    (*N1) = (uint32_t)(src >> 32);
    (*N2) = (uint32_t)(src);
}

void split_64_to_8(uint64_t src, uint8_t* dest) {
    for(uint8_t i = 0; i < 8; ++i) {
        dest[i] = (uint8_t)(src >> (56 - i*8));
    }
}

void split_32_to_8(uint32_t src, uint8_t* dest) {
    for(uint8_t i = 0; i < 4; ++i) {
        dest[i] = (uint8_t)(src >> (24 - i*8));
    }
}

uint32_t join_8_to_32(uint8_t* src) {
    uint32_t result = 0;
    for(uint8_t i = 0; i < 4; ++i) {
        result <<= 8;
        result |= src[i];
    }
    return result;
}

uint64_t join_8_to_64(uint8_t* src) {
    uint64_t result = 0;
    for(uint8_t i = 0; i < 8; ++i) {
        result <<= 8;
        result |= src[i];
    }
    return result;
}
uint64_t join_32_to_64(uint32_t* N1, uint32_t* N2) {
    uint64_t result = *N1;
    result <<= 32;
    result |= *N2;
    return result;
}