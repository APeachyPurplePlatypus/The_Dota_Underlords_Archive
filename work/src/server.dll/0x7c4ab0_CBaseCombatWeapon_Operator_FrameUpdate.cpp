// src: RTTI .?AVCBaseCombatWeapon@@ slot 395; public Source SDK basecombatweapon.cpp CBaseCombatWeapon::Operator_FrameUpdate;
//      str "CBaseCombatWeapon::Operator_FrameUpdate one or both of the ModelPtrs is NULL w:%s v:%s\n"
#define GAME_DLL
#include "source2/server_combat_weapon.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_viewmodel.h"
#include "source2/studio_animation.h"
#include "source2/studio_hdr.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

inline CSkeletonAnimationController* ControllerOf(CSkeletonInstance* pSkeleton) { // guess: name
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}
inline CSkeletonAnimationController* GetAnimationController(const CBaseEntity* pEntity) {
    return ControllerOf(pEntity->m_pGameSceneNode->GetSkeletonInstance());
}
inline CSkeletonAnimationController* GetAnimationControllerForUpdate(CBaseEntity* pEntity) {
    return ControllerOf(static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim()));
}
inline CStudioHdr* ModelPtr(const CSkeletonAnimationController* pController) { // guess: name
    CStudioHdr** hModel = static_cast<CStudioHdr**>(pController->m_pSkeletonInstance->m_modelState.m_hModel);
    return hModel ? *hModel : nullptr;
}

// public Source SDK baseanimating.h; the same forms as in client_base_animating_sequence.h
inline bool IsValidSequence(const CSkeletonAnimationController* pController, HSequence hSequence) {
    CStudioHdr* pStudioHdr = ModelPtr(pController);
    return pStudioHdr && pStudioHdr->IsValidSequence(hSequence);
}
inline bool SequenceLoops(const CBaseEntity* pEntity) {
    CSkeletonAnimationController* pController = GetAnimationController(pEntity);
    CStudioHdr* pStudioHdr = ModelPtr(pController);
    HSequence hSequence;
    hSequence = pController->GetSequence();
    return IsValidSequence(pController, hSequence) && pStudioHdr->IsSequenceLooping(hSequence);
}
inline HSequence SelectWeightedSequence(const CBaseEntity* pEntity, int activity) {
    CSkeletonAnimationController* pController = GetAnimationController(pEntity);
    CStudioHdr* pStudioHdr = ModelPtr(pController);
    if (!pStudioHdr)
        return HSequence(-1);
    return SelectWeightedSequence(pStudioHdr, activity, pController->GetSequence());
}
inline bool IsSequenceFinished(const CBaseEntity* pEntity) { return GetAnimationController(pEntity)->IsSequenceFinished(); }
inline void ResetSequence(CBaseEntity* pEntity, HSequence hSequence) { GetAnimationControllerForUpdate(pEntity)->SetSequence(hSequence, 1); }
inline CBaseViewModel* GetViewModel(const CBasePlayer* pPlayer, int nIndex) {
    return static_cast<CBaseViewModel*>(EntityInstanceFromHandle(g_pEntityList, pPlayer->m_hViewModel[nIndex]));
}

const int ACTIVITY_NOT_AVAILABLE = -1; // public Source SDK ai_activity.h
const int MAX_NULL_MODEL_WARNINGS = 1; // guess: name

// server.dll:0x7c4ab0 (767 B)
void CBaseCombatWeapon::Operator_FrameUpdate(CBaseCombatCharacter* pOperator) {
    StudioFrameAdvance(); // animate

    if (::IsSequenceFinished(this) && SequenceLoops(this)) {
        // animation does loop, which means we're playing subtle idle. Might need to fidget.
        HSequence hSequence = ::SelectWeightedSequence(this, m_Activity);
        if (hSequence.m_Value != ACTIVITY_NOT_AVAILABLE)
            ResetSequence(this, hSequence); // Set to new anim (if it's there)
    }

    if (CBasePlayer* pOwner = ToBasePlayer(pOperator)) {
        if (CBaseViewModel* pViewModel = ::GetViewModel(pOwner, m_nViewModelIndex)) {
            void* pWeaponModel = GetModelPtr();
            void* pViewModelModel = pViewModel->GetModelPtr();
            if (!pViewModelModel || !pWeaponModel) {
                static int s_nWarnings = 0;
                if (s_nWarnings < MAX_NULL_MODEL_WARNINGS) {
                    s_nWarnings++;
                    Warning("CBaseCombatWeapon::Operator_FrameUpdate one or both of the ModelPtrs is NULL w:%s v:%s\n", !pWeaponModel ? "null" : "ok",
                            !pViewModelModel ? "null" : "ok");
                }
            }

            // Animation events are passed back to the weapon's owner/operator, once if both show the same model
            if (pWeaponModel && pViewModelModel && pWeaponModel != pViewModelModel)
                GetAnimationControllerForUpdate(this)->DispatchAnimEvents(m_flAnimTime, reinterpret_cast<C_BaseEntity*>(pOperator));
            GetAnimationControllerForUpdate(pViewModel)->DispatchAnimEvents(pViewModel->m_flAnimTime, reinterpret_cast<C_BaseEntity*>(this));
            return;
        }
    }

    GetAnimationControllerForUpdate(this)->DispatchAnimEvents(m_flAnimTime, reinterpret_cast<C_BaseEntity*>(pOperator));
}
