// src: RTTI CDAC_Modifier_Jull_RowArmor (base CDAC_Modifier; vtable server.dll:0xe06520);
//      str "armor_pct" (OnCreated server.dll:0x395e60)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x395f00, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// server.dll:0x2b2670: float property sum of a unit, added to its armor value when FUN_2b1cd0 is false (name unknown).
float FUN_2b2670(CDAC_NPC* pUnit);

// guess: inline armor accessor of a unit (most likely a CDAC_NPC member): the same call sequence is expanded in
//        server.dll 0x12bc60 (armor damage formula) and in this handler, with the result kept in one register.
inline float GetUnitPhysicalArmor(CDAC_NPC* pUnit)
{
    if (!FUN_2b1cd0(pUnit))
        return pUnit->GetPhysicalArmorValue() + FUN_2b2670(pUnit);
    return pUnit->GetPhysicalArmorValue();
}

class CDAC_Modifier_Jull_RowArmor : public CDAC_Modifier {
public:
    int32_t m_nArmorPct;   // +0x840 str "armor_pct"
    CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Jull_RowArmor, m_nArmorPct) == 0x840, "m_nArmorPct");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS (+0x2a0); registered by FUN_395f00
CModifierFunctionResult CDAC_Modifier_Jull_RowArmor::GetModifierPhysicalArmorBonus(const CModifierParams& params)
{
    return (float)m_nArmorPct * GetUnitPhysicalArmor(LookupModifierCaster(this)) * 0.01f;
}
