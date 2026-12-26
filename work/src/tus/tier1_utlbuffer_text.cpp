// src: public/tier1/utlbuffer.h, tier1/utlbuffer.cpp
//      host.dll:0x2a0980 (EatWhiteSpace, 220B x3), 0x2a1350 (PeekWhiteSpace, 288B x3)
// Reconstructed Source 2 Translation Unit: tier1/utlbuffer.cpp (whitespace scanning methods)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/legacy/utlbuffer.h" // legacy header (i5 2026-11-28): rows move to tier1_utlbuffer.cpp

void CUtlBuffer::EatWhiteSpace() { // src: host.dll:0x2a0980 (220B x3, 4 CHAININFO)
    if (IsText() && IsValid()) {
        while (CheckGetInline(1)) {
            if (!UtlBuffer_IsWhitespace(*(const uint8_t*)PeekGet()))
                break;
            m_nGet += 1;
        }
    }
}

int CUtlBuffer::PeekWhiteSpace(int nOffset) { // src: host.dll:0x2a1350 (288B x3, 3 CHAININFO)
    if (!IsText() || !IsValid())
        return 0;
    while (CheckPeekGet(nOffset, 1)) {
        if (!UtlBuffer_IsWhitespace(*(const uint8_t*)PeekGet(nOffset)))
            break;
        ++nOffset;
    }
    return nOffset;
}
