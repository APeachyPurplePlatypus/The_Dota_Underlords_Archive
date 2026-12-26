// src: RTTI .?AVCBaseCombatCharacter@@ slot 371; Source SDK game/server/basecombatcharacter.cpp
//      CBaseCombatCharacter::DoMuzzleFlash and baseanimating.cpp CBaseAnimating::DoMuzzleFlash.
#include "source2/server_entities.h"
#include "source2/server_entity_handle_lookup.h"

extern ConVar muzzle_flash_enable; // src: server.dll:0x127ffe0

// A 2-bit counter; every change makes the clients draw one flash. guess: name
inline void AdvanceMuzzleFlashParity(CBaseAnimating* pAnimating) {
    pAnimating->m_nMuzzleFlashParity = (pAnimating->m_nMuzzleFlashParity + 1) & 3;
}

// server.dll:0x7c1c00 (282 B)
void CBaseCombatCharacter::DoMuzzleFlash() {
    if (!muzzle_flash_enable.GetInt())
        return;
    // Our weapon takes our muzzle flash command
    CBaseEntity* pWeapon = EntitySystemInstance(EntitySystemHandle(m_hActiveWeapon));
    if (pWeapon)
        AdvanceMuzzleFlashParity(static_cast<CBaseCombatWeapon*>(pWeapon));
    else
        AdvanceMuzzleFlashParity(this);
}
