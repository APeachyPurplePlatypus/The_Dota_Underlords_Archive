#pragma once
// Handle lookup of a modifier's units for functions that use the same handle twice in one expression, such as
// `GetParentUnit(this)->AddNewModifier(GetParentUnit(this), ..)`: the shipped code tests the handle against -1 and -2
// separately there and reads the entity table a second time.
// The lookup is EntityOfHandle in server_entity_handle_lookup.h. guess: names
#include "../../../include/source2/dac_npc_modifiers.h"
#include "../../../include/source2/server_entity_handle_lookup.h"

inline CDAC_NPC* UnitOfHandle(const CBaseHandle& handle)
{
    CBaseEntity* pEntity = EntityOfHandle(handle);
    if (!pEntity)
        return nullptr;
    if (pEntity->m_bIsDACNPC)
        return static_cast<CDAC_NPC*>(pEntity);
    return nullptr;
}

inline CDAC_NPC* GetParentUnit(const CDAC_Modifier* pModifier) { return UnitOfHandle(pModifier->m_hParent); }

// GetCasterUnit: dac_modifier_caster_handle.h (the caster getter has a spelling of its own)

inline CDAC_Ability* GetSourceAbility(const CDAC_Modifier* pModifier)
{
    CBaseEntity* pEntity = EntityOfHandle(pModifier->m_hAbility);
    return pEntity ? dynamic_cast<CDAC_Ability*>(pEntity) : nullptr;
}
