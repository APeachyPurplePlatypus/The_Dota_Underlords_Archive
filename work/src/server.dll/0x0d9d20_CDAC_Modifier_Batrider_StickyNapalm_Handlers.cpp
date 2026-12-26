// src: RTTI CDAC_Modifier_Batrider_StickyNapalm (vtable server.dll:0xcc3130; OnCreated slot 68 = 0xd9820)
// src: str "movement_speed_pct", "turn_rate_pct", "damage" (OnCreated KeyValues keys)
// Class: work/include/source2/server_dac_modifier_batrider_napalm.h. 0xd9d20 is folded with the class's
// ATTACKSPEED_BONUS_CONSTANT handler and CDAC_Modifier_Poison's.
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_modifier_batrider_napalm.h"

// src: schema enum modifierfunction MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE; registered at +0x148 by FUN_d9ce0
// server.dll:0xd9d20 (74 B)
CModifierFunctionResult CDAC_Modifier_Batrider_StickyNapalm::GetModifierMoveSpeedBonus_Percentage(const CModifierParams& params)
{
    return (float)-(GetStackCount() * m_nMoveSpeedPct);
}

// src: schema enum modifierfunction MODIFIER_PROPERTY_TOOLTIP; registered at +0x6a0 by FUN_d9ce0
// server.dll:0xda3e0 (72 B)
CModifierFunctionResult CDAC_Modifier_Batrider_StickyNapalm::FUN_da3e0(const CModifierParams& params)
{
    return GetStackCount() * m_nDamage;
}
