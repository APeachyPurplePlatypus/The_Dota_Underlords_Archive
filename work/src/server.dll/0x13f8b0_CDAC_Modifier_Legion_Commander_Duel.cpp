// src: RTTI CDAC_Modifier_Legion_Commander_Duel, server.dll slot 89.
// src: guess - GetForceAttackTarget returns the other participant in the duel.
#include "include/w184_dac_entity_lookup.h"
#include "source2/server_dac_modifier_lc_duel.h"

CDAC_NPC* CDAC_Modifier_Legion_Commander_Duel::GetForceAttackTarget()
{
    const CBaseHandle& partner = m_hPartner;
    if (GetModifierParent(this) == GetModifierCaster(this))
        return ToDACNPC(EntityFromHandle(partner));
    return GetModifierCaster(this);
}
