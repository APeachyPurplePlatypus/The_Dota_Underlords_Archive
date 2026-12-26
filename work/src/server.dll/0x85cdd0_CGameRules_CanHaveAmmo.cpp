// src: RTTI CGameRules slot 102, server.dll:0x85cdd0.
// src: guess - Source SDK CanHaveAmmo name overload delegates to slot 103.
#include "source2/server_entities.h"
#include "source2/ammo_def.h"

bool CGameRules::CanHaveAmmo(CBaseCombatCharacter* pPlayer, const char* pszAmmoName) {
    return CanHaveAmmo(pPlayer, GetAmmoDef()->Index(pszAmmoName));
}
