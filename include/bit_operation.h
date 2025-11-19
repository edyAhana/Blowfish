#ifndef BITS_H
#define BITS_H

#include <stdint.h>
#include <stddef.h>

void split_64_to_32(uint64_t src, uint32_t* N1, uint32_t* N2);
void split_64_to_8(uint64_t src, uint8_t* dest);
void split_32_to_8(uint32_t src, uint8_t* dest);

uint32_t join_8_to_32(uint8_t* src);
uint64_t join_8_to_64(uint8_t* src);
uint64_t join_32_to_64(uint32_t* N1, uint32_t* N2);

#endif