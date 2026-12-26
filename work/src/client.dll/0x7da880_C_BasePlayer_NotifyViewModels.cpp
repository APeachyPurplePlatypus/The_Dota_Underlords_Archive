// src: RTTI .?AVC_BasePlayer@@; schema C_BasePlayer (m_hViewModel +0xf30, count 2); client.dll:0x7da880 (253 B)
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include
#define CLIENT_DLL
#include "include/w193_entity_lookup.h"

static const int OBS_MODE_NONE = 0;   // src: public SDK shareddefs.h
static const int OBS_MODE_IN_EYE = 4; // src: public SDK shareddefs.h
static const int MAX_VIEWMODELS = 2;  // src: schema m_hViewModel[2] at +0xf30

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

// guess: name - notifies each active view model (slot 81) on a player state or shadow change
// client.dll:0x7da880 (253 B)
void C_BasePlayer::NotifyViewModels() {
    for (int i = 0; i < MAX_VIEWMODELS; ++i) {
        C_BaseEntity* pViewModel = GetViewModelInline(this, i);
        if (pViewModel) {
            pViewModel->OnShadowEffectChanged();
        }
    }
}
