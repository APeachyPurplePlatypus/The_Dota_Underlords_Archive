#include "source2/client_entities.h"

// src: guess - slot 269 gates the ammo check on a weapon selection predicate.
// Slot 271 (client.dll 0x7a8860) checks ammo types and returns true for ammo-free weapons.
bool C_BaseCombatWeapon::CanBeSelected()
{
    if (!VisibleInWeaponSelection())
        return false;

    return HasAmmo();
}
