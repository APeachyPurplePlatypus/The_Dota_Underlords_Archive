// src: RTTI C_BaseCombatWeapon vtable slot 288 (+0x900, declared HasPrimaryAmmo in client_entities.h, client.dll:0x7a9c90),
//      schema C_BaseCombatWeapon m_hOwner (+0x8a0), m_iPrimaryAmmoType (+0x8cc), m_iClip1 (+0x8d4),
//      m_iPrimaryAmmoCount (+0x904), C_BaseCombatCharacter m_iAmmo (+0xa5c), RTTI CAmmoDef (table client.dll:0x10b23f0).
// Source game/shared/basecombatweapon_shared.cpp HasPrimaryAmmo with C_BaseCombatCharacter::GetAmmoCount and
// CAmmoDef::MaxCarry expanded inline.
// Inline entity-handle lookup, client form (b): work/src/client.dll/include/w193_entity_lookup.h.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w193_entity_lookup.h"
#include "../../include/source2/ammo_def.h"

// C_BaseCombatCharacter::GetAmmoCount (Source c_basecombatcharacter.cpp). The frozen client_entities.h declares neither
// the method nor the real type of m_iAmmo (schema int32 array, kept there as the 132-byte schema span uint8_t[132]), so
// the accessor is a free inline helper that reads the array as its schema type.
inline int GetAmmoCount(const C_BaseCombatCharacter* pCharacter, int iAmmoIndex)
{
    if (iAmmoIndex == -1)
        return 0;

    // Infinite ammo?
    if (GetAmmoDef()->MaxCarry(iAmmoIndex) == INFINITE_AMMO)
        return 999;

    return pCharacter->m_iAmmo[iAmmoIndex];
}

// The weapon owner as a combat character: C_BaseEntity slot 154 (+0x4d0, declared IsVisiblePointTarget in
// client_entities.h) on the owner entity, null when the handle no longer resolves.
// noinline: forceinline, the same owner lookup is expanded inline in shipped code (client.dll 0x7a9c90, 0x7c1f80, 0x7c2300)
__forceinline C_BaseCombatCharacter* WeaponOwner(const C_BaseCombatWeapon* pWeapon)
{
    C_BaseEntity* pOwner = GameEntityFromHandle(pWeapon->m_hOwner);
    return pOwner ? static_cast<C_BaseCombatCharacter*>(pOwner->IsVisiblePointTarget()) : nullptr;
}

bool C_BaseCombatWeapon::HasPrimaryAmmo()
{
    // If I use a clip, and have some ammo in it, then I have ammo
    if (UsesClipsForAmmo1())
    {
        if (m_iClip1 > 0)
            return true;
    }

    // Otherwise, I have ammo if I have some in my ammo counts
    C_BaseCombatCharacter* pOwner = WeaponOwner(this);
    if (pOwner)
    {
        if (GetAmmoCount(pOwner, m_iPrimaryAmmoType) > 0)
            return true;
    }
    else
    {
        // No owner, so return how much primary ammo I have along with me
        if (m_iPrimaryAmmoCount > 0)
            return true;
    }

    return false;
}
