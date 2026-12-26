// src: RTTI CDAC_Ability and CDAC_Item vtables (0xd1ffa0 and 0xc9c6d8) both
// point slot 96 to 0x0c9e60. Enno PoisonSpin inherits this implementation.
// src: guess - OnTakeDamage and OnOwnerTakeDamage named for the attacker
// handle and truncated damage read from CTakeDamageInfo (+0x3c and +0x44).
#include "include/dac_modifier_events.h"

int CDAC_Ability::OnTakeDamage(const CTakeDamageInfo& info)
{
    CBaseEntity* pAttacker = EntityFromHandle(info.m_hAttacker);
    OnOwnerTakeDamage(pAttacker, static_cast<int>(info.m_flDamage));
    return 1;
}
