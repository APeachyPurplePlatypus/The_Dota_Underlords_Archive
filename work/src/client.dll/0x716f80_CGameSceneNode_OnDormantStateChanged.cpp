// src: RTTI (.?AVCGameSceneNode@@, vtable client.dll:0xe506b8 slot 7);
//      str "ent_revert_dormancy_change" (ConVar client.dll:0x1160300);
//      schema (CGameSceneNode::m_bDormant +0x127, m_nHierarchyType +0x12c, m_pParent +0x48, m_hParent +0x78).
// src: guess - CGameSceneNode::OnDormantStateChanged (client.dll:0x716f80, 426 B, 3 chunks).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/client_gamemovement.h"

extern ConVar ent_revert_dormancy_change; // src: str "ent_revert_dormancy_change" (client.dll:0x1160300)

static inline void ClearHierarchyBoneMask(uint32_t& nMaskState) {
    if (nMaskState != 0xfffffu) {
        RemoveBoneFlags(nMaskState, 0xc0000u);
    }
}

// client.dll:0x716f80 (426 B, 3 chunks)
void CGameSceneNode::OnDormantStateChanged(CEntityInstance* pEntity, int nOldState, int nNewState) {
    (void)pEntity;
    (void)nOldState;
    bool bDormant = (nNewState != 0);
    if (bDormant == m_bDormant) {
        return;
    }

    if (bDormant) {
        if (ent_revert_dormancy_change.GetInt() != 0) {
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
        }
    } else {
        if (m_hParent.Get()) {
            PreParentChanged(true);
            PostParentChanged(true);
        }
    }

    m_bDormant = bDormant;
}
