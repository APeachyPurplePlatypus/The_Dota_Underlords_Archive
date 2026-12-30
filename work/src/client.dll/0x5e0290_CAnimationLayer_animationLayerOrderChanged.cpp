// src: str "animationLayerOrderChanged" registered for CAnimationLayer at client.dll:0x2f8a40
#include "source2/client_modelstate_helpers.h"
#include "source2/predictioncopy.h"

enum {
    ANIMATION_CHANGED = 0x10,
    SEQUENCE_CHANGED = 0x40,
    INACTIVE_LAYER_ORDER = 15,
};

template <typename T>
static void AssignNetworkVar(T& dst, const T& src) {
    if (dst != src)
        dst = src;
}

static inline void AssignQuantizedWeight(CNetworkedQuantizedFloat& dst, const CNetworkedQuantizedFloat& src) {
    if (dst.m_flValue != src.m_flValue) {
        const CQuantizedFloatRange* pRange = GetQuantizedFloatEncoderByIndex(dst.m_nEncoder);
        dst.m_flValue = CNetworkedQuantizedFloat::Clamp(src.m_flValue, pRange->m_flLow, pRange->m_flHigh);
    }
}

void CAnimationLayer::animationLayerOrderChanged(C_BaseEntity* pEntity, const int32_t* pNewValue) {
    const int32_t oldOrder = m_nOrder;
    AssignNetworkVar(m_nOrder, *pNewValue);
    if (m_pOverlayController && m_pOverlayController->m_bClientSideAnimation) {
        const bool isInactive = m_nOrder == INACTIVE_LAYER_ORDER;
        const bool wasInactive = oldOrder == INACTIVE_LAYER_ORDER;
        if (wasInactive != isInactive) {
            CNetworkedSequenceOperation reset(m_op);
            AssignNetworkVar(reset.m_flPrevCycle, 0.0f);
            float cycle = reset.m_flCycle;
            AssignNetworkVar(cycle, 0.0f);
            AssignNetworkVar(m_op.m_flPrevCycle, reset.m_flPrevCycle);
            AssignNetworkVar(m_op.m_flCycle, cycle);
            AssignNetworkVar(m_op.m_hSequence, reset.m_hSequence);
            AssignQuantizedWeight(m_op.m_flWeight, reset.m_flWeight);
        }
    }

    ClientEntity_AddToInterpolationList(pEntity, 0);
    const int changeFlags = m_nOrder == INACTIVE_LAYER_ORDER ? ANIMATION_CHANGED : (ANIMATION_CHANGED | SEQUENCE_CHANGED);
    CSkeletonInstance* skeleton = m_pOverlayController ? m_pOverlayController->m_pSkeletonInstance : nullptr;
    skeleton->InvalidateRecursive(changeFlags);
}
