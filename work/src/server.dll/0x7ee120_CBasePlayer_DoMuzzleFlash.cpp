// src: RTTI .?AVCBasePlayer@@ slot 371; Source SDK game/server/player.cpp CBasePlayer::DoMuzzleFlash.
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_viewmodel.h"

extern ConVar muzzle_flash_enable; // src: server.dll:0x127ffe0

enum { MAX_VIEWMODELS = 2 }; // public Source SDK shareddefs.h

inline CBaseViewModel* PlayerViewModel(const CBasePlayer* pPlayer, int nIndex) {
    return static_cast<CBaseViewModel*>(EntityInstanceFromHandle(g_pEntityList, pPlayer->m_hViewModel[nIndex]));
}

// A 2-bit counter; every change makes the clients draw one flash. guess: name
inline void AdvanceMuzzleFlashParity(CBaseAnimating* pAnimating) {
    pAnimating->m_nMuzzleFlashParity = (pAnimating->m_nMuzzleFlashParity + 1) & 3;
}

// src: Source SDK basecombatcharacter.cpp CBaseCombatCharacter::DoMuzzleFlash (server.dll:0x7c1c00), expanded in the player's override
inline void CharacterDoMuzzleFlash(CBaseCombatCharacter* pCharacter) {
    if (!muzzle_flash_enable.GetInt())
        return;
    CBaseEntity* pWeapon = EntitySystemInstance(EntitySystemHandle(pCharacter->m_hActiveWeapon));
    if (pWeapon)
        AdvanceMuzzleFlashParity(static_cast<CBaseCombatWeapon*>(pWeapon));
    else
        AdvanceMuzzleFlashParity(pCharacter);
}

// server.dll:0x7ee120 (457 B)
void CBasePlayer::DoMuzzleFlash() {
    if (!muzzle_flash_enable.GetInt())
        return;

    for (int i = 0; i < MAX_VIEWMODELS; i++) {
        CBaseViewModel* pViewModel = PlayerViewModel(this, i);
        if (pViewModel)
            AdvanceMuzzleFlashParity(pViewModel);
    }

    CharacterDoMuzzleFlash(this);
}
