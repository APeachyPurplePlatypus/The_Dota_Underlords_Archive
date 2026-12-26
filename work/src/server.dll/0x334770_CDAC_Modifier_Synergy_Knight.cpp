// src: RTTI CDAC_Modifier_Synergy_Knight (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdce588);
//      str "synergy_keyword", "physical_reduction", "physical_reduction_extra", "magical_reduction",
//      "magical_reduction_extra", "unit_id_for_always_adjacent", "duration" (OnCreated FUN_3358d0)
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Synergy; every synergy OnCreated fills +0x840/+0x848 the same way.
#include "include/i2_dac_modifier_synergy.h"

// guess: per-synergy-level value lookup shared by the synergy handlers (level 1 is element 0, clamped to the last element;
//        an empty table yields 0). Local helper, not a recovered function.
static inline int32_t ValueForLevel(const CUtlVector<int32_t>& vecValues, int nLevel)
{
    int i = nLevel - 1;
    if (vecValues.Count() == 0)
        return 0;
    i = (i < vecValues.Count() - 1) ? i : vecValues.Count() - 1;
    if (i < 0)
        return vecValues[0];
    return vecValues[i];
}

class CDAC_Modifier_Synergy_Knight : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecPhysicalReduction;       // +0x850 str "physical_reduction" (per synergy level, int parser FUN_20f210)
    CUtlVector<int32_t> m_vecPhysicalReductionExtra;  // +0x868 str "physical_reduction_extra"
    CUtlVector<int32_t> m_vecMagicalReduction;        // +0x880 str "magical_reduction"
    CModifierFunctionResult GetModifierIncomingPhysicalDamage_Percentage(const CModifierParams& params);
    CModifierFunctionResult GetModifierMagicalResistanceDirectModification(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Synergy_Knight, m_vecPhysicalReduction) == 0x850, "m_vecPhysicalReduction");
static_assert(offsetof(CDAC_Modifier_Synergy_Knight, m_vecMagicalReduction) == 0x880, "m_vecMagicalReduction");

// src: schema enum modifierfunction MODIFIER_PROPERTY_INCOMING_PHYSICAL_DAMAGE_PERCENTAGE (+0x248); registered by FUN_2f44e0
//      (vtable slot 75); identical code folded with CDAC_Modifier_Synergy_Mage_Debuff (MAGICAL_RESISTANCE_BONUS)
CModifierFunctionResult CDAC_Modifier_Synergy_Knight::GetModifierIncomingPhysicalDamage_Percentage(const CModifierParams& params)
{
    return -ValueForLevel(m_vecPhysicalReduction, GetSynergyLevel());
}

// src: schema enum modifierfunction MODIFIER_PROPERTY_MAGICAL_RESISTANCE_DIRECT_MODIFICATION (+0x2d0); registered by FUN_2f44e0
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Synergy_Knight::GetModifierMagicalResistanceDirectModification(const CModifierParams& params)
{
    return ValueForLevel(m_vecMagicalReduction, GetSynergyLevel());
}
