#include "include/w204_dac_entity_lookup.h"

// src: guess - NPC slot 212 tests for a non-passive ability that is not ready.
bool CDAC_NPC::HasUnreadyActiveAbility()
{
    const auto end = m_vecAbilities.Base() + m_vecAbilities.Count();
    for (auto it = m_vecAbilities.Base(); it != end; ++it) {
        const auto handle = *it;
        CBaseEntity* entity = EntityFromHandle(handle);
        if (!entity)
            continue;
        CDAC_Ability* ability = dynamic_cast<CDAC_Ability*>(entity);
        if (ability && !ability->IsItem() && !ability->IsAbilityReady())
            return true;
    }
    return false;
}
