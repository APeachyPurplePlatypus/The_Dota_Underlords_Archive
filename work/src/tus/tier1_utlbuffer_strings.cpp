// src: public/tier1/utlbuffer.h, tier1/utlbuffer.cpp
//      host.dll:0x2a0d80 (CUtlBuffer::GetDelimitedString, 469B x3, 6 CHAININFO chunks)
// Reconstructed Source 2 Translation Unit: tier1/utlbuffer.cpp (delimited string reading)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/legacy/utlbuffer.h" // legacy header (i5 2026-11-28): rows move to tier1_utlbuffer.cpp

static bool PeekStringMatchInline(CUtlBuffer* self, int nOffset, const char* pString, int nLen) {
    if (!self->CheckPeekGet(nOffset, nLen))
        return false;
    return _V_strncmp((const char*)self->PeekGet(nOffset), pString, nLen) == 0;
}

void CUtlBuffer::GetDelimitedString(CUtlCharConversion* pConv, char* pString, int nMaxChars) { // src: host.dll:0x2a0d80 (469B x3, 6 CHAININFO)
    if (!IsText() || !pConv) {
        GetStringInternal(pString, nMaxChars);
        return;
    }
    if (!IsValid()) {
        *pString = 0;
        return;
    }
    EatWhiteSpace();
    if (!PeekStringMatch(0, pConv->GetDelimiter(), pConv->GetDelimiterLength())) {
        *pString = 0;
        return;
    }
    SeekGetInline(SEEK_CURRENT, pConv->GetDelimiterLength());
    int nLength = 0;
    while (IsValid()) {
        if (PeekStringMatchInline(this, 0, pConv->GetDelimiter(), pConv->GetDelimiterLength())) {
            SeekGetInline(SEEK_CURRENT, pConv->GetDelimiterLength());
            break;
        }
        char c = GetDelimitedCharInternal(pConv);
        if (nLength < nMaxChars) {
            pString[nLength] = c;
            ++nLength;
        }
    }
    if (nLength >= nMaxChars) {
        nLength = nMaxChars - 1;
    }
    pString[nLength] = '\0';
}
