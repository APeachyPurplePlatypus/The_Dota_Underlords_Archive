// src: RTTI .?AVC_BasePlayer@@ vtable client.dll:0xe60fb0 slot 288; schema m_hActiveWeapon, m_bIsLocalPlayer
// C_BasePlayer: the weapon the local player looks at, i.e. the observed player's in in-eye observer mode.
// Recipe: game area, 14.29 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#define CLIENT_DLL
#include "include/w193_entity_lookup.h"

static const int OBS_MODE_IN_EYE = 4; // src: public SDK shareddefs.h

// client.dll:0x7df6c0 (235 B)
C_BaseCombatWeapon* C_BasePlayer::GetActiveWeaponForSelection() {
    C_BasePlayer* pPlayer = this;
    if (pPlayer && pPlayer->IsPlayer() && pPlayer->m_bIsLocalPlayer && pPlayer->GetObserverMode() == OBS_MODE_IN_EYE) {
        C_BaseEntity* pTarget = pPlayer->GetObserverTarget();
        if (pTarget && pTarget->IsPlayer())
            pPlayer = ToBasePlayer(pTarget);
    }
    return static_cast<C_BaseCombatWeapon*>(GameEntityFromHandle(pPlayer->m_hActiveWeapon));
}
