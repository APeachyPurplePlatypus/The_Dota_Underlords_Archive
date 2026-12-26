// src: public SDK game/server/player.cpp CBasePlayer::Weapon_Switch; RTTI .?AVC_BasePlayer@@, vtable client.dll:0xe60fb0
//      slot 286; server twin server.dll:0x7ebfe0
#define CLIENT_DLL
#include "include/w193_entity_lookup.h"

static const int OBS_MODE_NONE = 0;     // src: public SDK shareddefs.h
static const int OBS_MODE_IN_EYE = 4;   // src: public SDK shareddefs.h
enum { EF_NODRAW = 0x020 };             // src: public SDK const.h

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

// The body of the public SDK CBasePlayer::ResetAutoaim on the client.
static inline void ResetAutoaim(C_BasePlayer* pPlayer) {
    if (pPlayer->m_fOnTarget)
        pPlayer->m_fOnTarget = false;
}

// client.dll:0x7b29f0 (352 B)
bool C_BasePlayer::Weapon_Switch(C_BaseCombatWeapon* pWeapon, int nViewModelIndex) {
    C_BaseCombatWeapon* pLastWeapon = GetActiveWeapon();

    if (C_BaseCombatCharacter::Weapon_Switch(pWeapon, nViewModelIndex)) {
        if (pLastWeapon && Weapon_ShouldSetLast(pLastWeapon, GetActiveWeapon()))
            Weapon_SetLast(pLastWeapon->GetLastWeapon());

        C_BaseViewModel* pViewModel = GetViewModelOf(this, nViewModelIndex);
        if (pViewModel)
            pViewModel->RemoveEffects(EF_NODRAW);
        ResetAutoaim(this);
        return true;
    }
    return false;
}
