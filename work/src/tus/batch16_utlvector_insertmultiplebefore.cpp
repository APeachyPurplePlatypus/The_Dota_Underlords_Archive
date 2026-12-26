// src: guess - CUtlVector<T>::InsertMultipleBefore(int, int) out-of-line instantiations (batch 16)
#include <cstdint>
#include <cstring>
#include "source2/tier1/utlvector.h"

struct B16S8Off0D0 {
    uint32_t m_a;
    uint32_t m_b;
    B16S8Off0D0() : m_a(0) {}
};
static_assert(sizeof(B16S8Off0D0) == 8, "B16S8Off0D0 size");

struct B16S4Neg1 {
    int32_t m_a;
    B16S4Neg1() : m_a(-1) {}
};
static_assert(sizeof(B16S4Neg1) == 4, "B16S4Neg1 size");

struct B16S8B0D4 {
    uint8_t m_a;
    uint32_t m_b;
    B16S8B0D4() : m_a(0), m_b(0) {}
};
static_assert(sizeof(B16S8B0D4) == 8, "B16S8B0D4 size");

struct B16S8W0D4 {
    uint16_t m_a;
    uint32_t m_b;
    B16S8W0D4() : m_a(0), m_b(0) {}
};
static_assert(sizeof(B16S8W0D4) == 8, "B16S8W0D4 size");

struct B16S16Q0D8 {
    uint64_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    B16S16Q0D8() : m_a(0), m_b(0) {}
};
static_assert(sizeof(B16S16Q0D8) == 16, "B16S16Q0D8 size");

struct B16S8W0B2D4 {
    uint16_t m_a;
    uint8_t m_b;
    uint32_t m_c;
    B16S8W0B2D4() : m_a(0), m_b(0), m_c(0) {}
};
static_assert(sizeof(B16S8W0B2D4) == 8, "B16S8W0B2D4 size");

struct B16S24Q16 {
    uint64_t m_a;
    uint64_t m_b;
    uint32_t m_c0;
    uint32_t m_c1;
    B16S24Q16() : m_c0(0), m_c1(0) {}
};
static_assert(sizeof(B16S24Q16) == 24, "B16S24Q16 size");

struct B16S24D0Q8Q16 {
    uint32_t m_a;
    uint64_t m_b;
    uint64_t m_c;
    B16S24D0Q8Q16() : m_a(0), m_b(0), m_c(0) {}
};
static_assert(sizeof(B16S24D0Q8Q16) == 24, "B16S24D0Q8Q16 size");

struct B16S72Triple {
    B16S24D0Q8Q16 m_x;
    B16S24D0Q8Q16 m_y;
    B16S24D0Q8Q16 m_z;
};
static_assert(sizeof(B16S72Triple) == 72, "B16S72Triple size");

struct B16S32Q8 {
    uint64_t m_a;
    uint32_t m_b0;
    uint32_t m_b1;
    uint64_t m_c;
    uint64_t m_d;
    B16S32Q8() : m_b0(0), m_b1(0) {}
};
static_assert(sizeof(B16S32Q8) == 32, "B16S32Q8 size");

struct B16S32Q8Q16 {
    uint64_t m_a;
    uint64_t m_b;
    uint64_t m_c;
    uint64_t m_d;
    B16S32Q8Q16() : m_b(0), m_c(0) {}
};
static_assert(sizeof(B16S32Q8Q16) == 32, "B16S32Q8Q16 size");

struct B16S16Q0Q8 {
    uint64_t m_a;
    uint64_t m_b;
    B16S16Q0Q8() : m_a(0), m_b(0) {}
};
static_assert(sizeof(B16S16Q0Q8) == 16, "B16S16Q0Q8 size");

struct B16S32D8Q16Q24 {
    uint64_t m_a;
    uint32_t m_b;
    uint64_t m_c;
    uint64_t m_d;
    B16S32D8Q16Q24() : m_b(0), m_c(0), m_d(0) {}
};
static_assert(sizeof(B16S32D8Q16Q24) == 32, "B16S32D8Q16Q24 size");

struct B16S32Q4Q16Q24 {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    uint32_t m_flags;
    uint64_t m_d;
    uint64_t m_e;
    B16S32Q4Q16Q24() : m_b(0), m_c(0), m_d(0), m_e(0) {}
};
static_assert(sizeof(B16S32Q4Q16Q24) == 32, "B16S32Q4Q16Q24 size");

struct B16S16D0W4Q8 {
    uint32_t m_a;
    uint16_t m_b;
    uint64_t m_c;
    B16S16D0W4Q8() : m_a(0), m_b(0), m_c(0) {}
};
static_assert(sizeof(B16S16D0W4Q8) == 16, "B16S16D0W4Q8 size");

struct B16S16Neg1Pair {
    int64_t m_a;
    int64_t m_b;
    B16S16Neg1Pair() : m_a(-1), m_b(-1) {}
};
static_assert(sizeof(B16S16Neg1Pair) == 16, "B16S16Neg1Pair size");

struct B16S16D0D4OneQ8 {
    int32_t m_a;
    int32_t m_b;
    uint64_t m_c;
    B16S16D0D4OneQ8() : m_a(0), m_b(1), m_c(0) {}
};
static_assert(sizeof(B16S16D0D4OneQ8) == 16, "B16S16D0D4OneQ8 size");

struct B16S32Complex {
    uint8_t m_a;
    uint32_t m_b;
    uint8_t m_c;
    uint32_t m_hi;
    uint8_t m_d;
    uint64_t m_e;
    B16S32Complex() : m_a(0), m_b(0), m_c(0), m_d(0), m_e(0) {}
};
static_assert(sizeof(B16S32Complex) == 32, "B16S32Complex size");

struct B16S12Q0W8 {
    uint32_t m_a;
    uint32_t m_b;
    uint16_t m_c;
    B16S12Q0W8() : m_a(0), m_b(0), m_c(0) {}
};
static_assert(sizeof(B16S12Q0W8) == 12, "B16S12Q0W8 size");

struct B16S40Q4D16Q24Q32 {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    uint32_t m_d;
    uint32_t m_e;
    uint64_t m_f;
    uint64_t m_g;
    B16S40Q4D16Q24Q32() : m_b(0), m_c(0), m_e(0), m_f(0), m_g(0) {}
};
static_assert(sizeof(B16S40Q4D16Q24Q32) == 40, "B16S40Q4D16Q24Q32 size");

template int CUtlVector<B16S8Off0D0>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S4Neg1>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S8B0D4>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S8W0D4>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S16Q0D8>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S8W0B2D4>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S24Q16>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S24D0Q8Q16>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S72Triple>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S32Q8>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S32Q8Q16>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S16Q0Q8>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S32D8Q16Q24>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S32Q4Q16Q24>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S16D0W4Q8>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S16Neg1Pair>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S16D0D4OneQ8>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S32Complex>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S12Q0W8>::InsertMultipleBefore(int, int);
template int CUtlVector<B16S40Q4D16Q24Q32>::InsertMultipleBefore(int, int);
