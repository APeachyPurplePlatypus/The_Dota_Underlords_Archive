// src: host.dll:0x27f1b0 / server.dll:0xb5cef0 / client.dll:0xaa9800 (KeyValues3::ArrayRemoveElements, 270 B, 5-chunk chain x3;
//      declared in tier1/kv3.h; kv3lib KeyValues3 core, host.dll 0x27c500-0x2858f0)
// Frees the removed element values (back to their context cluster, or the standalone heap value) and closes the gap
// with the SDK CUtlVector::RemoveMultiple.
// Canonical recipe: area=tier1 (14.29.30037, --profile valve, /fp:fast).

#include "kv3_core_common.h"

void KeyValues3::ArrayRemoveElements(int nIndex, int nCount) {
    CKV3Array* pArr = (CKV3Array*)m_nValue;
    for (int i = 0; i < nCount; ++i) {
        KeyValues3* pElem = pArr->m_vecElements[nIndex + i];
        CKeyValues3Context* pCtx = nullptr;
        if (!m_bStandalone) {
            CKV3ValueCluster* pCluster = (CKV3ValueCluster*)(this - (m_nClusterIndex + 1));
            if (pCluster) {
                pCtx = pCluster->m_pContext;
            }
        }
        if (pCtx) {
            pCtx->FreeValueFromCluster(pElem, &pCtx->m_InlineCluster, &pCtx->m_vecClusters, &pCtx->m_pActiveCluster);
        } else {
            delete pElem;
        }
    }
    pArr->m_vecElements.RemoveMultiple(nIndex, nCount);
}
