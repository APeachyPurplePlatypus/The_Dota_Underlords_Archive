// src: public Source SDK game/shared/multiplay_gamerules.cpp CMultiplayRules::FShouldSwitchWeapon; RTTI .?AVCMultiplayRules@@ slot 58.
#include "source2/server_entity_handle_lookup.h"

// server.dll:0x899cf0 (470 B)
bool CMultiplayRules::FShouldSwitchWeapon(CBaseCombatCharacter* pPlayer, CBaseCombatWeapon* pWeapon) {
    if (!pPlayer->Weapon_CanSwitchTo(pWeapon)) {
        // Can't switch weapons for some reason.
        return false;
    }

    if (!pPlayer->GetActiveWeapon()) {
        // Player doesn't have an active item, might as well switch.
        return true;
    }

    if (!pWeapon->AllowsAutoSwitchTo()) {
        // The given weapon should not be auto switched to from another weapon.
        return false;
    }

    if (!pPlayer->GetActiveWeapon()->AllowsAutoSwitchFrom()) {
        // The active weapon does not allow autoswitching away from it.
        return false;
    }

    int nActiveWeight = pPlayer->GetActiveWeapon()->GetWeight();
    if (pWeapon->GetWeight() > nActiveWeight) {
        return true;
    }

    return false;
}
