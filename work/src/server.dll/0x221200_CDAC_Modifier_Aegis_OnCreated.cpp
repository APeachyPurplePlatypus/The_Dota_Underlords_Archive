// src: RTTI CDAC_Modifier_Aegis; str "resurrect_delay", "health_percent", "revenge_damage_percent", "fear_range",
//      "fear_duration", "modifier_tag_aegis_holder"
#include "include/dac_modifier_handles.h"

class CDAC_Modifier_Aegis : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    float m_flResurrectDelay;       // +0x840 str "resurrect_delay"
    int32_t m_nHealthPercent;       // +0x844 str "health_percent"
    int32_t m_nRevengeDamagePercent; // +0x848 str "revenge_damage_percent"
    int32_t m_nFearRange;           // +0x84c str "fear_range"
    float m_flFearDuration;         // +0x850 str "fear_duration"
    int64_t m_nUnk858;              // +0x858 no use of it seen in the class's functions; type unknown
    CDAC_NPC* m_pKiller;            // +0x860 guess: name; server.dll:0x221eac compares it with an event's unit
};
static_assert(offsetof(CDAC_Modifier_Aegis, m_flFearDuration) == 0x850, "m_flFearDuration");
static_assert(offsetof(CDAC_Modifier_Aegis, m_pKiller) == 0x860, "m_pKiller");

// server.dll:0x221200 (684 B, vtable slot 68)
void CDAC_Modifier_Aegis::OnCreated(KeyValues* pKV)
{
    m_flResurrectDelay = pKV->GetFloat("resurrect_delay", 0.0f);
    m_nHealthPercent = pKV->GetInt("health_percent", 0);
    m_nRevengeDamagePercent = pKV->GetInt("revenge_damage_percent", 0);
    m_nFearRange = pKV->GetInt("fear_range", 0);
    m_flFearDuration = pKV->GetFloat("fear_duration", 0.0f);
    m_pKiller = nullptr;
    KeyValues kv("modifier_tag_aegis_holder");
    GetParentUnit(this)->AddNewModifier(GetParentUnit(this), GetSourceAbility(this), "modifier_tag_aegis_holder", &kv, false);
}
