// src: public/tier1/utlbuffer.h, tier1/utlbuffer.cpp
//      host.dll:0x2a0f60 (CUtlBuffer::GetStringInternal, 281B x3), 0x2a16f0 (CUtlBuffer::SeekPut, 169B x3)
// Reconstructed Source 2 Translation Unit: tier1/utlbuffer.cpp (GetStringInternal & SeekPut)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/legacy/utlbuffer.h" // legacy header (i5 2026-11-28): rows move to tier1_utlbuffer.cpp

void CUtlBuffer::GetStringInternal(char* pString, int maxLenInChars) { // src: host.dll:0x2a0f60 (281B x3)
    if (!IsValid()) {
        *pString = 0;
        return;
    }
    int nLen = GetStringLen();
    if (IsText()) {
        EatWhiteSpace();
    }
    if (nLen <= 0) {
        *pString = 0;
        m_nError |= GET_OVERFLOW;
        return;
    }
    if (nLen <= maxLenInChars) {
        Get(pString, nLen - 1);
        pString[nLen - 1] = 0;
    } else {
        Get(pString, maxLenInChars - 1);
        pString[maxLenInChars - 1] = 0;
        SeekGetInline(SEEK_CURRENT, nLen - maxLenInChars);
    }
    if (!IsText()) {
        if (CheckGetInline(1)) {
            ++m_nGet;
        }
    }
}

void CUtlBuffer::SeekPut(SeekType_t type, int offset) { // src: host.dll:0x2a16f0 (169B x3)
    int nNextPut = m_nPut;
    switch (type) {
    case SEEK_HEAD:
        nNextPut = offset;
        break;
    case SEEK_CURRENT:
        nNextPut += offset;
        break;
    case SEEK_TAIL:
        nNextPut = m_nMaxPut - offset;
        break;
    }
    int nMinOffset = -nNextPut - 1;
    PutOverflow(nMinOffset);
    m_nPut = nNextPut;
    AddNullTerminationInline();
}
