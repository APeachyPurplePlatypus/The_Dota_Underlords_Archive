// src: host.dll:0x27f3e0 (CKV3Table::ClearAndReserve, 798 B 5-chunk CHAININFO, 3-DLL shared, MSVC 14.29.30037 /Ob3)
// Source 2 Tier1 KeyValues3 table reset and pre-reservation of member parallel arrays and optional hash table.

#include "kv3_core_common.h"

void CKV3Table::ClearAndReserve(KeyValues3* pParent, int nReserve) {
    int nCount = m_vecKeyHashes.Count();
    for (int i = 0; i < nCount; ++i) {
        KeyValues3* pVal = m_vecValues[i];
        CKeyValues3Context* pCtx = nullptr;
        if (!pParent->m_bStandalone) {
            CKV3ValueCluster* pCluster = (CKV3ValueCluster*)(pParent - (pParent->m_nClusterIndex + 1));
            if (pCluster) {
                pCtx = pCluster->m_pContext;
            }
        }
        if (pCtx) {
            pCtx->FreeValueFromCluster(pVal, &pCtx->m_InlineCluster, &pCtx->m_vecClusters, &pCtx->m_pActiveCluster);
        } else {
            delete pVal;
        }
    }
    m_vecKeyHashes.m_Size = 0;
    m_vecValues.m_Size = 0;
    m_vecKeyNames.m_Size = 0;
    m_vecKeyTypes.m_Size = 0;
    if (nReserve != 0) {
        m_vecKeyHashes.EnsureCapacity(nReserve);
        m_vecValues.EnsureCapacity(nReserve);
        m_vecKeyNames.EnsureCapacity(nReserve);
        m_vecKeyTypes.EnsureCapacity(nReserve);
    }
    if (m_pHashTable) {
        if ((uint32_t)nReserve < 128) {
            delete m_pHashTable;
            m_pHashTable = nullptr;
        } else {
            m_pHashTable->RemoveAll();
        }
    }
}
