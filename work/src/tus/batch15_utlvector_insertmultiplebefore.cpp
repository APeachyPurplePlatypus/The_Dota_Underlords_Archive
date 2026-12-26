// src: guess - CUtlVector<T>::InsertMultipleBefore(int, int) out-of-line instantiations (batch 15)
#include <cstdint>
#include <cstring>
#include "source2/tier1/utlvector.h"

struct B15Init1Zero {
    uint8_t m_v;
    B15Init1Zero() : m_v(0) {}
};
static_assert(sizeof(B15Init1Zero) == 1, "B15Init1Zero size");

struct B15Init2Neg1 {
    uint16_t m_v;
    B15Init2Neg1() : m_v(0xFFFF) {}
};
static_assert(sizeof(B15Init2Neg1) == 2, "B15Init2Neg1 size");

struct B15Init4Zero {
    uint32_t m_v;
    B15Init4Zero() : m_v(0) {}
};
static_assert(sizeof(B15Init4Zero) == 4, "B15Init4Zero size");

struct B15Init8Zero {
    uint64_t m_v;
    B15Init8Zero() : m_v(0) {}
};
static_assert(sizeof(B15Init8Zero) == 8, "B15Init8Zero size");

struct B15Init12Handle {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;
    B15Init12Handle() : m_a(-1), m_b(-1), m_c(1) {}
};
static_assert(sizeof(B15Init12Handle) == 12, "B15Init12Handle size");

struct B15Init16Off8Zero {
    uint64_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    B15Init16Off8Zero() : m_b(0) {}
};
static_assert(sizeof(B15Init16Off8Zero) == 16, "B15Init16Off8Zero size");

template int CUtlVector<B15Init1Zero>::InsertMultipleBefore(int, int);
template int CUtlVector<B15Init2Neg1>::InsertMultipleBefore(int, int);
template int CUtlVector<B15Init4Zero>::InsertMultipleBefore(int, int);
template int CUtlVector<B15Init8Zero>::InsertMultipleBefore(int, int);
template int CUtlVector<B15Init12Handle>::InsertMultipleBefore(int, int);
template int CUtlVector<B15Init16Off8Zero>::InsertMultipleBefore(int, int);
