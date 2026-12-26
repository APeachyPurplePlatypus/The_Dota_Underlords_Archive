// src: guess - CUtlVector<T> GrowVector / InsertBefore / AddToTail sweep (batch 19)
#include <cstdint>
#include <cstring>
#include "source2/tier1/utlvector.h"

struct B19S2 { uint16_t m_a; };
struct B19S4 { uint32_t m_a; };
struct B19S8 { uint64_t m_a; };
struct B19S16 { uint64_t m_a; uint64_t m_b; };
struct B19S40 { uint64_t m_a[5]; };
struct B19S48 { uint64_t m_a[6]; };

static_assert(sizeof(B19S2) == 2, "B19S2 size");
static_assert(sizeof(B19S4) == 4, "B19S4 size");
static_assert(sizeof(B19S8) == 8, "B19S8 size");
static_assert(sizeof(B19S16) == 16, "B19S16 size");
static_assert(sizeof(B19S40) == 40, "B19S40 size");
static_assert(sizeof(B19S48) == 48, "B19S48 size");

// src: guess - client.dll:0xc12220 / server.dll:0xbf8160 (32 B, zeroes +0x00 and +0x08)
struct B19S32Z0Z8 {
    uint64_t m_a;
    uint64_t m_b;
    uint64_t m_c;
    uint64_t m_d;
    B19S32Z0Z8() : m_a(0), m_b(0) {}
};
static_assert(sizeof(B19S32Z0Z8) == 32, "B19S32Z0Z8 size");

// src: guess - client.dll:0x316f60 / 0x317070 (40 B bitfield struct)
struct B19S40Bit {
    uint32_t m_a;
    struct Bits {
        uint32_t m_lo : 20;
        uint32_t m_mid : 4;
        uint32_t m_hi : 8;
        Bits() { m_mid = 0; m_hi = 0; m_lo = 0; }
    } m_bits;
    uint64_t m_q8;
    uint32_t m_b;
    uint64_t m_c;
    uint64_t m_d;
    B19S40Bit() : m_a(0), m_b(0), m_c(0), m_d(0) {}
};
static_assert(sizeof(B19S40Bit) == 40, "B19S40Bit size");

// src: guess - server.dll:0x1f4a80 (0x80 B struct with four nested vectors)
struct B19Vec24 {
    uint32_t m_size;
    uint64_t m_ptr;
    uint64_t m_alloc;
    B19Vec24() : m_size(0), m_ptr(0), m_alloc(0) {}
};
static_assert(sizeof(B19Vec24) == 24, "B19Vec24 size");

struct B19S128 {
    uint8_t m_flag;
    uint8_t m_reserved0[0x17];
    B19Vec24 m_v0;
    B19Vec24 m_v1;
    uint64_t m_reserved1;
    B19Vec24 m_v2;
    B19Vec24 m_v3;
    B19S128() : m_flag(0) {}
};
static_assert(sizeof(B19S128) == 0x80, "B19S128 size");

// src: guess - client.dll:0x6af860 / server.dll:0x1f93e0 (0xd0 B struct with CUtlVector<int> + 7 vectors)
struct B19S208 {
    int m_flag;
    uint32_t m_reserved0;
    CUtlVector<int> m_v0;
    uint32_t m_extra0;
    uint32_t m_reserved1;
    B19Vec24 m_v1;
    B19Vec24 m_v2;
    B19Vec24 m_v3;
    B19Vec24 m_v4;
    B19Vec24 m_v5;
    B19Vec24 m_v6;
    B19Vec24 m_v7;
    B19S208() : m_flag(1), m_extra0(0) {}
};
static_assert(sizeof(B19S208) == 0xd0, "B19S208 size");

// src: guess - client.dll:0x323d70 (0x68 = 104 B struct copy)
struct B19R104 {
    uint64_t m_words[13];
};
static_assert(sizeof(B19R104) == 104, "B19R104 size");

// src: guess - client.dll:0x08dfe0 (32 B struct copy clearing +0x08,+0x10 before copy)
struct B19R32 {
    uint64_t m_a;
    uint64_t m_b;
    uint64_t m_c;
    uint64_t m_d;
    B19R32(const B19R32& o) : m_a(o.m_a) {
        m_b = 0;
        m_c = 0;
        m_c = o.m_c;
        m_b = o.m_b;
        m_d = o.m_d;
    }
};
static_assert(sizeof(B19R32) == 32, "B19R32 size");

// GrowVector(int)
template void CUtlVector<B19S2>::GrowVector(int);
template void CUtlVector<B19S4>::GrowVector(int);
template void CUtlVector<B19S8>::GrowVector(int);
template void CUtlVector<B19S16>::GrowVector(int);
template void CUtlVector<B19S40>::GrowVector(int);

// InsertBefore(int)
template int CUtlVector<B19S32Z0Z8>::InsertBefore(int);
template int CUtlVector<B19S40Bit>::InsertBefore(int);

// InsertBefore(int, const T&)
template int CUtlVector<B19S4>::InsertBefore(int, const B19S4&);
template int CUtlVector<B19S48>::InsertBefore(int, const B19S48&);

// AddToTail()
template int CUtlVector<B19S208>::AddToTail();

// AddToTail(const T&)
template int CUtlVector<B19R104>::AddToTail(const B19R104&);
template int CUtlVector<B19R32>::AddToTail(const B19R32&);

// src: guess - CUtlVector<T>::AddToTailGetPtr() helper instantiations
template <class T>
T* B19AddToTailGetPtr(CUtlVector<T>& vec) {
    int elem = vec.m_Size;
    if (elem == vec.m_Memory.NumAllocated()) {
        vec.m_Memory.Grow(1);
    }
    ++vec.m_Size;
    Construct(&vec.m_Memory[elem]);
    return &vec.m_Memory[elem];
}
template B19S40Bit* B19AddToTailGetPtr<B19S40Bit>(CUtlVector<B19S40Bit>&);
template B19S128* B19AddToTailGetPtr<B19S128>(CUtlVector<B19S128>&);
