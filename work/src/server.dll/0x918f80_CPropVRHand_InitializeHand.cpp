// src: RTTI (.?AVCPropVRHand@@ in server.dll, vtable 0xf6e3c8 slot 276);
//      schema (m_nHandID, m_hHMDAvatar, m_bInitialized, m_bIsInView, m_bCanPerformUse,
//              m_bAttachedToTrackedBody, m_bWaitingToAttach, m_LiteralHandType, m_InteractionMgr.m_hPlayer).
// Reconstructed CPropVRHand::InitializeHand (server.dll:0x918f80, 921 B).
#define GAME_DLL
#include "source2/server_prop_vr_hand.h"
#include "source2/server_prop_hmd_avatar.h"
#include "source2/server_entity_attributes.h"
#include "source2/studio_animation.h"

static const uint32_t VR_HAND_PLAYER_OWNER_ATTR_KEY = 0x11859d24u; // src: server.dll:0x919259; guess: name

inline CSkeletonAnimationController* GetHandAnimController(const CBaseAnimating* pEntity) {
    CSkeletonInstance* pSkeleton = pEntity->m_pGameSceneNode->GetSkeletonInstance();
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}

inline CSkeletonAnimationController* GetHandAnimControllerForUpdate(const CBaseAnimating* pEntity) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}

inline CStudioHdr* GetHandModelPtr(const CSkeletonAnimationController* pController) {
    CStudioHdr** hModel = reinterpret_cast<CStudioHdr**>(pController->m_pSkeletonInstance->m_modelState.m_hModel);
    return hModel ? *hModel : nullptr;
}

inline HSequence SelectHandWeightedSequence(const CBaseAnimating* pEntity, int activity) {
    CSkeletonAnimationController* pController = GetHandAnimController(pEntity);
    CStudioHdr* pStudioHdr = GetHandModelPtr(pController);
    if (!pStudioHdr) {
        return HSequence(-1);
    }
    return SelectWeightedSequence(pStudioHdr, activity, pController->GetSequence());
}

inline void SetHandSequence(const CBaseAnimating* pEntity, HSequence hSequence, int nFlags = 0) {
    GetHandAnimControllerForUpdate(pEntity)->SetSequence(hSequence, nFlags);
}

// server.dll:0x918f80 (921 B)
void CPropVRHand::InitializeHand(int32_t nHandID, CPropHMDAvatar* pAvatar) {
    m_nHandID = nHandID;
    m_hHMDAvatar = pAvatar;
    m_bInitialized = true;
    m_bIsInView = false;
    m_bCanPerformUse = true;
    m_bAttachedToTrackedBody = false;
    m_bWaitingToAttach = false;
    int32_t nLiteralHandType;
    switch (nHandID) {
    case 0:
        nLiteralHandType = 1;
        break;
    case 1:
        nLiteralHandType = 0;
        break;
    default:
        nLiteralHandType = -1;
        break;
    }
    m_LiteralHandType = nLiteralHandType;
    SetHandlePartsFromEntity(m_InteractionMgr.m_hPlayer, GetPlayerOwner());
    CBaseHandle hPlayer;
    SetHandlePartsFromEntity(hPlayer, GetPlayerOwner());
    EntityAttributes(m_pEntity)->m_List.SetAttribute(VR_HAND_PLAYER_OWNER_ATTR_KEY, hPlayer.m_Index, nullptr);
    if (GetModelPtr()) {
        HSequence hSequence = SelectHandWeightedSequence(this, 1);
        SetHandSequence(this, hSequence);
    }
}
