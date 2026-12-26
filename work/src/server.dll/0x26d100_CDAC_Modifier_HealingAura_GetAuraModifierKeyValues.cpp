// src: RTTI CDAC_Modifier_HealingAura (base CDAC_Modifier; vtable slot 53 = GetAuraModifierKeyValues);
//      str "offensive_aspd"; members from the keys OnCreated reads (server.dll:0x26d190: "health_regen",
//      "defensive_health_regen", "offensive_aspd_multiplier", "heal_range").
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/tier1/keyvalues.h"

// src: items.vdacdefs id of healing_ward_new (work/cal/g5/index_ids.tsv)
const int DAC_ITEM_ID_HEALING_WARD = 10166; // guess: constant name

class CDAC_Modifier_HealingAura : public CDAC_Modifier {
public:
    void GetAuraModifierKeyValues(KeyValues* pKV) override; // vtable slot 53 (+0x1a8)

    int32_t m_nHealthRegen;              // +0x840 ("health_regen")
    int32_t m_nDefensiveHealthRegen;     // +0x844 ("defensive_health_regen")
    float m_flOffensiveAspdMultiplier;   // +0x848 ("offensive_aspd_multiplier")
    int32_t m_nHealRange;                // +0x84c ("heal_range")
};
static_assert(offsetof(CDAC_Modifier_HealingAura, m_nHealRange) == 0x84c, "m_nHealRange");

// ---- server.dll:0x26d100 (133 B) ----
// With the offensive gem the aura's attack speed is the regeneration (plus the defensive gem's) times a multiplier.
void CDAC_Modifier_HealingAura::GetAuraModifierKeyValues(KeyValues* pKV)
{
    float flOffensiveAspd = 0.0f;
    if (HasOffensiveGem(DAC_ITEM_ID_HEALING_WARD)) {
        if (HasDefensiveGem(DAC_ITEM_ID_HEALING_WARD))
            flOffensiveAspd = (m_nHealthRegen + m_nDefensiveHealthRegen) * m_flOffensiveAspdMultiplier;
        else
            flOffensiveAspd = m_nHealthRegen * m_flOffensiveAspdMultiplier;
    }
    pKV->SetFloat("offensive_aspd", flOffensiveAspd);
}
