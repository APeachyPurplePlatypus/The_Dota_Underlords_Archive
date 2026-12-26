// src: public/tier1/utlbuffer.h, tier1/utlbuffer.cpp
//      host.dll:0x2a0bd0 (CUtlBuffer::GetDelimitedCharInternal, 419B x3)
// Reconstructed Source 2 Translation Unit: tier1/utlbuffer.cpp (delimited char decoding)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/legacy/utlbuffer.h" // legacy header (i5 2026-11-28): rows move to tier1_utlbuffer.cpp

char CUtlBuffer::GetDelimitedCharInternal(CUtlCharConversion* pConv) { // src: host.dll:0x2a0bd0 (419B x3)
    char c;
    if (CheckGetInline(1)) {
        c = *(const char*)PeekGet();
        ++m_nGet;
    } else {
        c = 0;
    }
    if (c == pConv->GetEscapeChar()) {
        int nLength = pConv->MaxConversionLength();
        if (TellGet() >= TellMaxPut()) {
            nLength = 0;
            return '\0';
        }
        if (TellGet() + nLength > TellMaxPut()) {
            nLength = TellMaxPut() - TellGet();
        }
        CheckPeekGet(0, nLength);
        int nMaxGet = TellMaxPut() - TellGet();
        if (nMaxGet < nLength) {
            nLength = nMaxGet;
        }
        if (nLength == 0)
            return '\0';
        c = pConv->FindConversion((const char*)PeekGet(), &nLength);
        SeekGetInline(SEEK_CURRENT, nLength);
    }
    return c;
}
