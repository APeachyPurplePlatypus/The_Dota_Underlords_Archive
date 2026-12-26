// src: imp:vstdlib.dll!RegisterStringToken;
//      verified against server.dll:0xb39190, 0xb39240, 0xb1c9d0, 0xb9d560 &
//                       client.dll:0xa63870, 0xa63920, 0xa4af20, 0xaebfb0.
// Canonical recipe: 14.29.30037 --profile valve -- /Iwork/include.

#include "source2/entity_kv_ops_p27.h"

// 1. CEntityKeyValuesOps::SetEntryKeyString (server:0xb39190 / client:0xa63870, 3ch 166 B x2)
void CEntityKeyValuesOps::SetEntryKeyString(int32_t nIndex, const char* pszText) {
    if (m_nLockCount <= 0) {
        int32_t nLen = static_cast<int32_t>(strlen(pszText)) + 1;
        int32_t nAlign = (nLen >= 16) ? 16 : 8;
        char* pBuf = g_pEntityKVStringArena->AllocAligned(nLen, nAlign);
        CEntityKeyValueSlot* pSlots = static_cast<CEntityKeyValueSlot*>(m_vecValuePool.m_Memory.m_pMemory);
        pSlots[nIndex].m_pszKeyString = pBuf;
        int32_t nCopyLen = static_cast<int32_t>(strlen(pszText)) + 1;
        CEntityKeyValueSlot* pDstSlots = static_cast<CEntityKeyValueSlot*>(m_vecValuePool.m_Memory.m_pMemory);
        memcpy(pDstSlots[nIndex].m_pszKeyString, pszText, static_cast<size_t>(nCopyLen));
    }
}

// 2. CEntityKeyValuesOps::SetEntryValueString (server:0xb39240 / client:0xa63920, 3ch 166 B x2)
void CEntityKeyValuesOps::SetEntryValueString(int32_t nIndex, const char* pszText) {
    if (m_nLockCount <= 0) {
        int32_t nLen = static_cast<int32_t>(strlen(pszText)) + 1;
        int32_t nAlign = (nLen >= 16) ? 16 : 8;
        char* pBuf = g_pEntityKVStringArena->AllocAligned(nLen, nAlign);
        CEntityKeyValueSlot* pSlots = static_cast<CEntityKeyValueSlot*>(m_vecValuePool.m_Memory.m_pMemory);
        pSlots[nIndex].m_pszValueString = pBuf;
        int32_t nCopyLen = static_cast<int32_t>(strlen(pszText)) + 1;
        CEntityKeyValueSlot* pDstSlots = static_cast<CEntityKeyValueSlot*>(m_vecValuePool.m_Memory.m_pMemory);
        memcpy(pDstSlots[nIndex].m_pszValueString, pszText, static_cast<size_t>(nCopyLen));
    }
}

// 3. CEntityTargetMatcher::CEntityTargetMatcher (server:0xb1c9d0 / client:0xa4af20, 1ch 152 B x2)
CEntityTargetMatcher::CEntityTargetMatcher(
    CEntityInstance* pSource,
    const char* pszTarget,
    void* pCaller,
    void* pActivator,
    void* pExtra,
    void* pContext,
    uint32_t nFlags) {
    m_pSourceIdentity = pSource ? pSource->m_pEntity : nullptr;
    m_pSearchContext = pContext;
    m_nSearchFlags = nFlags;
    m_nMatchCount = 0;
    m_pLastNode = nullptr;
    uint8_t nFirstChar = static_cast<uint8_t>(*pszTarget);
    m_pPendingNode = nullptr;
    if (nFirstChar == '!') {
        m_pszTargetName = nullptr;
        m_pResolvedSpecial = g_pSpecialEntityResolver->ResolveSpecialTarget(pszTarget, pCaller, pActivator, pExtra);
    } else {
        m_pszTargetName = pszTarget;
        m_pResolvedSpecial = nullptr;
    }
}

// 4. CEntityStringTokenTable::FindByName (server:0xb9d560 / client:0xaebfb0, 1ch 126 B x2)
int32_t CEntityStringTokenTable::FindByName(const char* pszName) const {
    uint32_t nHash = 0;
    if (pszName && *pszName != '\0') {
        nHash = ComputeMurmurHash2(pszName, 0x31415926u);
        if (g_bRecordStringTokenDebug) {
            RegisterStringToken(nHash, pszName, 0, true);
        }
    }
    int32_t nDefault = -1;
    CStringTokenKey key;
    key.m_nHashCode = nHash;
    key.m_pszDebug = pszName;
    return m_TokenMap.Lookup(&key, &nDefault);
}
