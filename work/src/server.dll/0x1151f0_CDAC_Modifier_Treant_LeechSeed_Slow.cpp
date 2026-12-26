// src: RTTI CDAC_Modifier_Treant_LeechSeed (base CDAC_Modifier; vtable server.dll:0xcaa100);
//      str "leech_damage", "damage_interval", "radius", "projectile_speed", "movement_slow" (OnCreated server.dll:0x114820)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x114900 for both
// MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE and MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Treant_LeechSeed : public CDAC_Modifier {
public:
    int32_t m_nLeechDamage;       // +0x840 str "leech_damage"
    float m_flDamageInterval;     // +0x844 str "damage_interval"
    int32_t m_nRadius;            // +0x848 str "radius"
    int32_t m_nProjectileSpeed;   // +0x84c str "projectile_speed"
    int32_t m_nMovementSlow;      // +0x850 str "movement_slow"
    CModifierFunctionResult GetModifierSlow(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Treant_LeechSeed, m_nMovementSlow) == 0x850, "m_nMovementSlow");

// src: schema enum modifierfunction MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE (+0x148) and
//      MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT (+0x1b8); registered by FUN_114900
// guess: method name (one function serves both properties)
// server.dll:0x1151f0 (224 B)
CModifierFunctionResult CDAC_Modifier_Treant_LeechSeed::GetModifierSlow(const CModifierParams& params)
{
    CDAC_NPC* pCaster = GetModifierCaster(this);
    CDAC_NPC* pParent = LookupModifierParent(this);
    return pParent->GetStatusResistedDuration((float)m_nMovementSlow, pCaster);
}
