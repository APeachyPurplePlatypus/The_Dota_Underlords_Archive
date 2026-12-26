// src: RTTI CDAC_Modifier_Hood_Of_Defiance_Rot1 (base CDAC_Modifier; vtable server.dll:0xd8a178); str "modifier_hood_of_defiance", "bonus_magical_resistance", "defensive_health_regen", "health_regen", "defensive_bonus_magical_resistance", "offensive_magicres_debuff", "offensive_aura_aoe"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x26fe20); class members as in
// work/src/server.dll/0x237330_CDAC_Modifier_Item_OnRefresh_w201.cpp (OnRefresh of the same class).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/tier1/keyvalues.h"

class CDAC_Modifier_Hood_Of_Defiance_Rot1 : public CDAC_Modifier {
public:
    int32_t m_nBonusMagicalResistance; // +0x840 str "bonus_magical_resistance"
    int32_t m_nRowRadius; // +0x844 str "row_radius"
    CModifierFunctionResult OnCombatStart(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Hood_Of_Defiance_Rot1, m_nRowRadius) == 0x844, "m_nRowRadius");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_COMBAT_START (+0x788); registered by FUN_26fe20
// server.dll:0x26fe30 (363 B): builds the creation keys of the buff on the stack and has the item ability add it to
// the units of the owner's row (CDAC_Ability slot 270). The ability is used unchecked, as shipped.
CModifierFunctionResult CDAC_Modifier_Hood_Of_Defiance_Rot1::OnCombatStart(const CModifierParams& params)
{
    KeyValues kv("modifier_hood_of_defiance");
    kv.SetInt("bonus_magical_resistance", m_nBonusMagicalResistance);
    kv.SetInt("defensive_health_regen", 0);
    kv.SetInt("health_regen", 0);
    kv.SetInt("defensive_bonus_magical_resistance", 0);
    kv.SetInt("offensive_magicres_debuff", 0);
    kv.SetInt("offensive_aura_aoe", 0);
    LookupModifierAbility(this)->AddModifierToUnitsInRowRange(m_nRowRadius, 0, "modifier_hood_of_defiance", &kv, 1, 3, 0);
    return 0.0f;
}
