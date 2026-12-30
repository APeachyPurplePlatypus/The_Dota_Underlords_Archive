// src: RTTI (.?AVCBaseCombatWeapon@@ slot 290 (+0x910) server.dll:0x7c9e80, 1129 B, 3 chunks);
//      public Source SDK game/shared/basecombatweapon_shared.cpp CBaseCombatWeapon::DefaultDeploy;
//      imp:tier0.dll!_V_strncpy.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_combat_weapon.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy

static inline float WeaponSequenceDuration(CBaseAnimating* pAnim) {
    CSkeletonInstance* pSkel = pAnim->m_pGameSceneNode->GetSkeletonInstance();
    ISkeletonAnimationController* pCtrl = pSkel ? pSkel->m_pAnimationController : nullptr;
    return pCtrl->SequenceDuration(pCtrl->GetSequence());
}

// server.dll:0x7c9e80 (1129 B, 3 chunks)
bool CBaseCombatWeapon::DefaultDeploy(const char* szViewModel, const char* szWeaponModel, int iActivity, const char* szAnimExt) {
    if (!HasAnyAmmo() && AllowsAutoSwitchFrom())
        return false;

    CBasePlayer* pOwner = ToBasePlayer(GetOwner());
    if (pOwner) {
        if (!pOwner->IsAlive())
            return false;

        _V_strncpy(pOwner->m_szAnimExtension, szAnimExt, 32);

        SetViewModel();
        SendWeaponAnim(iActivity);

        pOwner->m_flNextAttack = CurTime() + WeaponSequenceDuration(this);
    }

    m_flNextPrimaryAttack = CurTime() + WeaponSequenceDuration(this);
    m_flNextSecondaryAttack = CurTime() + WeaponSequenceDuration(this);

    m_flHudHintMinDisplayTime = 0.0f;
    m_bAltFireHudHintDisplayed = false;
    m_bReloadHudHintDisplayed = false;
    m_flHudHintPollTime = CurTime() + 5.0f;

    SetWeaponVisible(true);

    m_nQueuedAttack = 0;
    m_flTimeAttackQueued = CurTime();

    Entity_SetThink(this, nullptr, TICK_NEVER_THINK, ThinkContextToken(0xd57fa13bu), nullptr);

    return true;
}
