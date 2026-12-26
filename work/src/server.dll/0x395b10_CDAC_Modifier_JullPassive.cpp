// src: RTTI CDAC_Modifier_JullPassive (CDAC_Modifier vtable slot 68, +0x220, OnCreated(KeyValues*));
//      str "tick_amount", "hype_per_surrounding_unit", "armor_per_enemy", "power_increment".
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w192_dac_kv_modifier.h"

// ---- CDAC_Modifier_JullPassive (server.dll:0x395b10, 231 B) ----
class CDAC_Modifier_JullPassive : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // vtable slot 68 (+0x220)

    float m_flTickAmount;             // +0x840 ("tick_amount")
    float m_flHypePerSurroundingUnit; // +0x844 ("hype_per_surrounding_unit")
    float m_flTalentCritProc;         // +0x848 guess: the attack handler 0x395770 (registered by slot 75) clears it and sets
                                      //        1.0 when the jull_talent_02 crit ("crit_chance", "crit_bonus_pct") procs
    int32_t m_nArmorPerEnemy;         // +0x84c ("armor_per_enemy")
};
static_assert(offsetof(CDAC_Modifier_JullPassive, m_flHypePerSurroundingUnit) == 0x844, "m_flHypePerSurroundingUnit");
static_assert(offsetof(CDAC_Modifier_JullPassive, m_flTalentCritProc) == 0x848, "m_flTalentCritProc");
static_assert(offsetof(CDAC_Modifier_JullPassive, m_nArmorPerEnemy) == 0x84c, "m_nArmorPerEnemy");

void CDAC_Modifier_JullPassive::OnCreated(KeyValues* pKV)
{
    m_flThinkInterval = 0.0f;
    m_flThinkTimeAccumulator = 0.0f;
    m_flTickAmount = pKV->GetFloat("tick_amount", 0.0f);
    m_flHypePerSurroundingUnit = pKV->GetFloat("hype_per_surrounding_unit", 0.0f);
    m_nArmorPerEnemy = pKV->GetInt("armor_per_enemy", 0);
    CDAC_NPC* pParent = GetModifierParent(this);
    UnderPowerModifierIncrement(pParent) = pKV->GetFloat("power_increment", 0.0f);
}
