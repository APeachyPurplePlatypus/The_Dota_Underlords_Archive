// src: disasm server.dll / client.dll shared listener broadcast & hierarchy depth ops
#include "source2/shared_tree_and_dispatch_g17.h"

void CEntityListenerRegistry::BroadcastSingle(void* pArg) {
    IEntitySingleListener* pListeners[1024];
    int32_t nCount = CollectListeners(pListeners);
    for (int i = 0; i < nCount; ++i) {
        if (pListeners[i]) {
            pListeners[i]->OnNotify(pArg);
        }
    }
}

void CEntityListenerRegistry::BroadcastTriple(void* pArg1, void* pArg2, bool bFlag) {
    IEntityTripleListener* pListeners[1024];
    int32_t nCount = CollectListeners(pListeners);
    for (int i = 0; i < nCount; ++i) {
        if (pListeners[i]) {
            pListeners[i]->OnNotify(pArg1, pArg2, bFlag);
        }
    }
}

int32_t CSceneNodeHierarchyDepth::CountDepth(const CGameSceneNode* pNode, bool bUseHandle) const {
    const CGameSceneNode* pParent = bUseHandle
        ? ResolveSceneNodeParent(&pNode->m_hParent)
        : pNode->m_pParent;
    if (!pParent) {
        return 0;
    }
    return CountDepth(pParent, bUseHandle) + 1;
}
