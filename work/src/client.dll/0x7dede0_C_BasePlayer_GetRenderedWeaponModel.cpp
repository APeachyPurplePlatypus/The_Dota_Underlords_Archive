// src: public SDK game/client/c_baseplayer.cpp GetRenderedWeaponModel; vtable client.dll:0xe60fb0 slot 341
#define CLIENT_DLL
#include "include/w193_entity_lookup.h"

static const int OBS_MODE_NONE = 0;   // src: public SDK shareddefs.h
static const int OBS_MODE_IN_EYE = 4; // src: public SDK shareddefs.h

// The body of C_BasePlayer::GetViewModel (client.dll:0x7df5d0), expanded once as in 0x7da880.
static inline C_BaseEntity* GetViewModelOf(C_BasePlayer* pPlayer, int nIndex) {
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
    return pViewModel;
}

// client.dll:0x7dede0 (262 B)
C_BaseAnimating* C_BasePlayer::GetRenderedWeaponModel() {
    // Attach to either their weapon model or their view model.
    if (ShouldDrawLocalPlayer() || !(IsPlayer() && m_bIsLocalPlayer))
        return GetActiveWeapon();
    return static_cast<C_BaseAnimating*>(GetViewModelOf(this, 0));
}
