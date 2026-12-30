// src: RTTI - CBaseAnimatingController and CBaseAnimatingOverlayController, slot 10.
// src: guess - PostDataUpdate follows PreDataUpdate and consumes networked animation changes.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_animating_controller.h"

void CBaseAnimatingController::PostDataUpdate(C_BaseEntity* /*pOwner*/, int32_t nUpdateType) {
    bool bSequenceChanged = m_baseLayer.m_bSequenceChangeNetworked;
    bool bInputsChanged = m_bNetworkedAnimationInputsChanged;
    m_baseLayer.m_bSequenceChangeNetworked = false;
    m_bNetworkedAnimationInputsChanged = false;

    CBaseEntity* pOwner = m_pSkeletonInstance ? static_cast<CBaseEntity*>(m_pSkeletonInstance->m_pOwner) : nullptr;
    CBaseAnimating* pAnimating = pOwner->GetBaseAnimating();
    if (bInputsChanged || bSequenceChanged || nUpdateType == 0) {
        int nChangeFlags = bInputsChanged ? 0x10 : 0;
        if (bSequenceChanged)
            nChangeFlags |= 0x40;
        m_pSkeletonInstance->InvalidateRecursive(nChangeFlags);
        if (bSequenceChanged && pAnimating)
            pAnimating->AnimSlot225();
    }
}
