// src: RTTI .?AVCBasePlayer@@ slot 329; Source SDK game/server/basecombatcharacter.cpp Weapon_CanSwitchTo.
#include "source2/server_entity_handle_lookup.h"
#include "source2/ammo_def.h"

// src: public Source SDK basecombatcharacter.cpp GetAmmoCount
inline int AmmoCount(const CBaseCombatCharacter* pCharacter, int nAmmoIndex) {
    if (nAmmoIndex == -1)
        return 0;
    if (GetAmmoDef()->MaxCarry(nAmmoIndex) == INFINITE_AMMO)
        return 999;
    return pCharacter->m_iAmmo[nAmmoIndex];
}

// src: public Source SDK util.h ToBasePlayer
inline CBasePlayer* ToBasePlayer(CBaseEntity* pEntity) {
    if (!pEntity || !pEntity->IsPlayer())
        return nullptr;
    return static_cast<CBasePlayer*>(pEntity);
}

// src: public Source SDK player.cpp UsingStandardWeaponsInVehicle
inline bool UsingStandardWeaponsInVehicle(CBasePlayer* pPlayer) {
    IPlayerVehicle* pVehicle = pPlayer->GetVehicle();
    if (!pVehicle)
        return true;
    int nRole = pVehicle->GetPassengerRole(pPlayer);
    return pVehicle->IsPassengerUsingStandardWeapons(nRole);
}

// server.dll:0x7c31f0 (397 B)
bool CBaseCombatCharacter::Weapon_CanSwitchTo(CBaseCombatWeapon* pWeapon) {
    CBasePlayer* pPlayer = ToBasePlayer(this);
    if (pPlayer) {
        if (pPlayer->GetVehicle() && !UsingStandardWeaponsInVehicle(pPlayer))
            return false;
    }

    if (!pWeapon->HasAnyAmmo() && !AmmoCount(this, pWeapon->m_iPrimaryAmmoType))
        return false;

    if (!pWeapon->CanDeploy())
        return false;

    CBaseCombatWeapon* pActiveWeapon = GetActiveWeapon();
    if (pActiveWeapon) {
        if (!pActiveWeapon->CanHolster())
            return false;
    }

    return true;
}
