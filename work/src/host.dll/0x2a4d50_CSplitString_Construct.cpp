// src: tier1/strtools.cpp (`host.dll:0x2a4d50`, `server.dll:0xbf58c0`, `client.dll:0xc21650`, CSplitString::Construct, 673 B x3)
// Reconstructed Source 2 Translation Unit: Tier 1 CSplitString::Construct.
// Canonical recipe: area=tier1 (`14.29.30148`, `--profile valve`, flags=["/Ob3", "/fp:fast", "/Iwork/include"]).

#include "source2/tier1/splitstring.h"

__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch); // src: imp:tier0.dll!?V_stristr_fast@@YAPEBDPEBD0@Z

void CSplitString::Construct(const char* pString, const char** pSeparators, int nSeparators) { // src: public/tier1/strtools.cpp (host.dll:0x2a4d50, 673 B)
    int nLength = static_cast<int>(strlen(pString)) + 1;
    m_szBuffer = new char[nLength];
    memcpy(m_szBuffer, pString, nLength);

    Purge();

    const char* pCurPos = pString;
    while (true) {
        int iFirstSeparator = -1;
        const char* pFirstSeparator = nullptr;
        for (int i = 0; i < nSeparators; ++i) {
            const char* pTest = V_stristr_fast(pCurPos, pSeparators[i]);
            if (pTest && (!pFirstSeparator || pTest < pFirstSeparator)) {
                iFirstSeparator = i;
                pFirstSeparator = pTest;
            }
        }

        if (pFirstSeparator) {
            ptrdiff_t nSeparatorLen = static_cast<int>(strlen(pSeparators[iFirstSeparator]));
            if (pFirstSeparator > pCurPos) {
                char* pNewPos = m_szBuffer + (pCurPos - pString);
                pNewPos[static_cast<int>(pFirstSeparator - pCurPos)] = '\0';
                AddToTail(pNewPos);
            }
            pCurPos = pFirstSeparator + nSeparatorLen;
        } else {
            if (static_cast<int>(strlen(pCurPos))) {
                AddToTail(m_szBuffer + (pCurPos - pString));
            }
            return;
        }
    }
}
