// src: RTTI CDAC_Modifier slot 24, server.dll 0x2a4890 (393 B including chained chunks).
// src: guess - copy this modifier to a unit with its original ability and duration.
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"

CDAC_Modifier* CDAC_Modifier::CopyToUnit(CDAC_NPC* pTarget)
{
    KeyValues kv(m_class.String());
    kv.SetFloat("duration", GetDuration());
    return pTarget->AddNewModifier(pTarget, GetModifierAbility(this), m_class.String(), &kv, false);
}
