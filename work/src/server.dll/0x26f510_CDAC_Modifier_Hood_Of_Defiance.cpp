// src: RTTI CDAC_Modifier_Hood_Of_Defiance (vtable server.dll:0xd892c8; OnCreated slot 68 = 0x26f780)
// src: str "bonus_magical_resistance", "defensive_health_regen", "health_regen" (OnCreated KeyValues keys)
// src: schema DAMAGE_TYPES, CBaseEntity::m_iHealth (+0x200)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Hood_Of_Defiance : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_HEALTH_REGEN_CONSTANT; registered at +0x2f8 by FUN_26faf0
    CModifierFunctionResult GetModifierConstantHealthRegen(const CModifierParams& params);
    // src: schema enum modifierfunction MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK; registered at +0x430 by FUN_26faf0
    CModifierFunctionResult GetModifierTotal_ConstantBlock(const CModifierParams& params);

    int32_t m_nBonusMagicalResistance; // +0x840 str "bonus_magical_resistance"
    int32_t m_nDefensiveHealthRegen;   // +0x844 str "defensive_health_regen"
    int32_t m_nHealthRegen;            // +0x848 str "health_regen"
};
static_assert(offsetof(CDAC_Modifier_Hood_Of_Defiance, m_nHealthRegen) == 0x848, "+0x848");

// server.dll:0x26f510 (222 B)
CModifierFunctionResult CDAC_Modifier_Hood_Of_Defiance::GetModifierConstantHealthRegen(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasDefensiveGem())
        return (float)(m_nHealthRegen + m_nDefensiveHealthRegen);
    return (float)m_nHealthRegen;
}

// server.dll:0x26f5f0 (398 B): blocks a magical hit that would kill the parent down to 1 health
CModifierFunctionResult CDAC_Modifier_Hood_Of_Defiance::GetModifierTotal_ConstantBlock(const CModifierParams& params)
{
    if (!HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) && HasSupportGem() && params.fDamage >= GetModifierParent(this)->m_iHealth &&
        params.nDamageType == DAMAGE_TYPE_MAGICAL)
        return params.fDamage - GetModifierParent(this)->m_iHealth + 1.0f;
    return 0.0f;
}
