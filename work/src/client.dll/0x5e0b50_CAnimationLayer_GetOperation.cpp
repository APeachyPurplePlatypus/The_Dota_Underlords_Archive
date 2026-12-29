// src: RTTI (.?AVCAnimationLayer@@ in client.dll / server.dll);
//      public Source SDK BaseAnimatingOverlay.cpp (fade-in / fade-out spline weight);
//      client.dll:0x5e0b50 (414 B, 5 chunks) and server.dll:0x6ede10 (414 B, 5 chunks) twin.
#include "source2/predictioncopy.h"
#include "source2/studio_hdr.h"

// src: server.dll:0x70112e / client.dll:0x5fca1e (16 B animation operation populated by GetOperation)
struct AnimationOperation_t {
    HSequence m_hSequence; // +0x00
    float m_flCycle;       // +0x04
    float m_flWeight;      // +0x08
    int32_t m_nType;       // +0x0c
};
static_assert(sizeof(AnimationOperation_t) == 0x10, "AnimationOperation_t size");

static inline float SimpleSpline(float value) {
    float valueSquared = value * value;
    return 3.0f * valueSquared - 2.0f * valueSquared * value;
}

// client.dll:0x5e0b50 / server.dll:0x6ede10 (414 B, 5 chunks)
void CAnimationLayer::GetOperation(AnimationOperation_t* pOperation) const {
    pOperation->m_flCycle = m_op.m_flCycle;
    pOperation->m_flWeight = m_op.m_flWeight.m_flValue;
    pOperation->m_hSequence = HSequence(m_op.m_hSequence);
    pOperation->m_nType = 1;

    if (IsWeightFixed() || m_bLooping || pOperation->m_flWeight == 0.0f || pOperation->m_hSequence.m_Value == -1) {
        return;
    }
    if (!m_pOverlayController) {
        return;
    }
    const CStudioHdr* const* ppModel = static_cast<const CStudioHdr* const*>(
        m_pOverlayController->m_pSkeletonInstance->m_modelState.m_hModel);
    if (!ppModel || !*ppModel) {
        return;
    }
    ISequence* pSeq = (*ppModel)->pSeqdesc(pOperation->m_hSequence);
    if (!pSeq || pSeq->IsSnap()) {
        return;
    }

    float flDuration = m_pOverlayController->SequenceDuration(pOperation->m_hSequence);
    float flTime = flDuration * pOperation->m_flCycle;
    if (flTime < pSeq->GetFadeInTime()) {
        float flFade = (pSeq->GetFadeInTime() - flTime) / pSeq->GetFadeInTime();
        pOperation->m_flWeight *= SimpleSpline(1.0f - flFade);
    } else if (flDuration - flTime < pSeq->GetFadeOutTime()) {
        float flFade = (pSeq->GetFadeOutTime() - (flDuration - flTime)) / pSeq->GetFadeOutTime();
        pOperation->m_flWeight *= SimpleSpline(1.0f - flFade);
    }
}
