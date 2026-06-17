#include "sorteio.h"

static uint64_t s[4];

static inline uint64_t rotl(uint64_t x, int k) {
    return (x << k) | (x >> (64 - k));
}

static uint64_t xoshiro256ss(void) {
    uint64_t result = rotl(s[1] * 5, 7) * 9;
    uint64_t t = s[1] << 17;
    s[2] ^= s[0]; s[3] ^= s[1]; s[1] ^= s[2]; s[0] ^= s[3];
    s[2] ^= t;
    s[3] = rotl(s[3], 45);
    return result;
}

void sorteio_seed(uint64_t seed) {
    for (int i = 0; i < 4; i++) {
        seed += 0x9e3779b97f4a7c15ULL;
        uint64_t z = seed;
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
        s[i] = z ^ (z >> 31);
    }
}

uint64_t sorteio_realizar(void) {
    uint64_t resultado = 0;
    int count = 0;
    while (count < 6) {
        uint64_t r = xoshiro256ss();
        int num = (int)(r % 60) + 1;
        uint64_t bit = 1ULL << num;
        if (!(resultado & bit)) {
            resultado |= bit;
            count++;
        }
    }
    return resultado;
}
