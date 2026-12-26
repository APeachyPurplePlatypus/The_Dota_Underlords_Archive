// src: RTTI CDAC_Modifier_Slark_DarkPact; str "modifier_slark_dark_pact_pulses", "pulse_interval", "radius",
//      "total_damage", "total_pulses", "self_harm_pct"
#include "include/gm1_dac_entity_lookup.h"
#include "include/dac_modifier_caster_handle.h"

class CDAC_Modifier_Slark_DarkPact : public CDAC_Modifier {
public:
    void OnDestroy() override;

    int32_t m_nRadius;        // +0x840 str "radius"
    int32_t m_nTotalDamage;   // +0x844 str "total_damage"
    int32_t m_nTotalPulses;   // +0x848 str "total_pulses"
    int32_t m_nSelfHarmPct;   // +0x84c str "self_harm_pct"
    float m_flPulseInterval;  // +0x850 str "pulse_interval"
};
static_assert(offsetof(CDAC_Modifier_Slark_DarkPact, m_flPulseInterval) == 0x850, "m_flPulseInterval");

// server.dll:0xe7fe0 (662 B, vtable slot 71): the pulses begin when the delay is over
void CDAC_Modifier_Slark_DarkPact::OnDestroy()
{
    KeyValues kv("modifier_slark_dark_pact_pulses");
    kv.SetFloat("pulse_interval", m_flPulseInterval);
    kv.SetInt("radius", m_nRadius);
    kv.SetInt("total_damage", m_nTotalDamage);
    kv.SetInt("total_pulses", m_nTotalPulses);
    kv.SetInt("self_harm_pct", m_nSelfHarmPct);
    GetCasterUnit(this)->AddNewModifier(GetCasterUnit(this), GetSourceAbility(this), "modifier_slark_dark_pact_pulses", &kv, false);
}
