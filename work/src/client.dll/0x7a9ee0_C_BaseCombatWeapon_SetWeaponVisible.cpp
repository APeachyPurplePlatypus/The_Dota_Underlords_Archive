// src: public SDK game/shared/basecombatweapon_shared.cpp and game/client/c_basecombatweapon.cpp; RTTI .?AVC_BaseCombatWeapon@@,
//      vtable client.dll:0xe66738 slot 296
#define CLIENT_DLL
#include "include/w193_entity_lookup.h"

static const int OBS_MODE_NONE = 0;   // src: public SDK shareddefs.h
static const int OBS_MODE_IN_EYE = 4; // src: public SDK shareddefs.h
enum { EF_NOSHADOW = 0x10, EF_NODRAW = 0x20 }; // src: public SDK const.h

static inline C_BaseEntity* GetOwnerEntityOf(const C_BaseCombatWeapon* pWeapon) {
    return GameEntityFromHandle(pWeapon->m_hOwner);
}

// The combat character of the owner (slot 154), then the player.
static inline C_BasePlayer* GetPlayerOwner(const C_BaseCombatWeapon* pWeapon) {
    C_BaseEntity* pEntity = GetOwnerEntityOf(pWeapon);
    C_BaseEntity* pOwner = pEntity ? static_cast<C_BaseEntity*>(pEntity->IsVisiblePointTarget()) : nullptr;
    if (!pOwner || !pOwner->IsPlayer())
        return nullptr;
    return static_cast<C_BasePlayer*>(pOwner);
}

// The body of C_BasePlayer::GetViewModel (client.dll:0x7df5d0), expanded once as in 0x7da880.
static inline C_BaseViewModel* GetViewModelOf(C_BasePlayer* pPlayer, int nIndex) {
    const CBaseHandle* pViewModels = reinterpret_cast<const CBaseHandle*>(&pPlayer->m_hViewModel);
    C_BaseEntity* pViewModel = EntityFromHandle(pViewModels[nIndex]);
    if (pPlayer->GetObserverMode() == OBS_MODE_IN_EYE) {
        C_BaseEntity* pTarget = pPlayer->GetObserverTarget();
        if (pTarget && pTarget->IsPlayer()) {
            C_BasePlayer* pObserved = static_cast<C_BasePlayer*>(pTarget);
            if (pObserved != pPlayer && pObserved->GetObserverMode() == OBS_MODE_NONE)
                pViewModel = pObserved->GetViewModel(nIndex);
        }
    }
    return static_cast<C_BaseViewModel*>(pViewModel);
}

// client.dll:0x7a9ee0 (399 B)
void C_BaseCombatWeapon::SetWeaponVisible(bool bVisible) {
    C_BasePlayer* pOwner = GetPlayerOwner(this);
    if (pOwner)
        GetViewModelOf(pOwner, m_nViewModelIndex);
    if (bVisible)
        RemoveEffects(EF_NODRAW);
    else
        AddEffects(EF_NODRAW);
}
