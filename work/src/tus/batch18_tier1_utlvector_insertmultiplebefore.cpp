// src: guess - CUtlVector<T>::InsertMultipleBefore(int, int) out-of-line instantiations (batch 18 tier1 domain)
#include <cstdint>
#include <cstring>
#include "source2/tier1/utlvector.h"

struct B18T1Neg1 {
    uint8_t m_a;
    B18T1Neg1() : m_a(0xFF) {}
};
static_assert(sizeof(B18T1Neg1) == 1, "B18T1Neg1 size");

struct B18T64Neg1 {
    uint8_t m_a;
    uint8_t m_rest[63];
    B18T64Neg1() : m_a(0xFF) {}
};
static_assert(sizeof(B18T64Neg1) == 64, "B18T64Neg1 size");

struct B18T16Q0 {
    uint64_t m_a;
    uint64_t m_b;
    B18T16Q0() : m_a(0) {}
};
static_assert(sizeof(B18T16Q0) == 16, "B18T16Q0 size");

struct B18T16D0Q8 {
    uint32_t m_a;
    uint64_t m_b;
    B18T16D0Q8() : m_a(0), m_b(0) {}
};
static_assert(sizeof(B18T16D0Q8) == 16, "B18T16D0Q8 size");

struct B18T16D4Q8 {
    uint32_t m_a;
    uint32_t m_b;
    uint64_t m_c;
    B18T16D4Q8() : m_b(0), m_c(0) {}
};
static_assert(sizeof(B18T16D4Q8) == 16, "B18T16D4Q8 size");

struct B18T72W0Neg1 {
    uint16_t m_id;
    uint64_t m_body[8];
    B18T72W0Neg1() : m_id(0xFFFF) {}
};
static_assert(sizeof(B18T72W0Neg1) == 72, "B18T72W0Neg1 size");

struct B18T40D16Q24Q32 {
    uint64_t m_h0;
    uint64_t m_h1;
    uint32_t m_a;
    uint64_t m_b;
    uint64_t m_c;
    B18T40D16Q24Q32() : m_a(0), m_b(0), m_c(0) {}
};
static_assert(sizeof(B18T40D16Q24Q32) == 40, "B18T40D16Q24Q32 size");

template int CUtlVector<B18T1Neg1>::InsertMultipleBefore(int, int);
template int CUtlVector<B18T64Neg1>::InsertMultipleBefore(int, int);
template int CUtlVector<B18T16Q0>::InsertMultipleBefore(int, int);
template int CUtlVector<B18T16D0Q8>::InsertMultipleBefore(int, int);
template int CUtlVector<B18T16D4Q8>::InsertMultipleBefore(int, int);
template int CUtlVector<B18T72W0Neg1>::InsertMultipleBefore(int, int);
template int CUtlVector<B18T40D16Q24Q32>::InsertMultipleBefore(int, int);
