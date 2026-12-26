// src: RTTI CDAC_Modifier_VitalityBooster_Rot1 (base CDAC_Modifier; vtable server.dll:0xdb03f0); str "modifier_vitality_booster", "health_bonus", "defensive_health_bonus", "offensive_bonus_damage", "support_extra_lives"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x29b100); class members as in
// work/src/server.dll/0x237330_CDAC_Modifier_Item_OnRefresh_w201.cpp (OnRefresh of the same class).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/tier1/keyvalues.h"

class CDAC_Modifier_VitalityBooster_Rot1 : public CDAC_Modifier {
public:
    int32_t m_nHealthBonus; // +0x840 str "health_bonus"
    int32_t m_nRowRadius; // +0x844 str "row_radius"
    CModifierFunctionResult OnCombatStart(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_VitalityBooster_Rot1, m_nRowRadius) == 0x844, "m_nRowRadius");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_COMBAT_START (+0x788); registered by FUN_29b100
// server.dll:0x29b110 (323 B): builds the creation keys of the buff on the stack and has the item ability add it to
// the units of the owner's row (CDAC_Ability slot 270). The ability is used unchecked, as shipped.
CModifierFunctionResult CDAC_Modifier_VitalityBooster_Rot1::OnCombatStart(const CModifierParams& params)
{
    KeyValues kv("modifier_vitality_booster");
    kv.SetInt("health_bonus", m_nHealthBonus);
    kv.SetInt("defensive_health_bonus", 0);
    kv.SetInt("offensive_bonus_damage", 0);
    kv.SetInt("support_extra_lives", 0);
    LookupModifierAbility(this)->AddModifierToUnitsInRowRange(m_nRowRadius, 0, "modifier_vitality_booster", &kv, 1, 3, 0);
    return 0.0f;
}
