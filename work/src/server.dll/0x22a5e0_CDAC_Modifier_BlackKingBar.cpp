// src: RTTI CDAC_Modifier_BlackKingBar (vtable server.dll:0xd41620; OnCreated slot 68 = 0x22a720)
// src: str "mana_trigger_percentage", "magic_immune_duration", "attack_damage", "offensive_attack_damage", "defensive_debuff_resist" (OnCreated KeyValues keys)
// src: str "modifier_black_king_bar_immune"; shared CDAC_NPC::m_pModifierManager (+0x440)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// server.dll:0x298c50: looks a modifier up by name in a unit's modifier manager (null when absent); the third
// argument is passed as 0 here, its meaning is unknown.
CDAC_Modifier* FUN_298c50(CDAC_ModifierManager* pManager, const char* pszModifierName, int nArg3);

class CDAC_Modifier_BlackKingBar : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_STATUS_RESISTANCE; registered at +0x270 by FUN_22b1c0
    CModifierFunctionResult GetModifierStatusResistance(const CModifierParams& params);

    bool m_bTriggered;                // +0x840 guess: OnIntervalThink 0x22a7e0 returns at once while it is set (the item has fired)
    int32_t m_nManaTriggerPercentage; // +0x844 str "mana_trigger_percentage"
    float m_flMagicImmuneDuration;    // +0x848 str "magic_immune_duration"
    int32_t m_nAttackDamage;          // +0x84c str "attack_damage"
    int32_t m_nOffensiveAttackDamage; // +0x850 str "offensive_attack_damage"
    int32_t m_nDefensiveDebuffResist; // +0x854 str "defensive_debuff_resist"
};
static_assert(offsetof(CDAC_Modifier_BlackKingBar, m_nDefensiveDebuffResist) == 0x854, "+0x854");

// server.dll:0x22a5e0 (305 B): defensive mode, while the immunity modifier is not active
CModifierFunctionResult CDAC_Modifier_BlackKingBar::GetModifierStatusResistance(const CModifierParams& params)
{
    if (!HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) && HasDefensiveGem() &&
        !FUN_298c50(GetModifierParent(this)->m_pModifierManager, "modifier_black_king_bar_immune", 0))
        return (float)m_nDefensiveDebuffResist;
    return 0.0f;
}
