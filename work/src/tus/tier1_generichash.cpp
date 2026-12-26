// src: host.dll:0x2a1840 (MurmurHash2LowerCase; 3-DLL shared across host.dll, server.dll, client.dll; public/tier1/generichash.h)
// Reconstructed Source 2 Translation Unit: tier1/generichash.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include <malloc.h>
#include <stddef.h>
#include <stdint.h>

#define STACKALLOC_ALIGNED(sz) ((void*)(((uintptr_t)_alloca((((size_t)(sz) + 31) & ~(size_t)15)) + 16) & ~(uintptr_t)15))

static inline uint32_t MurmurHash2_Inline(const void* key, int len, uint32_t seed) {
    const uint32_t m = 0x5bd1e995u;
    const int r = 24;
    uint32_t h = seed ^ static_cast<uint32_t>(len);
    const unsigned char* data = static_cast<const unsigned char*>(key);
    while (len >= 4) {
        uint32_t k = *reinterpret_cast<const uint32_t*>(data);
        k *= m;
        k ^= k >> r;
        k *= m;
        h *= m;
        h ^= k;
        data += 4;
        len -= 4;
    }
    switch (len) {
    case 3:
        h ^= static_cast<uint32_t>(data[2]) << 16;
    case 2:
        h ^= static_cast<uint32_t>(data[1]) << 8;
    case 1:
        h ^= static_cast<uint32_t>(data[0]);
        h *= m;
    }
    h ^= h >> 13;
    h *= m;
    h ^= h >> 15;
    return h;
}

uint32_t MurmurHash2LowerCase(const char* pString, int len, uint32_t nSeed) { // src: host.dll:0x2a1840 (569B x3)
    char* p = static_cast<char*>(STACKALLOC_ALIGNED(len + 1));
    for (int i = 0; i < len; ++i) {
        char c = pString[i];
        if (c >= 'A' && c <= 'Z') {
            c += 32;
        }
        p[i] = c;
    }
    return MurmurHash2_Inline(p, len, nSeed);
}
