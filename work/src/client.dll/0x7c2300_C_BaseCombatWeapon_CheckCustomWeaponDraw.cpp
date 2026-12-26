// src: RTTI C_BaseCombatWeapon (method declared CheckCustomWeaponDraw in client_entities.h, client.dll:0x7c2300),
//      schema C_BaseCombatWeapon m_hOwner (+0x8a0).
// True while the local player spectates the weapon's owner in first person (observer mode 4 = in-eye and the
// observer target is the owner); the shape of Source's C_BaseCombatWeapon::IsFirstPersonSpectated.
// Inline entity-handle lookup, client form (b), twice: work/src/client.dll/include/w193_entity_lookup.h.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w193_entity_lookup.h"

extern C_BasePlayer* g_pLocalPlayer; // src: client.dll:0x11622d8 (as in client_base_entity_ops.h)

enum { OBS_MODE_NONE = 0, OBS_MODE_IN_EYE = 4 };

// The weapon owner as a combat character: C_BaseEntity slot 154 (+0x4d0, declared IsVisiblePointTarget in
// client_entities.h) on the owner entity, null when the handle no longer resolves.
// noinline: forceinline, expanded at both call sites in shipped code (client.dll 0x7c2300)
__forceinline void* WeaponOwnerCombatCharacter(const C_BaseCombatWeapon* pWeapon)
{
    C_BaseEntity* pOwner = GameEntityFromHandle(pWeapon->m_hOwner);
    return pOwner ? pOwner->IsVisiblePointTarget() : nullptr;
}

bool C_BaseCombatWeapon::CheckCustomWeaponDraw()
{
    C_BasePlayer* pLocalPlayer = g_pLocalPlayer;
    if (pLocalPlayer && pLocalPlayer->GetObserverMode() != OBS_MODE_NONE && WeaponOwnerCombatCharacter(this))
    {
        if (pLocalPlayer->GetObserverMode() == OBS_MODE_IN_EYE && pLocalPlayer->GetObserverTarget() == WeaponOwnerCombatCharacter(this))
            return true;
    }
    return false;
}
