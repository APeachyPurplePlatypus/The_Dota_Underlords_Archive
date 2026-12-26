#pragma once
// src: Source 2 think-context string token (4-byte hash; case-insensitive MurmurHash2, seed 0x31415926, as server.dll:0xbdf690 computes at
//      run time); think-context tokens of literal names are folded at compile time (server.dll:0x7e0020 passes
//      0x075537f5 = token("FrictionRevertThink"), 0x807f60 reads 0x6eff12db = token("ColorCorrectionFadeOutThink")).
#include <stdint.h>

constexpr uint32_t StringTokenLower(uint32_t c) { return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c; }

constexpr uint32_t MurmurHash2LowerCaseConst(const char* pszString, uint32_t nLength, uint32_t nSeed) {
    const uint32_t m = 0x5bd1e995;
    const int r = 24;
    uint32_t h = nSeed ^ nLength;
    const char* p = pszString;
    while (nLength >= 4) {
        uint32_t k = StringTokenLower((uint8_t)p[0]) | (StringTokenLower((uint8_t)p[1]) << 8) |
                     (StringTokenLower((uint8_t)p[2]) << 16) | (StringTokenLower((uint8_t)p[3]) << 24);
        k *= m;
        k ^= k >> r;
        k *= m;
        h *= m;
        h ^= k;
        p += 4;
        nLength -= 4;
    }
    switch (nLength) {
    case 3: h ^= StringTokenLower((uint8_t)p[2]) << 16; // fall through
    case 2: h ^= StringTokenLower((uint8_t)p[1]) << 8; // fall through
    case 1: h ^= StringTokenLower((uint8_t)p[0]); h *= m;
    }
    h ^= h >> 13;
    h *= m;
    h ^= h >> 15;
    return h;
}

// The shared tier1_containers.h CUtlStringToken carries a debug-name pointer (16 B); think contexts travel as the
// bare 32-bit hash in a register, so they get their own 4-byte type here.
class CThinkContextToken {
public:
    template <uint32_t N>
    constexpr CThinkContextToken(const char (&szString)[N]) : m_nHashCode(MurmurHash2LowerCaseConst(szString, N - 1, 0x31415926u)) {}
    constexpr explicit CThinkContextToken(uint32_t nHashCode) : m_nHashCode(nHashCode) {}

    uint32_t m_nHashCode;
};
static_assert(CThinkContextToken("FrictionRevertThink").m_nHashCode == 0x075537f5u, "token hash");
static_assert(CThinkContextToken("ColorCorrectionFadeOutThink").m_nHashCode == 0x6eff12dbu, "token hash");
