#ifndef BLOWFISH_H
#define BLOWFISH_H

#include <stdint.h>
#include <stddef.h>

void Blowfish(uint8_t* src, uint8_t* dest, uint8_t mode, uint32_t* keys, size_t lenght);
void fiestel_cipher(uint32_t* N1, uint32_t* N2, uint8_t mode, uint32_t* keys);
void fiestel_round(uint32_t* N1, uint32_t* N2, uint32_t key);
void f(uint32_t* block);
void key_extension(uint32_t * keys, uint8_t * key, uint16_t len);
void swap(uint32_t* N1, uint32_t* N2);


#endif