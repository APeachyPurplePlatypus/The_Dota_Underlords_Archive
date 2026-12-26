// Reconstructed Source 2 Translation Unit: panorama_exact_helpers_p22.cpp
// src: client.dll:0xaf4f40, 0xbf69b0, 0xbf7d00, 0xbfd9e0, 0xc130c0 (5 exact-refs helpers).
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/panorama_exact_helpers_p22.h"

namespace panorama {

IUIEvent* MakeCallbackUIEvent(CUIEventType eventType, const IUIPanel* pTarget, const std::function<void()>& fn) {
    return new CUIEvent1<const std::function<void()>&>(eventType, pTarget, fn);
}

} // namespace panorama

CUtlStringDirect& CUtlStringDirect::AppendChar(char ch) {
    int nLen = m_pString ? static_cast<int>(strlen(m_pString)) : 0;
    uint32_t nNewLen = static_cast<uint32_t>(nLen + 1);
    CMemAllocSystemInitialize();
    char* pNew;
    if (m_pString) {
        pNew = static_cast<char*>(g_pMemAlloc->Realloc(m_pString, nNewLen + 1u));
    } else {
        pNew = static_cast<char*>(g_pMemAlloc->Alloc(nNewLen + 1u));
    }
    m_pString = pNew;
    pNew[nNewLen] = '\0';
    m_pString[nLen] = ch;
    return *this;
}

void CUtlStringDirect::SetDirect(const char* pValue, int nChars) {
    if (!pValue || nChars <= 0) {
        if (m_pString) {
            g_pMemAlloc->Free(m_pString);
            m_pString = nullptr;
        }
        return;
    }
    if (pValue == m_pString) {
        return;
    }
    CMemAllocSystemInitialize();
    uint32_t nAlloc = static_cast<uint32_t>(nChars + 1);
    char* pNew;
    if (m_pString) {
        pNew = static_cast<char*>(g_pMemAlloc->Realloc(m_pString, nAlloc));
    } else {
        pNew = static_cast<char*>(g_pMemAlloc->Alloc(nAlloc));
    }
    m_pString = pNew;
    pNew[static_cast<uint32_t>(nChars)] = '\0';
    memcpy(m_pString, pValue, static_cast<size_t>(nChars));
}

HKeySymbolTier1 CKeyValuesClientExt::GetNameSymbolCaseSensitive() const {
    if (this) {
        if (m_bKeySymbolCaseSensitive) {
            return HKeySymbolTier1(m_iKeyName);
        }
        HKeySymbolTier1 hSym = KeyValuesSystem()->GetCaseInsensitiveSymbol(m_iKeyName);
        return hSym;
    }
    return HKeySymbolTier1(0xFFFFFFu);
}

uint32_t ReadExactFileBytes(void* hFile, void* pBuf, uint32_t nBytes, uint32_t* pnBytesRead) {
    uint32_t nRead = 0;
    if (pnBytesRead) {
        *pnBytesRead = 0;
    }
    if (!ReadFile(hFile, pBuf, nBytes, &nRead, nullptr)) {
        return GetLastError();
    }
    if (!pnBytesRead) {
        if (static_cast<int32_t>(nRead) < static_cast<int32_t>(nBytes)) {
            SetLastError(38u);
            return 38u;
        }
    } else {
        *pnBytesRead = nRead;
    }
    return 0;
}
