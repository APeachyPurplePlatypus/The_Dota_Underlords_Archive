// Reconstructed Source 2 Translation Unit: tier1_kv_bitbuf_p22.cpp
// src: public/tier1/keyvalues.h, public/tier1/bitbuf.h, public/tier1/utlsymbol.h;
//      verified across server.dll >= 0xb0fe80 and client.dll >= 0xa44650.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/tier1_kv_bitbuf_p22.h"

void* CKeyValuesDeleteOps::AllocKeyValuesMemory() {
    return KeyValuesSystem()->AllocKeyValuesMemory();
}

void CKeyValuesDeleteOps::DeleteKeyValues(CKeyValuesDeleteOps* pKV) {
    if (!pKV)
        return;
    pKV->RemoveEverything();
    KV_CLEAR_VALUE_BODY(pKV);
    KeyValuesSystem()->FreeKeyValuesMemory(pKV);
}

bool CBitBufReadExt::ReadString(char* pStr, int maxLen, bool bLine, int* pOutNumChars) {
    bool bTooSmall = false;
    int iChar = 0;
    char* pOut = pStr;
    while (true) {
        int val;
        if (m_nDataBits - m_iCurBit < 8) {
            m_iCurBit = m_nDataBits;
            m_bOverflow = true;
            val = 0;
        } else {
            int iCur = m_iCurBit;
            m_iCurBit = iCur + 8;
            int iBit = iCur & 31;
            uint32_t iWordHigh = static_cast<uint32_t>((iCur + 7) >> 5);
            uint32_t iWordLow = static_cast<uint32_t>(iCur >> 5);
            uint32_t nHigh = m_pData[iWordHigh] << (32 - iBit);
            uint32_t nLow = m_pData[iWordLow] >> iBit;
            val = static_cast<int>(nHigh | nLow);
        }
        char ch = static_cast<char>(val);
        if (ch == 0)
            break;
        if (bLine && ch == '\n')
            break;
        if (iChar < maxLen - 1) {
            ++iChar;
            *pOut++ = ch;
        } else {
            bTooSmall = true;
        }
    }
    pStr[iChar] = '\0';
    if (pOutNumChars) {
        *pOutNumChars = iChar;
    }
    return !m_bOverflow && !bTooSmall;
}

void CUtlSymbolTableResetOps::RemoveAll() {
    m_StringIndices.Purge();
    m_StringPool.Purge();
    m_Lookup.RemoveAll();
}

void CHeapBlockStack::FreeToMark(const CHeapBlockMark* pMark) {
    CHeapBlockNode* pTarget = pMark->m_pBlock;
    while (m_pHead != pTarget) {
        CHeapBlockNode* pCur = m_pHead;
        CHeapBlockNode* pNext = pCur->m_pNext;
        g_pMemAlloc->Free(pCur);
        m_pHead = pNext;
    }
    if (m_pHead) {
        m_pHead->m_nUsed = pMark->m_nUsed;
    }
}

CMainThreadAllocGuard::~CMainThreadAllocGuard() {
    if (ThreadInMainThread()) {
        if (--g_nMainThreadAllocScopeDepth == 0) {
            g_bMainThreadAllocEnabled = true;
        }
    }
}
