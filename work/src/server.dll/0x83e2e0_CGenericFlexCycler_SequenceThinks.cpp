// Two think functions of CGenericFlexCycler. 0x83dde0, 0x83e7c0 and 0x83eba0 have sources of their own.
// src: schema and RTTI of the class; public Source SDK game/server/BaseAnimatingOverlay.cpp
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_generic_flex_cycler.h"
#include "source2/server_animating_controller.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_think.h"
#include "source2/studio_animation.h"

enum : uint32_t { TEST_THINK_CONTEXT = 0x266253ae }; // src: hash of "TestModeThink", inferred: all test functions share it

inline CBaseAnimatingController* ControllerOf(CSkeletonInstance* pSkeleton) { // guess: name
    return pSkeleton ? reinterpret_cast<CBaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}

inline CBaseAnimatingController* GetAnimationController(const CBaseEntity* pEntity) {
    return ControllerOf(pEntity->m_pGameSceneNode->GetSkeletonInstance());
}

inline CBaseAnimatingController* GetAnimationControllerForUpdate(CBaseEntity* pEntity) {
    return ControllerOf(static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim()));
}

inline CBaseAnimatingOverlayController* GetOverlayController(CBaseEntity* pEntity) { // guess: name
    return dynamic_cast<CBaseAnimatingOverlayController*>(static_cast<CSkeletonAnimationController*>(GetAnimationControllerForUpdate(pEntity)));
}

inline HSequence LookupSequence(CBaseEntity* pEntity, const char* pszName) { // public Source SDK CBaseAnimating::LookupSequence
    CStudioHdr** hModel = static_cast<CStudioHdr**>(GetAnimationController(pEntity)->m_pSkeletonInstance->m_modelState.m_hModel);
    CStudioHdr* pStudioHdr = hModel ? *hModel : nullptr;
    if (pStudioHdr)
        return LookupSequence(pStudioHdr, pszName);
    return HSequence(-1);
}

// public Source SDK baseanimating.h CBaseAnimating::GetSequence, SetSequence
inline HSequence GetSequence(const CBaseEntity* pEntity) { return GetAnimationController(pEntity)->GetSequence(); }
inline void SetSequence(CBaseEntity* pEntity, HSequence hSequence, int nFlags) {
    GetAnimationControllerForUpdate(pEntity)->SetSequence(hSequence, nFlags);
}

// public Source SDK BaseAnimatingOverlay.cpp CBaseAnimatingOverlay::AddGestureSequence
inline int AddGestureSequence(CBaseEntity* pEntity, HSequence hSequence, bool bAutokill) {
    CBaseAnimatingOverlayController* pController = GetOverlayController(pEntity);
    int iLayer = pController->AddLayeredSequence(hSequence, 0);
    pController->SetLayerAutokill(iLayer, bAutokill);
    return iLayer;
}

// server.dll:0x83e2e0 (547 B); 8 of 13 references proven, the others masked
void CGenericFlexCycler::ResetSequencesThink() {
    SetSequence(this, GetSequence(this), 1);

    if (m_nTestIndex == 0) {
        HSequence hSequence = LookupSequence(this, m_layerSequence[0].String());
        m_nLayerIndex[0] = AddGestureSequence(this, hSequence, false);
        ++m_nTestIndex;
    } else {
        int nLayerIndex = m_nLayerIndex[0];
        CAnimationLayer* pLayer = GetOverlayController(this)->GetAnimOverlay(nLayerIndex);
        pLayer->SetSequence(pLayer->m_op.m_hSequence, 1);
    }

    Entity_SetNextThink(this, CurTime() + 0.5f, ThinkContextToken(TEST_THINK_CONTEXT));
}

// server.dll:0x83e510 (375 B); 4 of 8 references proven, the others masked
void CGenericFlexCycler::TriggerAnimEventsThink() {
    for (int i = 0; i < sizeof(m_layerSequence) / sizeof(m_layerSequence[0]); i++) {
        if (m_layerSequence[i].m_pString) {
            HSequence hSequence = LookupSequence(this, m_layerSequence[i].m_pString);
            AddGestureSequence(this, hSequence, true);
        }
    }

    Entity_SetNextThink(this, CurTime() + 1.5f, ThinkContextToken(TEST_THINK_CONTEXT));
}
