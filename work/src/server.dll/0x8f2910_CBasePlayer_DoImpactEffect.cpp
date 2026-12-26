// src: RTTI .?AVCBasePlayer@@ slot 137; public Source SDK game/server/player.cpp CBasePlayer::DoImpactEffect.
#include "../../include/source2/server_entity_handle_lookup.h"

// server.dll:0x8f2910 (217 B); the base is server.dll:0x3ab010. guess: names of the last two parameters
void CBasePlayer::DoImpactEffect(const CGameTrace& tr, int nDamageType, const CTakeDamageInfo* pInfo, bool bUnk) {
    CBaseCombatWeapon* pWeapon = GetActiveWeapon();
    if (pWeapon)
        pWeapon->DoImpactEffect(tr, nDamageType, pInfo, bUnk);
    else
        CBaseEntity::DoImpactEffect(tr, nDamageType, pInfo, bUnk);
}
