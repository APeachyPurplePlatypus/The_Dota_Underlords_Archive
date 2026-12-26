// Reconstructed Source 2 Translation Unit: tier1_kv3_helpers_p22.cpp
// src: public/tier1/kv3.h, public/tier1/utlvector.h;
//      verified across server.dll >= 0xb0fe80 and client.dll >= 0xa44650.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/tier1_kv3_helpers_p22.h"

bool LoadKV3FromTextDefaultFormat(KeyValues3* pKV, CUtlStringKV3* pError, const char* pszText,
                                  const CKV3FormatInfo& dstFmt, const char* pszName) {
    return LoadKV3FromTextString(pKV, pError, pszText, pszName, dstFmt, &g_KV3DefaultTextFormat);
}

CUtlVector<void*>* AllocEmptyUtlVector() {
    return new CUtlVector<void*>();
}

bool CAnimTokenPrefixParser::ParseTokenPrefix(const char** ppszCursor, int* pOutTokenIndex) const {
    for (unsigned int i = 0; i < 26u; ++i) {
        const char* pszPrefix = g_rgpszAnimTokenPrefixes[i];
        if (!pszPrefix || !*pszPrefix)
            continue;
        const char* pSaved = *ppszCursor;
        const char* pCur = pSaved;
        while (*pCur == ' ' || *pCur == '\t') {
            ++pCur;
            *ppszCursor = pCur;
        }
        const char* pAfter = _V_StringAfterPrefix(pCur, pszPrefix);
        *ppszCursor = pAfter;
        if (pAfter) {
            *pOutTokenIndex = static_cast<int>(i);
            return true;
        }
        *ppszCursor = pSaved;
    }
    return false;
}

CCommandLineTokenParser::CCommandLineTokenParser()
    : m_pInputStart(nullptr)
    , m_pCursor(nullptr)
    , m_pLastToken(nullptr)
    , m_pLineStart(nullptr)
    , m_bHasError(false) {
    CharacterSetBuild(&m_BreakSet, "{}()':");
}

CCommandLineTokenStream::CCommandLineTokenStream(void* pOwner)
    : m_pOwner(pOwner)
    , m_Parser() {}

bool CCommandLineTokenStream::ParseNext(const char* const* ppszSrc, void* pOutState) {
    m_Parser.ResetInput(*ppszSrc);
    return ExecuteParse(pOutState);
}

void DispatchDualPass(void* pArg0, int nArg1, void* pArg2, void* pArg3) {
    RunDualPassStep(false, pArg0, nArg1, pArg2, pArg3);
    RunDualPassStep(true, pArg0, nArg1, pArg2, pArg3);
}

void NotifyLinkedCallbacks(int nEventCode) {
    for (CLinkedCallbackNode* pNode = g_pLinkedCallbackHead; pNode != nullptr; pNode = pNode->m_pNext) {
        pNode->m_pfnCallback(pNode->m_pContext, nEventCode);
    }
}
