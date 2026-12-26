// src: guess - CUtlVector<T>::InsertMultipleBefore(int, int) out-of-line instantiations (batch 17 tier1 domain)
#include <cstdint>
#include <cstring>
#include "source2/tier1/utlvector.h"

struct B17T24WNeg1Q8W16 {
    uint16_t m_a;
    uint64_t m_b;
    uint16_t m_c;
    B17T24WNeg1Q8W16() : m_a(0xFFFF), m_b(0), m_c(0xFFFF) {}
};
static_assert(sizeof(B17T24WNeg1Q8W16) == 24, "B17T24WNeg1Q8W16 size");

struct B17T56D0SixQ {
    uint32_t m_a;
    uint64_t m_b;
    uint64_t m_c;
    uint64_t m_d;
    uint64_t m_e;
    uint64_t m_f;
    uint64_t m_g;
    B17T56D0SixQ() : m_a(0), m_b(0), m_c(0), m_d(0), m_e(0), m_f(0), m_g(0) {}
};
static_assert(sizeof(B17T56D0SixQ) == 56, "B17T56D0SixQ size");

template int CUtlVector<B17T24WNeg1Q8W16>::InsertMultipleBefore(int, int);
template int CUtlVector<B17T56D0SixQ>::InsertMultipleBefore(int, int);
