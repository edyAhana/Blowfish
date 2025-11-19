#include <stdio.h>
#include "Blowfish.h"

#define BUFFER_SIZE 1024

uint32_t keys32[18] = {
    0x243f6a88, 0x85a308d3, 0x13198a2e, 0x03707344, 0xa4093822, 0x299f31d0,
    0x082efa98, 0xec4e6c89, 0x452821e6, 0x38d01377, 0xbe5466cf, 0x34e90c6c,
    0xc0ac29b7, 0xc97c50dd, 0x3f84d5b5, 0xb5470917, 0x9216d5d9, 0x8979fb1b,
};

int main() {
    uint8_t buffer[BUFFER_SIZE], encrypted[BUFFER_SIZE], decrypted[BUFFER_SIZE], c;
    uint8_t key[56] = "This is a crypto blowfish 448 bits key and 64 bits text!";
    size_t pos = 0;
    while((c = getchar()) != '\n' && pos < BUFFER_SIZE) {
        buffer[pos++] = c;
    }

    while (pos % 8 != 0) {
        buffer[pos++] = 0;
    }

    key_extension(keys32, key, 448);

    printf("\n=== start message ===\n");
    printf("msg: %s\n", buffer);
    
    Blowfish(buffer, encrypted,'E', keys32 , pos);
    encrypted[pos] = 0;
    printf("\n=== encrypted message ===\n");
    printf("msg: %s\n", encrypted);

    Blowfish(encrypted, decrypted,'D', keys32 , pos);
    decrypted[pos] = 0;
    printf("\n=== decripted message ===\n");
    printf("msg: %s\n", buffer);
    return 0;
}