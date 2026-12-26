// src: RTTI CDAC_Modifier_Headdress_Rot1 (base CDAC_Modifier; vtable server.dll:0xd88408); str "modifier_headdress_buff", "health_regen", "max_damage", "defensive_health_regen", "support_aura_aoe", "offensive_explosion_aoe"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x26cac0); class members as in
// work/src/server.dll/0x237330_CDAC_Modifier_Item_OnRefresh_w201.cpp (OnRefresh of the same class).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/tier1/keyvalues.h"

class CDAC_Modifier_Headdress_Rot1 : public CDAC_Modifier {
public:
    int32_t m_nHealthRegen; // +0x840 str "health_regen"
    int32_t m_nRowRadius; // +0x844 str "row_radius"
    CModifierFunctionResult OnCombatStart(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Headdress_Rot1, m_nRowRadius) == 0x844, "m_nRowRadius");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_COMBAT_START (+0x788); registered by FUN_26cac0
// server.dll:0x26cad0 (343 B): builds the creation keys of the buff on the stack and has the item ability add it to
// the units of the owner's row (CDAC_Ability slot 270). The ability is used unchecked, as shipped.
CModifierFunctionResult CDAC_Modifier_Headdress_Rot1::OnCombatStart(const CModifierParams& params)
{
    KeyValues kv("modifier_headdress_buff");
    kv.SetInt("health_regen", m_nHealthRegen);
    kv.SetInt("max_damage", 0);
    kv.SetInt("defensive_health_regen", 0);
    kv.SetInt("support_aura_aoe", 0);
    kv.SetInt("offensive_explosion_aoe", 0);
    LookupModifierAbility(this)->AddModifierToUnitsInRowRange(m_nRowRadius, 0, "modifier_headdress_buff", &kv, 1, 3, 0);
    return 0.0f;
}
