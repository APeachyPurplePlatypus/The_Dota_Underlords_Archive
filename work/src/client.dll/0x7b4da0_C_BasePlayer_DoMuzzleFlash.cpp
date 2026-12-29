// src: RTTI (.?AVC_BasePlayer@@); public Source SDK game/client/c_baseplayer.cpp C_BasePlayer::DoMuzzleFlash
// client.dll:0x7b4da0 (340 B, slot 251 +0x7d8)
#define CLIENT_DLL
#include <stddef.h>
#include <stdint.h>

#include "include/w193_entity_lookup.h"
#include "source2/tier1/convar.h"

static const int OBS_MODE_NONE = 0;   // src: public SDK shareddefs.h
static const int OBS_MODE_IN_EYE = 4; // src: public SDK shareddefs.h
static const int MAX_VIEWMODELS = 2;  // src: schema m_hViewModel[2] at +0xf30

extern ConVar muzzleflash_light; // src: public SDK c_baseplayer.cpp (m_pParent @ client.dll:0x1163d38)

static inline C_BaseEntity* GetViewModelInline(C_BasePlayer* pSelf, int nIndex) {
    const CBaseHandle* pViewModels = reinterpret_cast<const CBaseHandle*>(&pSelf->m_hViewModel);
    C_BaseEntity* pViewModel = EntityFromHandle(pViewModels[nIndex]);
    if (pSelf->GetObserverMode() == OBS_MODE_IN_EYE) {
        C_BaseEntity* pTarget = pSelf->GetObserverTarget();
        if (pTarget && pTarget->IsPlayer()) {
            C_BasePlayer* pObsPlayer = static_cast<C_BasePlayer*>(pTarget);
            if (pObsPlayer != pSelf && pObsPlayer->GetObserverMode() == OBS_MODE_NONE) {
                pViewModel = pObsPlayer->GetViewModel(nIndex);
            }
        }
    }
    return pViewModel;
}

static inline void DoCharacterMuzzleFlashInline(C_BaseCombatCharacter* pSelf) {
    if (!muzzleflash_light.GetBool()) {
        return;
    }
    C_BaseAnimating* pWeapon = pSelf->GetActiveWeapon();
    if (pWeapon) {
        pWeapon->DoMuzzleFlash();
        return;
    }
    uint8_t nNext = (pSelf->m_nMuzzleFlashParity + 1) & 3;
    if (pSelf->m_nMuzzleFlashParity != nNext) {
        pSelf->m_nMuzzleFlashParity = nNext;
    }
}

// client.dll:0x7b4da0 (340 B)
void C_BasePlayer::DoMuzzleFlash() {
    if (!muzzleflash_light.GetBool()) {
        return;
    }
    for (int i = 0; i < MAX_VIEWMODELS; ++i) {
        C_BaseEntity* pViewModel = GetViewModelInline(this, i);
        if (pViewModel) {
            static_cast<C_BaseAnimating*>(pViewModel)->DoMuzzleFlash();
        }
    }
    DoCharacterMuzzleFlashInline(this);
}
