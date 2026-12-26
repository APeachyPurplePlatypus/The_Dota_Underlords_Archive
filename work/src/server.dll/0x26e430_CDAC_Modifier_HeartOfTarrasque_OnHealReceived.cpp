// src: RTTI CDAC_Modifier_HeartOfTarrasque (base CDAC_Modifier; vtable server.dll:0xd88fd8);
//      str "health_bonus", "bonus_hp_regen", "bonus_damage_multiplier", "bonus_damage_divisor", "death_health_bonus",
//      "death_heath_aoe" (OnCreated server.dll:0x26e170)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x26e2f0, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_HeartOfTarrasque : public CDAC_Modifier {
public:
    CModifierFunctionResult OnHealReceived(const CModifierParams& params);

    int32_t m_nHealthBonus;             // +0x840 str "health_bonus"
    float m_flBonusHPRegen;             // +0x844 str "bonus_hp_regen"
    int32_t m_nBonusDamageMultiplier;   // +0x848 str "bonus_damage_multiplier"
    int32_t m_nBonusDamageDivisor;      // +0x84c str "bonus_damage_divisor"
    int32_t m_nDeathHealthBonus;        // +0x850 str "death_health_bonus"
    int32_t m_nDeathHealthAoe;          // +0x854 str "death_heath_aoe"
    float m_flHealReceived;             // +0x858 guess: sum of params.fGain of the heals the parent received (zeroed in OnCreated)
};
static_assert(offsetof(CDAC_Modifier_HeartOfTarrasque, m_flHealReceived) == 0x858, "m_flHealReceived");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_HEAL_RECEIVED (+0x660); registered by FUN_26e2f0
// server.dll:0x26e430 (392 B)
CModifierFunctionResult CDAC_Modifier_HeartOfTarrasque::OnHealReceived(const CModifierParams& params)
{
    CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.hunit));
    if (!pUnit)
        return 0.0f;
    if (pUnit != GetModifierParent(this))
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    m_flHealReceived += params.fGain;
    return 0.0f;
}
