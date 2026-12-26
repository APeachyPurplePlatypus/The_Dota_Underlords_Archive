// src: imp:tier0.dll!g_pMemAlloc (client.dll:0x2a34b0)
// Move-assign helper for a tagged pointer plus bitfield descriptor struct.
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlmemory.h"

struct TaggedBitfieldBuffer_t {
    uint64_t m_pTaggedPtr;          // +0x00 (low 3 bits are tag flags)
    uint32_t m_nField0 : 6;         // bits 0..5
    uint32_t m_nField1 : 6;         // bits 6..11
    uint32_t m_nField2 : 1;         // bit 12
    uint32_t m_nField3 : 6;         // bits 13..18
    uint32_t m_nField4 : 6;         // bits 19..24
    uint32_t m_nField5 : 6;         // bits 25..30
    uint32_t m_nField6 : 1;         // bit 31
    int32_t m_nIndex;               // +0x0c

    void MoveAssignTo(TaggedBitfieldBuffer_t& dst);
};

static_assert(sizeof(TaggedBitfieldBuffer_t) == 0x10, "size");

void TaggedBitfieldBuffer_t::MoveAssignTo(TaggedBitfieldBuffer_t& dst) {
    dst.m_nField4 = 0;
    if (dst.m_pTaggedPtr != 0) {
        uintptr_t pBase = dst.m_pTaggedPtr & ~static_cast<uintptr_t>(7);
        void* pOrig = *reinterpret_cast<void**>(pBase - sizeof(void*));
        g_pMemAlloc->RegionFree(0x37, pOrig);
    }
    dst.m_nIndex = -1;
    dst.m_nField0 = 0;
    dst.m_nField3 = 0;
    dst.m_pTaggedPtr = 0;

    dst.m_pTaggedPtr = m_pTaggedPtr;
    dst.m_nField0 = m_nField0;
    dst.m_nField1 = m_nField1;
    dst.m_nField2 = m_nField2;
    dst.m_nField3 = m_nField3;
    dst.m_nField4 = m_nField4;
    dst.m_nField5 = m_nField5;
    dst.m_nIndex = m_nIndex;

    m_nField0 = 0;
    m_nField3 = 0;
    m_nField4 = 0;
    m_pTaggedPtr = 0;
    m_nIndex = -1;
}
