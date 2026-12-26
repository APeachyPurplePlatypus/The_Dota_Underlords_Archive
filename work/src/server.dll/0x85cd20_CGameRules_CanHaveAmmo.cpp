// src: RTTI CGameRules, CMultiplayRules and CDACGameRules share slot 103
// (server.dll:0x85cd20). CBaseCombatCharacter::m_iAmmo starts at +0x8bc.
#include "source2/server_entities.h"
#include "source2/ammo_def.h"

bool CGameRules::CanHaveAmmo(CBaseCombatCharacter* pPlayer, int nAmmoIndex) {
    if (nAmmoIndex > -1) {
        int maxCarry = GetAmmoDef()->MaxCarry(nAmmoIndex, pPlayer);
        int count = GetAmmoDef()->MaxCarry(nAmmoIndex) == INFINITE_AMMO
                        ? 999 : pPlayer->m_iAmmo[nAmmoIndex];
        if (count < maxCarry)
            return true;
    }
    return false;
}
