// src: vtable of CGameSceneNode (server.dll:0xef24d8 slot 10 -> 0x75a2e0; client.dll slot 10 -> 0x71a410);
//      calls slot 9 (GetSkeletonForAnim), slot 10 (InvalidateRecursive), slot 15 (OnInvalidate),
//      tail-calls server.dll:0x759240 / client.dll:0x718fd0 (FlushSceneNodeInvalidations).
#include "source2/client_entities.h"
#include "source2/resource_strong_handle.h"

extern CInterlockedInt g_nSceneNodeInvalidateDepth;                // src: server.dll:0x127b6b8, client.dll:0x1154228 guess: name
extern int g_nSceneNodeDeferInvalidateCount;                       // src: server.dll:0x12b37fc, client.dll:0x118d64c guess: name
extern CUtlVector<CGameSceneNode*> g_vecDeferredInvalidateNodes;   // src: server.dll:0x127b8e8, client.dll:0x11544e8 guess: name

// server.dll:0x75a2e0 / client.dll:0x71a410 (564 B, 5 chunks)
void CGameSceneNode::InvalidateRecursive(int nChangeFlags) {
    ++g_nSceneNodeInvalidateDepth;

    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(GetSkeletonForAnim());
    if (!pSkeleton || !pSkeleton->m_modelState.m_hModel || !*static_cast<void* const*>(pSkeleton->m_modelState.m_hModel)) {
        nChangeFlags &= ~0xD0;
    }

    if ((nChangeFlags & 0x50) && m_nDoNotSetAnimTimeInInvalidatePhysicsCount[0] != 0) {
        nChangeFlags |= 0x200;
    }

    int nOldFlags = m_nPendingChangeFlags;
    int nNewFlags = nOldFlags | nChangeFlags;
    if (nNewFlags != nOldFlags) {
        m_nPendingChangeFlags = nNewFlags;

        int nChildFlags = nChangeFlags & ~0x2D0;
        if (nChangeFlags & 0x100) {
            nChildFlags &= ~0x100;
        }
        if (nChangeFlags & 7) {
            nChildFlags |= 1;
            if (m_name.m_nHashCode == 0) {
                nChildFlags |= 8;
            }
        }

        int nBoneFlags = nChangeFlags & 0x4D0;
        if (nChildFlags != 0 || nBoneFlags != 0) {
            for (CGameSceneNode* pChild = static_cast<CGameSceneNode*>(m_pChild); pChild != nullptr; pChild = pChild->m_pNextSibling) {
                int nFlagsForChild = nChildFlags;
                if (nBoneFlags != 0) {
                    bool bAffectedByParentBones = (pChild->m_nHierarchyType != 0 && pChild->m_nHierarchyType != 3);
                    if (bAffectedByParentBones) {
                        nFlagsForChild |= 3;
                    }
                    if (pChild->m_nHierarchyType == 1) {
                        nFlagsForChild |= 0x80;
                    }
                }
                if (nFlagsForChild != 0) {
                    pChild->InvalidateRecursive(nFlagsForChild);
                }
            }
        }

        if (g_nSceneNodeDeferInvalidateCount == 0) {
            int nPending = m_nPendingChangeFlags;
            if (nPending != 0) {
                m_nPendingChangeFlags = 0;
                OnInvalidate(nPending);
            }
        } else if (nOldFlags == 0) {
            g_vecDeferredInvalidateNodes.AddToTail(this);
        }
    }

    --g_nSceneNodeInvalidateDepth;
    if (g_nSceneNodeInvalidateDepth == 0) {
        FlushPendingInvalidations();
    }
}
