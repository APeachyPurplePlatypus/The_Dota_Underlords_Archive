// src: guess - CUtlVector<Elem120_t>::AddToTail (client.dll:0x08dc50)
#include <cstdint>
#include "source2/tier1/utlvector.h"

struct Elem120_t {
    uint64_t m_a[11];
    int16_t m_hHandleA;
    uint16_t m_nReserved;
    int16_t m_hHandleB;
    uint16_t m_uFields[13];

    Elem120_t() : m_hHandleA(-1), m_hHandleB(-1) {}
};
static_assert(sizeof(Elem120_t) == 0x78, "Elem120_t size");

template int CUtlVector<Elem120_t>::AddToTail();
