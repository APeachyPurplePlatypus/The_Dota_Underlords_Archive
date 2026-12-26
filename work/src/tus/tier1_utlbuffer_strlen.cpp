// src: public/tier1/utlbuffer.h, tier1/utlbuffer.cpp
//      host.dll:0x2a1110 (CUtlBuffer::GetStringLen / PeekStringLength, 412B x3)
// Reconstructed Source 2 Translation Unit: tier1/utlbuffer.cpp (PeekStringLength)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/legacy/utlbuffer.h" // legacy header (i5 2026-11-28): rows move to tier1_utlbuffer.cpp

int CUtlBuffer::GetStringLen() { // src: host.dll:0x2a1110 (412B x3, PeekStringLength)
    if (!IsValid())
        return 0;
    int nOffset = 0;
    if (IsText()) {
        nOffset = PeekWhiteSpace(0);
    }
    int nStartingOffset = nOffset;
    do {
        int nPeekAmount = 128;
        if (TellGet() + nOffset >= TellMaxPut()) {
            nPeekAmount = 0;
        } else {
            if (TellGet() + nOffset + nPeekAmount > TellMaxPut()) {
                nPeekAmount = TellMaxPut() - TellGet() - nOffset;
            }
            CheckPeekGet(nOffset, nPeekAmount);
            int nMaxGet = TellMaxPut() - TellGet();
            if (nMaxGet < nPeekAmount) {
                nPeekAmount = nMaxGet;
            }
        }
        if (nPeekAmount == 0) {
            if (nOffset == nStartingOffset)
                return 0;
            return nOffset - nStartingOffset + 1;
        }
        const uint8_t* pTest = (const uint8_t*)PeekGet(nOffset);
        if (!IsText()) {
            for (int i = 0; i < nPeekAmount; ++i) {
                if (pTest[i] == 0)
                    return (i + nOffset - nStartingOffset + 1);
            }
        } else {
            for (int i = 0; i < nPeekAmount; ++i) {
                if (UtlBuffer_IsWhitespace(pTest[i]) || (pTest[i] == 0))
                    return (i + nOffset - nStartingOffset + 1);
            }
        }
        nOffset += nPeekAmount;
    } while (true);
}
