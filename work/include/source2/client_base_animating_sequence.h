#pragma once
// The sequence of a C_BaseAnimating, which its animation controller holds. In the shipped code all of these are expanded at the caller.
// src: public Source SDK baseanimating.h, animation.h; client.dll:0x6e4ac0, 0x6e5360, 0x6e5b10, 0x6e5cc0
#include "client_base_animating_controller.h"
#include "client_entities.h"
#include "studio_animation.h"
#include "studio_sequence.h"

inline C_BaseAnimatingController* GetAnimationController(const C_BaseAnimating* pEntity) { // guess: name
    CSkeletonInstance* pSkeleton = pEntity->m_pGameSceneNode->GetSkeletonInstance();
    return pSkeleton ? static_cast<C_BaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}
inline C_BaseAnimatingController* GetAnimationControllerForUpdate(const C_BaseAnimating* pEntity) { // guess: name
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? static_cast<C_BaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}
inline CStudioHdr* ModelPtr(const C_BaseAnimatingController* pController) {
    CStudioHdr** hModel = reinterpret_cast<CStudioHdr**>(pController->m_pSkeletonInstance->m_modelState.m_hModel);
    return hModel ? *hModel : nullptr;
}

// The base layer of a controller, a CNetworkedSequenceOperation (client.dll:0x7621a0). As a member of an object of its own the cycle is
// stored before the skeleton instance is read (client.dll:0x6e5c3c and eight more places); a plain member of the controller gives the other order.
struct SequenceOperation_t { // guess: name
    HSequence m_hSequence; // +0x00
    int32_t m_nUnk04;      // +0x04 not read here
    int32_t m_nUnk08;      // +0x08 not read here
    float m_flPrevCycle;   // +0x0c guess: name; client.dll:0x6e4cd0 compares it with the cycle
    float m_flCycle;       // +0x10
};
inline SequenceOperation_t& BaseLayer(C_BaseAnimatingController* pController) { return reinterpret_cast<SequenceOperation_t&>(pController->m_baseLayer); }

// public Source SDK baseanimating.h, animation.cpp
inline HSequence GetSequence(const C_BaseAnimating* pEntity) { return GetAnimationController(pEntity)->GetSequence(); }
inline float GetPreviousCycle(const C_BaseAnimating* pEntity) { return BaseLayer(GetAnimationController(pEntity)).m_flPrevCycle; } // guess: name
inline float GetCycle(const C_BaseAnimating* pEntity) { return GetAnimationController(pEntity)->m_flBaseLayerCycle; }
inline float GetPlaybackRate(const C_BaseAnimating* pEntity) { return GetAnimationController(pEntity)->GetPlaybackRate(); }
inline void SetSequence(const C_BaseAnimating* pEntity, HSequence hSequence, int nFlags = 0) { GetAnimationControllerForUpdate(pEntity)->SetSequence(hSequence, nFlags); }
inline HSequence LookupSequence(const C_BaseAnimating* pEntity, const char* pszLabel) {
    CStudioHdr* pStudioHdr = ModelPtr(GetAnimationController(pEntity));
    if (!pStudioHdr)
        return HSequence(-1);
    return LookupSequence(pStudioHdr, pszLabel);
}
inline HSequence SelectWeightedSequence(const C_BaseAnimating* pEntity, int activity) {
    C_BaseAnimatingController* pController = GetAnimationController(pEntity);
    CStudioHdr* pStudioHdr = ModelPtr(pController);
    if (!pStudioHdr)
        return HSequence(-1);
    return SelectWeightedSequence(pStudioHdr, activity, pController->GetSequence());
}
inline bool IsValidSequence(const C_BaseAnimatingController* pController, HSequence hSequence) {
    CStudioHdr* pStudioHdr = ModelPtr(pController);
    return pStudioHdr && pStudioHdr->IsValidSequence(hSequence);
}
inline bool SequenceLoops(const C_BaseAnimating* pEntity) {
    C_BaseAnimatingController* pController = GetAnimationController(pEntity);
    CStudioHdr* pStudioHdr = ModelPtr(pController);
    HSequence hSequence;
    hSequence = pController->GetSequence();
    return IsValidSequence(pController, hSequence) && pStudioHdr->IsSequenceLooping(hSequence);
}
enum { SEQUENCE_CHANGED = 1 << 6 }; // public SDK name; guess: the value in this engine
inline C_BaseEntity* GetOwner(const CSkeletonAnimationController* pController) { // guess: name
    return pController->m_pSkeletonInstance ? static_cast<C_BaseEntity*>(pController->m_pSkeletonInstance->m_pOwner) : nullptr;
}
inline void InvalidateAnimation(CSkeletonAnimationController* pController, int nChangeFlags) { // guess: name; as in client.dll:0x5e85e0
    if (nChangeFlags & SEQUENCE_CHANGED) {
        if (C_BaseAnimating* pAnimating = GetOwner(pController)->GetBaseAnimating())
            pAnimating->v221();
    }
    pController->m_pSkeletonInstance->InvalidateRecursive(nChangeFlags);
}
inline void SetCycle(const C_BaseAnimating* pEntity, float flCycle) {
    C_BaseAnimatingController* pController = GetAnimationControllerForUpdate(pEntity);
    SequenceOperation_t& layer = BaseLayer(pController);
    if (layer.m_flCycle != flCycle) {
        layer.m_flCycle = flCycle;
        InvalidateAnimation(pController, 0x10);
    }
}
inline bool GotoSequence(const C_BaseAnimating* pEntity, HSequence iCurrentSequence, float flCurrentCycle, float flCurrentRate, HSequence iGoalSequence,
                         HSequence& nNextSequence, float& flNextCycle, int& iNextDir) {
    return GotoSequence(ModelPtr(GetAnimationController(pEntity)), iCurrentSequence, flCurrentCycle, flCurrentRate, iGoalSequence, nNextSequence,
                        flNextCycle, iNextDir);
}
