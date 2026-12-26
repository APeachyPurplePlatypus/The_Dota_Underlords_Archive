// src: public Source SDK game/shared/multiplay_gamerules.cpp CMultiplayRules::SwitchToNextBestWeapon; RTTI CMultiplayRules vtable slot 32.
#define GAME_DLL
#include "source2/server_entities.h"

// server.dll:0x89a0a0 (53 B)
bool CMultiplayRules::SwitchToNextBestWeapon(CBaseCombatCharacter* pPlayer, CBaseCombatWeapon* pCurrentWeapon) {
    CBaseCombatWeapon* pWeapon = GetNextBestWeapon(pPlayer, pCurrentWeapon);

    if (pWeapon != nullptr)
        return pPlayer->Weapon_Switch(pWeapon, 0);

    return false;
}
