// src: RTTI CDAC_Modifier_LycanShift; str "hp_percent", "speed", "crit_chance", "crit_bonus"
#include "include/dac_modifier_events.h"
#include "include/dac_modifier_handles.h"

class CDAC_Modifier_LycanShift : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nHpPercent;  // +0x840 str "hp_percent"
    int32_t m_nSpeed;      // +0x844 str "speed"
    int32_t m_nCritChance; // +0x848 str "crit_chance"
    int32_t m_nCritBonus;  // +0x84c str "crit_bonus"
};
static_assert(offsetof(CDAC_Modifier_LycanShift, m_nCritBonus) == 0x84c, "m_nCritBonus");

// server.dll:0x121010 (728 B, vtable slot 68): the shift raises the maximum health; the unit is healed so that it keeps
// its share of health
void CDAC_Modifier_LycanShift::OnCreated(KeyValues* pKV)
{
    m_nHpPercent = pKV->GetInt("hp_percent", 0);
    m_nSpeed = pKV->GetInt("speed", 0);
    m_nCritChance = pKV->GetInt("crit_chance", 0);
    m_nCritBonus = pKV->GetInt("crit_bonus", 0);

    float flHealth = GetParentUnit(this)->m_iHealth;
    float flMaxHealth = GetParentUnit(this)->GetMaxHealth();
    float flBonus = m_nHpPercent * 0.01f;
    float flHeal = (flBonus * flMaxHealth - flBonus * flHealth) / (1.0f + flBonus);
    DAC_HealUnit(GetParentUnit(this), flHeal, GetSourceAbility(this), false, true, GetParentUnit(this));
}
