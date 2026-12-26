// src: RTTI C_BaseCombatWeapon vtable slot 396 (+0xc60, declared ShouldDrawBase in client_entities.h, client.dll:0x7c1f80),
//      schema C_BaseCombatWeapon m_hOwner (+0x8a0), C_BasePlayer m_bIsLocalPlayer (+0x1418).
// True when the weapon's owner is the local player (owner resolved twice, as a combat character, then as a player).
// Inline entity-handle lookup, client form (b): work/src/client.dll/include/w193_entity_lookup.h.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w193_entity_lookup.h"

// noinline: forceinline, expanded at both call sites in shipped code (client.dll 0x7c1f80; same helper in 0x7c2300)
__forceinline void* WeaponOwnerCombatCharacter(const C_BaseCombatWeapon* pWeapon)
{
    C_BaseEntity* pOwner = GameEntityFromHandle(pWeapon->m_hOwner);
    return pOwner ? pOwner->IsVisiblePointTarget() : nullptr;
}

bool C_BaseCombatWeapon::ShouldDrawBase()
{
    if (!WeaponOwnerCombatCharacter(this))
        return false;
    C_BasePlayer* pPlayer = ToBasePlayer(static_cast<C_BaseEntity*>(WeaponOwnerCombatCharacter(this)));
    if (!pPlayer)
        return false;
    return pPlayer->m_bIsLocalPlayer;
}
