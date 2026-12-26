// src: public/tier1/utlbuffer.h, tier1/utlbuffer.cpp
//      host.dll:0x2a1080 (CUtlBuffer::PeekGet, 135B x3)
// Reconstructed Source 2 Translation Unit: tier1/utlbuffer.cpp (bounded peek)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/legacy/utlbuffer.h" // legacy header (i5 2026-11-28): rows move to tier1_utlbuffer.cpp

const void* CUtlBuffer::PeekGet(int nMaxSize, int nOffset) { // src: host.dll:0x2a1080 (135B x3)
    if (!CheckPeekGet(nOffset, nMaxSize))
        return nullptr;
    return PeekGet(nOffset);
}
