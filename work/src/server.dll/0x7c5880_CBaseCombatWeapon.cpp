// src: RTTI (`??_7CBaseCombatWeapon@@6B@`); schema (`work/schemas/server.dll.json`:
//      `CBaseEntity::m_pGameSceneNode` @ +0x1a0, `CBaseEntity::m_spawnflags` @ +0x254,
//      `CBaseModelEntity::m_Collision` @ +0x4a8, `CSkeletonInstance::m_pAnimationController` @ +0x3c0,
//      `CBaseCombatWeapon::m_iPrimaryAmmoType` @ +0x7d4, `m_iSecondaryAmmoType` @ +0x7d8,
//      `m_flTimeWeaponIdle` @ +0x7e8, `m_Activity` @ +0x808, `m_hIdealSequence` @ +0x828,
//      `m_IdealActivity` @ +0x82c, `m_OnPlayerUse` @ +0x868).
// Area: game | Canonical recipe: 14.29.30037 --profile valve (0 extra flags, 0 /d2).
// Reconstructed Source 2 CBaseCombatWeapon translation unit (basecombatweapon.cpp).

#include "../../include/source2/server_entities.h"
#include "../../include/source2/vstdlib_random.h"

struct CWeaponHelpers {
    static void FallThinkCallback(); // server.dll:0x7e6668
};

// server.dll:0x7c5300 (213 B)
void CBaseCombatWeapon::FallInit() {
    SetModel(GetWorldModel());
    VPhysicsDestroyObject();
    int nSolid = (static_cast<uint8_t>(m_spawnflags) & 1u) * 2 + 1;
    CollisionProp_SetSolidParams(&m_Collision, nSolid, 0xe, 0);
    SetPickupTouch();
    SetThink(&CWeaponHelpers::FallThinkCallback, 0.0f, nullptr, nullptr);
    SetNextThink((!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + 0.1f, nullptr);
}

// server.dll:0x7c57a0 (211 B)
void CBaseCombatWeapon::Use(CBaseEntity* pActivator, CBaseEntity* pCaller) {
    if (!pActivator || !pActivator->IsPlayer()) {
        return;
    }
    CBasePlayer* pPlayer = static_cast<CBasePlayer*>(pActivator);
    {
        m_OnPlayerUse.FireOutput(pPlayer, pCaller);
    }
    if (pPlayer->BumpWeapon(this)) {
        OnPickedUp(pPlayer);
        return;
    }
    pPlayer->PickupObject(this, true, nullptr);
}

// server.dll:0x7c7700 (84 B)
bool CBaseCombatWeapon::HasWeaponIdleTimeElapsed() {
    float flCurTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
    return flCurTime > m_flTimeWeaponIdle;
}

// server.dll:0x7c9610 (70 B)
bool CBaseCombatWeapon::HasAnyAmmo() {
    if (m_iPrimaryAmmoType < 0 && m_iSecondaryAmmoType < 0) {
        return true;
    }
    if (HasPrimaryAmmo()) {
        return true;
    }
    if (HasSecondaryAmmo()) {
        return true;
    }
    return false;
}

// server.dll:0x7ca2f0 (135 B)
bool CBaseCombatWeapon::Deploy() {
    return DefaultDeploy(GetViewModel(0), GetWorldModel(), GetDrawActivity(), GetAnimPrefix());
}

// server.dll:0x7ca870 (124 B)
void CBaseCombatWeapon::ItemPreFrame() {
    if (m_Activity != 2) {
        return;
    }
    if (m_IdealActivity == 2) {
        CSkeletonInstance* pSkel = m_pGameSceneNode->GetSkeletonInstance();
        ISkeletonAnimationController* pCtrl = pSkel ? pSkel->m_pAnimationController : nullptr;
        HSequence hSequence = pCtrl->GetSequence();
        if (m_hIdealSequence == hSequence.m_Value) {
            return;
        }
    }
    if (IsWeaponIdle()) {
        SendWeaponAnim(m_IdealActivity);
    }
}

// server.dll:0x7cda70 (119 B)
int CBaseCombatWeapon::ActivityOverride(int nBaseAct, bool* pRequired) {
    acttable_t* pTable = ActivityList();
    int nCount = ActivityListCount();
    for (int i = 0; i < nCount; ++i, ++pTable) {
        if (nBaseAct == pTable->baseAct) {
            if (pRequired) {
                *pRequired = pTable->required;
            }
            return pTable->weaponAct;
        }
    }
    return nBaseAct;
}

// server.dll:0x7e66c0 (85 B)
int CBaseCombatWeapon::GetRandomBurst() {
    return random->RandomInt(GetMinBurst(), GetMaxBurst());
}
