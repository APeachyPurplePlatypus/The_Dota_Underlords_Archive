// src: public SDK game/shared/basecombatweapon_shared.cpp and game/client/c_basecombatweapon.cpp; RTTI .?AVC_BaseCombatWeapon@@,
//      vtable client.dll:0xe66738 slot 297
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

// The dormant bit of the entity identity (public SDK IsDormant). guess: name of the bit
static inline bool IsDormant(const C_BaseEntity* pEntity) {
    return (pEntity->m_pEntity->m_flags & 0x80) != 0;
}

// client.dll:0x7aa070 (434 B)
bool C_BaseCombatWeapon::IsWeaponVisible() {
    C_BasePlayer* pOwner = GetPlayerOwner(this);
    if (pOwner) {
        C_BaseViewModel* pViewModel = GetViewModelOf(pOwner, m_nViewModelIndex);
        if (pViewModel && !IsDormant(pViewModel) && !pViewModel->IsEffectActive(EF_NODRAW))
            return true;
    }
    return false;
}
