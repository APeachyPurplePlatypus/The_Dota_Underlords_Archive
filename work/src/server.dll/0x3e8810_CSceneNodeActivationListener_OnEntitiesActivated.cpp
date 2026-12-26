// src: disasm server.dll:0x3e8810 / client.dll:0x2ab4f0 (805 B, 3 chunks);
//      called by CGameEntitySystem (server.dll:0x7470e0);
//      calls BuildSortedSceneNodeList (server.dll:0x3e78d0),
//      PreActivateDepthSlice (server.dll:0x3e7ba0), ActivateDepthSlice (server.dll:0x3e7bf0).
// src: guess - CSceneNodeActivationListener::OnEntitiesActivated
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/tier1/utlvector.h"

struct EntityActivationEntry_t {
    void* m_pIdentity;    // +0x00
    uint32_t m_nFlags;    // +0x08
    uint32_t m_nReserved; // +0x0c
};
static_assert(sizeof(EntityActivationEntry_t) == 0x10, "EntityActivationEntry_t size");

struct SceneNodeDepthEntry_t {
    int32_t m_nDepth;                        // +0x00
    int32_t m_nEntityIndex;                  // +0x04
    const EntityActivationEntry_t* m_pEntry; // +0x08
    CGameSceneNode* m_pNode;                 // +0x10
};
static_assert(sizeof(SceneNodeDepthEntry_t) == 0x18, "SceneNodeDepthEntry_t size");

class CSceneNodeActivationSystem {
public:
    virtual ~CSceneNodeActivationSystem();

    int32_t BuildSortedSceneNodeList(
        int32_t nCount,
        const void* pEntries,
        int32_t nStride,
        CUtlVector<SceneNodeDepthEntry_t>* pOutList,
        bool bUseHandle) const; // src: server.dll:0x3e78d0

    void PreActivateDepthSlice(const SceneNodeDepthEntry_t* pEntries, int32_t nCount); // src: server.dll:0x3e7ba0
    void ActivateDepthSlice(const SceneNodeDepthEntry_t* pEntries, int32_t nCount);    // src: server.dll:0x3e7bf0

    CUtlVector<void*> m_vecActiveGroups;           // +0x08
    CUtlVector<CGameSceneNode*> m_vecPendingNodes; // +0x20
};
static_assert(offsetof(CSceneNodeActivationSystem, m_vecPendingNodes) == 0x20, "m_vecPendingNodes offset");

extern CSceneNodeActivationSystem* g_pSceneNodeActivationSystem; // src: server.dll:0x125e670

class CSceneNodeActivationListener {
public:
    void OnEntitiesActivated(int32_t nCount, const EntityActivationEntry_t* pEntries);
};

void CSceneNodeActivationListener::OnEntitiesActivated(int32_t nCount, const EntityActivationEntry_t* pEntries) {
    CSceneNodeActivationSystem* pSystem = g_pSceneNodeActivationSystem;
    CUtlVectorFixedGrowable<SceneNodeDepthEntry_t, 256> vecSortedNodes;

    int32_t nMaxDepth = pSystem->BuildSortedSceneNodeList(
        nCount,
        pEntries,
        sizeof(EntityActivationEntry_t),
        reinterpret_cast<CUtlVector<SceneNodeDepthEntry_t>*>(&vecSortedNodes),
        false);
    int32_t nNodeCount = vecSortedNodes.Count();
    if (nNodeCount != 0) {
        int32_t nStart = 0;
        for (int32_t nDepth = 0; nDepth <= nMaxDepth; ++nDepth) {
            int32_t nSliceCount = 0;
            if (nStart < nNodeCount) {
                const SceneNodeDepthEntry_t* pNodes = vecSortedNodes.Base();
                for (int32_t i = nStart; i < nNodeCount; ++i) {
                    if (pNodes[i].m_nDepth > nDepth) {
                        break;
                    }
                    ++nSliceCount;
                }
            }
            if (nSliceCount > 0) {
                pSystem->PreActivateDepthSlice(&vecSortedNodes[nStart], nSliceCount);
                nStart += nSliceCount;
            }
        }
    }

    vecSortedNodes.RemoveAll();
    nMaxDepth = pSystem->BuildSortedSceneNodeList(
        nCount,
        pEntries,
        sizeof(EntityActivationEntry_t),
        reinterpret_cast<CUtlVector<SceneNodeDepthEntry_t>*>(&vecSortedNodes),
        true);
    nNodeCount = vecSortedNodes.Count();
    if (nNodeCount != 0) {
        for (int32_t i = 0; i < nNodeCount; ++i) {
            vecSortedNodes[i].m_pNode->m_bForceParentToBeNetworked[1] |= 0x20u;
        }
        int32_t nStart = 0;
        for (int32_t nDepth = 0; nDepth <= nMaxDepth; ++nDepth) {
            int32_t nSliceCount = 0;
            for (int32_t i = nStart; i < nNodeCount; ++i) {
                if (vecSortedNodes[i].m_nDepth > nDepth) {
                    break;
                }
                ++nSliceCount;
            }
            if (nSliceCount > 0) {
                pSystem->ActivateDepthSlice(&vecSortedNodes[nStart], nSliceCount);
                nStart += nSliceCount;
            }
        }
        while (pSystem->m_vecPendingNodes.Count() > 0) {
            pSystem->ActivateDepthSlice(nullptr, 0);
        }
    }
}
