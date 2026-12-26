#pragma once
// CDAC_Modifier hook helpers on the w184 entity-handle lookups (ToDACNPC as two early returns: cmovne where the unit
// is used as a value, a branch to the failure path where the caller null-tests it). Same names as
// w189_dac_modifier_calls.h, so a translation unit includes one or the other. Callee declarations: w189_dac_modifier_decls.h.

#include "w184_dac_entity_lookup.h"
#include "w189_dac_modifier_decls.h"

// The ability of a modifier (CDAC_Modifier::m_hAbility, +0x5c) as CDAC_Ability.
// forceinline: expanded at every call site in shipped code (server.dll 0x0e35f0), like the lookups it uses.
__forceinline CDAC_Ability* GetModifierAbility(const CDAC_Modifier* pModifier)
{
    CBaseEntity* pEntity = EntityFromHandle(reinterpret_cast<const CBaseHandle&>(pModifier->m_hAbility));
    if (!pEntity)
        return nullptr;
    return dynamic_cast<CDAC_Ability*>(pEntity);
}
