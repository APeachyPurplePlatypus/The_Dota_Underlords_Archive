// src: guess - CUtlVector<T>::AddToTail(const T&) for 80-byte struct with two CUtlString members (server.dll:0x411b70)
#include <cstdint>
#include <cstring>
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct B15Struct80 {
    uint64_t m_nField00;
    uint32_t m_nField08;
    CUtlString m_strField10;
    uint32_t m_nField18;
    uint32_t m_nField1C;
    float m_flField20[6];
    CUtlString m_strField38;
    uint32_t m_nField40;
    uint32_t m_nField44;
    uint32_t m_nField48;
    uint8_t m_nField4C;
};
static_assert(sizeof(B15Struct80) == 0x50, "B15Struct80 size");

template int CUtlVector<B15Struct80>::AddToTail(const B15Struct80& src);
