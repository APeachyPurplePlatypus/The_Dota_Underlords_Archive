// src: public Source SDK c_baseanimating.cpp (C_BaseAnimating::GetSequenceGroundSpeed)
// client.dll:0x5e9400 (219 B)

#include "source2/client_entities.h"
#include "source2/client_base_animating_sequence.h"
#include "source2/studio_hdr.h"
#include "source2/interfaces/ianimationsystem.h"
#include "source2/mathlib/vector_inlines.h"

static inline float GetSequenceGroundSpeed(C_BaseAnimatingController* pController, CStudioHdr* pStudioHdr, HSequence hSequence)
{
    if (!pStudioHdr || !pStudioHdr->IsValidSequence(hSequence))
    {
        return 0.0f;
    }

    Vector vecDelta;
    float flTime = g_pAnimationSystem->EvaluateSequenceCycleRate(pStudioHdr, hSequence.m_Value, pController->m_flPoseParameter, &vecDelta);
    if (flTime > 0.0f)
    {
        return vecDelta.Length() / flTime;
    }

    return 0.0f;
}

float C_BaseAnimating::GetSequenceGroundSpeed(HSequence hSequence)
{
    C_BaseAnimatingController* pController = GetAnimationController(this);
    return ::GetSequenceGroundSpeed(pController, ModelPtr(pController), hSequence);
}
