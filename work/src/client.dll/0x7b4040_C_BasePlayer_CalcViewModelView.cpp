// src: public SDK game/client/c_baseplayer.cpp C_BasePlayer::CalcViewModelView; RTTI .?AVC_BasePlayer@@, vtable
//      client.dll:0xe60fb0 slot 304
#define CLIENT_DLL
#include "include/w193_entity_lookup.h"

static const int OBS_MODE_NONE = 0;     // src: public SDK shareddefs.h
static const int OBS_MODE_IN_EYE = 4;   // src: public SDK shareddefs.h
static const int MAX_VIEWMODELS = 2;    // src: public SDK shareddefs.h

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

// client.dll:0x7b4040 (278 B)
void C_BasePlayer::CalcViewModelView(const Vector& eyeOrigin, const QAngle& eyeAngles) {
    for (int i = 0; i < MAX_VIEWMODELS; i++) {
        C_BaseViewModel* pViewModel = GetViewModelOf(this, i);
        if (pViewModel)
            pViewModel->CalcViewModelView(this, eyeOrigin, eyeAngles);
    }
}
