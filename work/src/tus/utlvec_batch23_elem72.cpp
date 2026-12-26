// src: guess - CUtlVector<Elem72_t>::AddToTail (server.dll:0x76d990, client.dll:0x71fbf0)
#include <cstdint>
#include "source2/tier1/utlvector.h"

struct Pair16_t {
    int64_t m_n00;
    uint64_t m_p08;
    Pair16_t() : m_n00(-1), m_p08(0) {}
};

struct Elem72_t {
    uint64_t m_p00;
    Pair16_t m_sub08;
    uint32_t m_u18;
    uint64_t m_p20;
    uint64_t m_p28;
    uint16_t m_w30;
    uint32_t m_a34;
    uint32_t m_b38;
    uint32_t m_c3c;
    uint32_t m_d40;
    uint32_t m_e44;

    Elem72_t() : m_p00(0), m_u18(0) {
        m_sub08.m_n00 = -1;
        m_sub08.m_p08 = 0;
        m_p20 = 0;
        m_p28 = 0;
        m_w30 = 0;
        m_a34 = 0;
        m_b38 = 0;
        m_c3c = 0;
        m_d40 = 0;
    }
};
static_assert(sizeof(Elem72_t) == 0x48, "Elem72_t size");
template int CUtlVector<Elem72_t>::AddToTail();