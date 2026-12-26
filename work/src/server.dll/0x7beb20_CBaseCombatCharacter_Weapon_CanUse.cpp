// src: public Source SDK game/server/basecombatcharacter.cpp CBaseCombatCharacter::Weapon_CanUse.
#include "source2/server_entities.h"
#include "source2/studio_animation.h"

enum { ACTIVITY_NOT_AVAILABLE = -1 };

inline ISkeletonAnimationController* AnimationController(CBaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = pEntity->m_pGameSceneNode->GetSkeletonInstance();
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}

inline CStudioHdr* ModelPtr(ISkeletonAnimationController* pController) {
    CStudioHdr** hModel = static_cast<CStudioHdr**>(pController->m_pSkeletonInstance->m_modelState.m_hModel);
    return hModel ? *hModel : nullptr;
}

// guess: the helper; public Source SDK CBaseAnimating::SelectWeightedSequence( Activity )
inline HSequence SelectWeightedSequence(ISkeletonAnimationController* pController, int nActivity) {
    CStudioHdr* pStudioHdr = ModelPtr(pController);
    if (!pStudioHdr)
        return HSequence(ACTIVITY_NOT_AVAILABLE);
    return SelectWeightedSequence(pStudioHdr, nActivity, pController->GetSequence());
}

// server.dll:0x7beb20 (232 B)
bool CBaseCombatCharacter::Weapon_CanUse(CBaseCombatWeapon* pWeapon) {
    acttable_t* pTable = pWeapon->ActivityList();
    int actCount = pWeapon->ActivityListCount();

    if (actCount < 1)
        return false;

    for (int i = 0; i < actCount; i++, pTable++) {
        if (pTable->required) {
            // The NPC might translate the weapon activity into another activity
            int translatedActivity = NPC_TranslateActivity(pTable->weaponAct);

            if (SelectWeightedSequence(AnimationController(this), translatedActivity).m_Value == ACTIVITY_NOT_AVAILABLE)
                return false;
        }
    }

    return true;
}
