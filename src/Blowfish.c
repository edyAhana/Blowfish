#include "Blowfish.h"
#include "bit_operation.h"

void Blowfish(uint8_t* src, uint8_t* dest, uint8_t mode, uint32_t* keys, size_t lenght) {
    uint32_t N1, N2;

    for(size_t i = 0; i < lenght; i += 8) {
        uint64_t block = join_8_to_64(src + i);
        split_64_to_32(block, &N1, &N2);
        
        fiestel_cipher(&N1, &N2, mode, keys);

        block = join_32_to_64(&N1, &N2);
        split_64_to_8(block, dest + i);
    }
}

void fiestel_cipher(uint32_t* N1, uint32_t* N2, uint8_t mode, uint32_t* keys) {
    switch(mode) {
        case 'E':
            for(uint8_t i = 0; i < 16; ++i) {
                fiestel_round(N1, N2, keys[i]);
            }
            swap(N1, N2);
            (*N1) ^= keys[17];
            (*N2) ^= keys[16];
            break;
        case 'D':
            for(uint8_t i = 0; i < 16; ++i) {
                fiestel_round(N1, N2, keys[17 - i]);
            }
            swap(N1, N2);
            (*N1) ^= keys[0];
            (*N2) ^= keys[1];
            break;
    }
}

void fiestel_round(uint32_t* N1, uint32_t* N2, uint32_t key) {
    uint32_t temp;
    *N1 ^= key;
    temp = *N1;
    f(N1);
    (*N1) ^= (*N2);
    (*N2) = temp;
}

void f(uint32_t* block) {
    uint8_t blocks[4];
    split_32_to_8(*block, blocks);
    (*block) = Sbox[0][blocks[0]];
    (*block) += Sbox[1][blocks[1]];
    (*block) ^= Sbox[2][blocks[2]];
    (*block) += Sbox[3][blocks[3]];
}

void key_extension(uint32_t * keys, uint8_t * key, uint16_t len) {
    uint8_t block_size_in_bytes = len / 8;
    for (uint8_t i = 0; i < 18; ++i) {
        keys[i] ^= join_8_to_32(
            key + ((i * 4) % block_size_in_bytes)
        );
    }
    uint8_t init_blocks8b[8] = {0};
    for (uint8_t i = 0; i < 18; i += 2) {
        Blowfish(init_blocks8b, init_blocks8b, 'E', keys, 8);
        keys[i] = join_8_to_32(init_blocks8b);
        keys[i+1] = join_8_to_32(init_blocks8b + 4);
    }
    for (uint8_t i = 0; i < 4; ++i) {
        for (uint16_t j = 0; j < 256; j += 2) {
            Blowfish(init_blocks8b, init_blocks8b, 'E', keys, 8);
            Sbox[i][j] = join_8_to_32(init_blocks8b);
            Sbox[i][j+1] = join_8_to_32(init_blocks8b + 4);
        }
    }
}

void swap(uint32_t* N1, uint32_t* N2) {
    uint32_t temp = (*N1);
    (*N1) = (*N2);
    (*N2) = temp;
}