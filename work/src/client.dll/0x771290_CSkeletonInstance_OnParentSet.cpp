// src: RTTI .?AVCSkeletonInstance@@ slot 17, vtable client.dll:0xe57b88; server twin server.dll:0x78bcc0
#include "source2/client_collision_attribute_change.h"

inline C_BaseEntity* GetOwner(const CGameSceneNode* pNode) { return static_cast<C_BaseEntity*>(pNode->m_pOwner); }

// client.dll:0x771290 (242 B)
void CSkeletonInstance::OnParentSet() {
    CGameSceneNode::OnParentSet();

    m_modelState.UpdateBoneFlagsForHierarchy();
    if (m_pParent) {
        if (CSkeletonInstance* pParentSkeleton = static_cast<CSkeletonInstance*>(m_pParent->GetSkeletonForAnim()))
            pParentSkeleton->m_modelState.UpdateBoneFlagsForHierarchy();
    }

    // The bodies of a skeleton that hangs on another one, or on a player, do not collide
    if (m_nHierarchyType != 0 && (m_nHierarchyType == 1 || GetOwner(m_pParent)->IsPlayer())) {
        C_BaseEntity* pOwner = GetOwner(this);
        if (pOwner && pOwner->GetCollisionProp())
            m_bDisableSolidCollisionsForHierarchy = CollisionProp_DisableSolidContact(pOwner->GetCollisionProp());
    }
    m_modelState.OnIdealMotionTypeChanged(true);
}
