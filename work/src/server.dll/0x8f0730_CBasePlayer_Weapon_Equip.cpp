// src: public Source SDK game/server/player.cpp CBasePlayer::Weapon_Equip.
#include "source2/server_entities.h"

// server.dll:0x8f0730 (76 B)
void CBasePlayer::Weapon_Equip(CBaseCombatWeapon* pWeapon) {
    CBaseCombatCharacter::Weapon_Equip(pWeapon);

    if (g_pGameRules->FShouldSwitchWeapon(this, pWeapon)) {
        Weapon_Switch(pWeapon, 0);
    }
}
