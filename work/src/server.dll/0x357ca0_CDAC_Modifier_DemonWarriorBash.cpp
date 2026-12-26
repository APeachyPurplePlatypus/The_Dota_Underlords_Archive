// src: RTTI CDAC_Modifier_DemonWarriorBash (CDAC_Modifier vtable slot 68, +0x220, OnCreated(KeyValues*));
//      str "bash_chance", "bash_duration", "bonus_chance_damage"; schema CDAC_NPC::m_nRank (+0x470).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w174_dac_entity_lookup.h"

// ---- CDAC_Modifier_DemonWarriorBash (server.dll:0x357ca0, 210 B) ----
class CDAC_Modifier_DemonWarriorBash : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // vtable slot 68 (+0x220)

    int32_t m_nBashChance;       // +0x840 ("bash_chance")
    float m_flBashDuration;      // +0x844 ("bash_duration")
    int32_t m_nBonusChanceDamage; // +0x848 ("bonus_chance_damage")
};
static_assert(offsetof(CDAC_Modifier_DemonWarriorBash, m_nBonusChanceDamage) == 0x848, "m_nBonusChanceDamage");

void CDAC_Modifier_DemonWarriorBash::OnCreated(KeyValues* pKV)
{
    m_nBashChance = pKV->GetInt("bash_chance", 0);
    m_flBashDuration = pKV->GetFloat("bash_duration", 0.0f);
    m_nBonusChanceDamage = pKV->GetInt("bonus_chance_damage", 0);
    m_nBonusChanceDamage *= GetModifierCaster(this)->m_nRank;
}
