// src: public/tier1/utlbuffer.h, tier1/utlbuffer.cpp
//      host.dll:0x2a12b0 (CUtlBuffer::PeekStringMatch, 156B x3)
// Reconstructed Source 2 Translation Unit: tier1/utlbuffer.cpp (prefix string match)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/legacy/utlbuffer.h" // legacy header (i5 2026-11-28): rows move to tier1_utlbuffer.cpp

bool CUtlBuffer::PeekStringMatch(int nOffset, const char* pString, int nLen) { // src: host.dll:0x2a12b0 (156B x3)
    if (!CheckPeekGet(nOffset, nLen))
        return false;
    return _V_strncmp((const char*)PeekGet(nOffset), pString, nLen) == 0;
}
