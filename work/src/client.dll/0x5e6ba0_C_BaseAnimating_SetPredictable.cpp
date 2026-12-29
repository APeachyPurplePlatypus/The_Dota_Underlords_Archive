// src: RTTI (.?AVC_BaseAnimating@@ vtable slot 112, inherited by C_DevtestHierarchy);
//      schema C_BaseEntity::m_bPredictable (+0x3ea), CSkeletonInstance::m_pAnimationController (+0x3c0);
//      mirrors C_BaseEntity::SetPredictable (client.dll:0x7cb230) followed by anim controller interpolation updates.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_entities.h"

extern void BaseEntity_OnPredictableChanged(C_BaseEntity* pEnt); // src: client.dll:0x7c3ab0
extern void BaseEntity_PropagatePredictable(C_BaseEntity* pEnt); // src: client.dll:0x7c3df0

static inline ISkeletonAnimationController* GetBaseAnimatingController(C_BaseAnimating* pEnt) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEnt->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}

static inline void BaseEntity_SetPredictableInline(C_BaseEntity* pEnt, bool bPredictable) {
    if (bPredictable != pEnt->m_bPredictable) {
        pEnt->m_bPredictable = bPredictable;
        for (int i = 0; i < 3; ++i) {
            pEnt->m_NetworkTransmitComponent[0x17a + i * 0x40] = 1;
        }
        BaseEntity_OnPredictableChanged(pEnt);
        for (C_BaseEntity* pChild = pEnt->FirstMoveChild(); pChild; pChild = pChild->NextMovePeer()) {
            BaseEntity_PropagatePredictable(pChild);
        }
    }
}

// client.dll:0x5e6ba0 (261 B, chained)
void C_BaseAnimating::SetPredictable(bool bPredictable) {
    if (bPredictable != m_bPredictable) {
        BaseEntity_SetPredictableInline(this, bPredictable);
        GetBaseAnimatingController(this)->UnregisterInterpolatedVars();
        if (GetModelPtr() && ShouldInterpolateAnimVars()) {
            GetBaseAnimatingController(this)->OnOwnerSpawned();
        }
        GetBaseAnimatingController(this)->OnClientSideAnimationChanged();
    }
}
