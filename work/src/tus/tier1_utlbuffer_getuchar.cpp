// src: public/tier1/utlbuffer.h, tier1/utlbuffer.cpp
//      host.dll:0x289650 (CUtlBuffer::GetUnsignedChar, 3ch CHAININFO 163 B, exact-refs imp:tier0.dll!V_strtoui64)
// Reconstructed Source 2 Translation Unit: tier1/utlbuffer.cpp (GetUnsignedChar)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/tier1/tier1_utlbuffer_getuchar.h"

// forceinline: CUtlBuffer::GetTypeText helper inlined into GetUnsignedChar
static __forceinline uint64_t ParseUnsignedText(CUtlBuffer& buf) {
    int nMaxLen = 128;
    if (!buf.CheckArbitraryPeekGet(0, nMaxLen)) {
        return 0;
    }
    const char* pStart = static_cast<const char*>(buf.PeekGet());
    char* pEnd = const_cast<char*>(pStart);
    uint64_t val = V_strtoui64(pStart, &pEnd, 10);
    int nConsumed = static_cast<int>(pEnd - pStart);
    if (nConsumed != 0) {
        buf.m_nGet += nConsumed;
    }
    return val;
}

uint8_t CUtlBufferCharOps::GetUnsignedChar() { // src: host.dll:0x289650 (3ch, 163 B)
    if (!IsText()) {
        if (CheckGet(sizeof(uint8_t))) {
            uint8_t val = *static_cast<const uint8_t*>(PeekGet());
            m_nGet += sizeof(uint8_t);
            return val;
        }
        return 0;
    }
    return static_cast<uint8_t>(ParseUnsignedText(*this));
}
