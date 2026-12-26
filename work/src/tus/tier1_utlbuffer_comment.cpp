// src: public/tier1/utlbuffer.h, tier1/utlbuffer.cpp
//      host.dll:0x2a0860 (CUtlBuffer::EatCPPComment, 285B x3)
// Reconstructed Source 2 Translation Unit: tier1/utlbuffer.cpp (C++ comment skipping)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/legacy/utlbuffer.h" // legacy header (i5 2026-11-28): rows move to tier1_utlbuffer.cpp

bool CUtlBuffer::EatCPPComment() { // src: host.dll:0x2a0860 (285B x3)
    if (IsText() && IsValid()) {
        const char* pPeek = CheckPeekGet(0, 2) ? (const char*)PeekGet(0) : nullptr;
        if (!pPeek || pPeek[0] != '/' || pPeek[1] != '/')
            return false;
        m_nGet += 2;
        char prev = 0;
        for (char c = GetChar(); IsValid(); ) {
            if (c == '\n' && prev != '\\')
                break;
            prev = c;
            if (CheckGetInline(1)) {
                c = *(const char*)PeekGet();
                ++m_nGet;
            } else {
                c = 0;
            }
        }
        return true;
    }
    return false;
}
