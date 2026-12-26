// src: RTTI CDAC_Modifier_Synergy_Goblin (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdca768, 97 slots:
//      the class adds four virtual modifier-function handlers after the 93 CDAC_Modifier slots);
//      str "armor_bonus", "armor_bonus_disadvantage", "hp_regen", "hp_regen_disadvantage" (OnCreated server.dll:0x334dd0
//      parses them into +0x850, +0x868, +0x880, +0x898 in that order and stores the sign test at +0x8b0)
// Recipe: game area, --toolset 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/i2_dac_modifier_synergy.h"

class CDAC_Modifier_Synergy_Goblin : public CDAC_Modifier_Synergy {
public:
    // src: registration FUN_2f3de0 (vtable slot 75) stores the virtual-call thunks of slots 93..96 into the
    //      modifierfunction table (schema enum modifierfunction 59, 70, 167, 219). Names follow the schema enum values.
    virtual CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);   // slot 93, 0x3350b0
    virtual CModifierFunctionResult GetModifierConstantHealthRegen(const CModifierParams& params);  // slot 94, 0x3351b0
    virtual CModifierFunctionResult OnDeath(const CModifierParams& params);                         // slot 95, 0x335670
    virtual CModifierFunctionResult OnUnitSummoned(const CModifierParams& params);                  // slot 96, 0x335670

    CUtlVector<int32_t> m_vecArmorBonus;                // +0x850 str "armor_bonus" (per synergy level)
    CUtlVector<int32_t> m_vecArmorBonusDisadvantage;    // +0x868 str "armor_bonus_disadvantage"
    CUtlVector<int32_t> m_vecHpRegen;                   // +0x880 str "hp_regen"
    CUtlVector<int32_t> m_vecHpRegenDisadvantage;       // +0x898 str "hp_regen_disadvantage"
    bool m_bDisadvantage;                               // +0x8b0 guess: name. Set by OnCreated from a sign test; when
                                                        //        set, the "_disadvantage" values are added
};
static_assert(offsetof(CDAC_Modifier_Synergy_Goblin, m_vecArmorBonus) == 0x850, "m_vecArmorBonus");
static_assert(offsetof(CDAC_Modifier_Synergy_Goblin, m_vecHpRegenDisadvantage) == 0x898, "m_vecHpRegenDisadvantage");
static_assert(offsetof(CDAC_Modifier_Synergy_Goblin, m_bDisadvantage) == 0x8b0, "m_bDisadvantage");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS (59), vtable slot 93
CModifierFunctionResult CDAC_Modifier_Synergy_Goblin::GetModifierPhysicalArmorBonus(const CModifierParams& params)
{
    if (m_bDisadvantage) {
        return GetSynergyLevelValue(m_vecArmorBonus, GetSynergyLevel())
             + GetSynergyLevelValue(m_vecArmorBonusDisadvantage, GetSynergyLevel());
    }
    return GetSynergyLevelValue(m_vecArmorBonus, GetSynergyLevel());
}

// src: schema enum modifierfunction MODIFIER_PROPERTY_HEALTH_REGEN_CONSTANT (70), vtable slot 94
CModifierFunctionResult CDAC_Modifier_Synergy_Goblin::GetModifierConstantHealthRegen(const CModifierParams& params)
{
    if (m_bDisadvantage) {
        return GetSynergyLevelValue(m_vecHpRegen, GetSynergyLevel())
             + GetSynergyLevelValue(m_vecHpRegenDisadvantage, GetSynergyLevel());
    }
    return GetSynergyLevelValue(m_vecHpRegen, GetSynergyLevel());
}
