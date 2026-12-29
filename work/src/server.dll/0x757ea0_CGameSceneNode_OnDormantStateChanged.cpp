// src: RTTI (.?AVCGameSceneNode@@, vtable server.dll:0xef24d8 slot 7);
//      schema (CGameSceneNode::m_bDormant +0x127, m_nHierarchyType +0x12c, m_pParent +0x48, m_hParent +0x78).
// src: guess - CGameSceneNode::OnDormantStateChanged (server.dll:0x757ea0, 409 B, 3 chunks).

#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"

static inline void ClearHierarchyBoneMask(uint32_t& nMaskState) {
    if (nMaskState != 0xfffffu) {
        RemoveBoneFlags(nMaskState, 0xc0000u);
    }
}

// server.dll:0x757ea0 (409 B, 3 chunks)
void CGameSceneNode::OnDormantStateChanged(CEntityInstance* pEntity, int nOldState, int nNewState) {
    (void)pEntity;
    (void)nOldState;
    bool bDormant = (nNewState != 0);
    if (bDormant == m_bDormant) {
        return;
    }

    if (bDormant) {
        int8_t nOldHierarchyType = m_nHierarchyType;
        DetachFromCurrentParent();
        if (nOldHierarchyType == 1) {
            if (CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(GetSkeletonForAnim())) {
                uint32_t* pMaskStates = reinterpret_cast<uint32_t*>(&pSkeleton->m_NetworkedIKContext[0x50]);
                ClearHierarchyBoneMask(pMaskStates[0]);
                ClearHierarchyBoneMask(pMaskStates[1]);
                ClearHierarchyBoneMask(pMaskStates[2]);
                pSkeleton->m_modelState.m_OpaqueModelTail[0] = 1;
                pSkeleton->m_modelState.UpdateBoneFlagsForHierarchy();
            }
        }
        if (m_pParent) {
            if (CSkeletonInstance* pParentSkeleton = static_cast<CSkeletonInstance*>(m_pParent->GetSkeletonForAnim())) {
                uint32_t* pMaskStates = reinterpret_cast<uint32_t*>(&pParentSkeleton->m_NetworkedIKContext[0x50]);
                ClearHierarchyBoneMask(pMaskStates[0]);
                ClearHierarchyBoneMask(pMaskStates[1]);
                ClearHierarchyBoneMask(pMaskStates[2]);
                pParentSkeleton->m_modelState.m_OpaqueModelTail[0] = 1;
                pParentSkeleton->m_modelState.UpdateBoneFlagsForHierarchy();
            }
        }
    } else {
        if (m_hParent.Get()) {
            PreParentChanged(true);
            PostParentChanged(true);
        }
    }

    m_bDormant = bDormant;
}
