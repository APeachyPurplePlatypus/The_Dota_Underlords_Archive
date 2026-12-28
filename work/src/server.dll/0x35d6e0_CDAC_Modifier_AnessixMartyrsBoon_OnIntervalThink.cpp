// src: RTTI (.?AVCDAC_Modifier_AnessixMartyrsBoon@@, CDAC_Modifier vtable slot 67, +0x218, server.dll:0x35d6e0, 347 B chain);
//      OnCreated (slot 68, server.dll:0x35d060): str "hp_regen" (+0x840), "hype_pct" (+0x848), "attack_damage_bonus" (+0x84c);
//      DeclareFunctions (slot 75, server.dll:0x35d840): str "end_of_medicine_talent" clears +0x854;
//      ctor (server.dll:0x3632f0): sets +0x854 = true.

#include "include/dac_modifier_heal.h"
#include "include/w189_dac_modifier_calls.h"

class CDAC_Modifier_AnessixMartyrsBoon : public CDAC_Modifier {
public:
    virtual void OnIntervalThink(); // src: guess - CDAC_Modifier vtable slot 67 (+0x218), heal-over-time interval tick

    float m_flHpRegen;            // +0x840 (src: str "hp_regen")
    int32_t m_nSelfDamage;        // +0x844 (src: guess - unused ability field between m_flHpRegen and m_nHypePct)
    int32_t m_nHypePct;           // +0x848 (src: str "hype_pct")
    int32_t m_nAttackDamageBonus; // +0x84c (src: str "attack_damage_bonus")
    int32_t m_nImmediateHeal;     // +0x850 (src: guess - unused ability field between m_nAttackDamageBonus and m_bHealing)
    bool m_bHealing;              // +0x854 (src: guess - set true in ctor 0x3632f0, cleared on "end_of_medicine_talent" in 0x35d840)
};
static_assert(offsetof(CDAC_Modifier_AnessixMartyrsBoon, m_flHpRegen) == 0x840, "m_flHpRegen");
static_assert(offsetof(CDAC_Modifier_AnessixMartyrsBoon, m_bHealing) == 0x854, "m_bHealing");

// server.dll:0x35d6e0 (347 B, 3 chunks)
// Regeneration tick: while active, the caster heals the parent by hp_regen per second, scaled to one tick.
void CDAC_Modifier_AnessixMartyrsBoon::OnIntervalThink()
{
    if (m_bHealing)
        DAC_HealUnit(GetModifierParent(this), m_flHpRegen * gpGlobals->m_flTickInterval, GetModifierAbility(this), false, true, GetModifierCaster(this));
}
