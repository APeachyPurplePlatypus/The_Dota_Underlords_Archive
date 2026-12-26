// src: RTTI .?AVCSkeletonInstance@@ slot 17; the base slot is server.dll:0x75aa80.
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"

inline CBaseEntity* GetOwner(const CGameSceneNode* pNode) { return static_cast<CBaseEntity*>(pNode->m_pOwner); }

// server.dll:0x78bcc0 (409 B)
void CSkeletonInstance::OnParentSet() {
    CGameSceneNode::OnParentSet();

    m_modelState.UpdateBoneFlagsForHierarchy();
    if (m_pParent) {
        if (CSkeletonInstance* pParentSkeleton = static_cast<CSkeletonInstance*>(m_pParent->GetSkeletonForAnim()))
            pParentSkeleton->m_modelState.UpdateBoneFlagsForHierarchy();
    }

    // The bodies of a skeleton that hangs on another one, or on a player, do not collide
    if (m_nHierarchyType != 0 && (m_nHierarchyType == 1 || GetOwner(m_pParent)->IsPlayer())) {
        CBaseEntity* pOwner = GetOwner(this);
        if (pOwner && pOwner->GetCollisionProp())
            m_bDisableSolidCollisionsForHierarchy = CollisionProp_DisableSolidContact(pOwner->GetCollisionProp());
    }
    m_modelState.OnIdealMotionTypeChanged(true);
}
