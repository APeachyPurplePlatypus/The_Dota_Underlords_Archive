// src: RTTI CDAC_Modifier_Kunkka_GhostShip_DamageAbsorb; str "modifier_kunkka_ghost_ship_damage_delay", "duration", "damage"
#include "include/dac_modifier_handles.h"

class CDAC_Modifier_Kunkka_GhostShip_DamageAbsorb : public CDAC_Modifier {
public:
    void OnDestroy() override;

    int32_t m_nAbsorbedDamage;   // +0x840 guess: name; sent on as "damage"
    int32_t m_nMovespeedBonus;   // +0x844 str "movespeed_bonus"
    float m_flGhostshipAbsorb;   // +0x848 str "ghostship_absorb"
    float m_flDelayDuration;     // +0x84c str "duration"
};
static_assert(offsetof(CDAC_Modifier_Kunkka_GhostShip_DamageAbsorb, m_flDelayDuration) == 0x84c, "m_flDelayDuration");

// server.dll:0x129950 (707 B, vtable slot 71): a unit that is still alive takes the absorbed damage over time
void CDAC_Modifier_Kunkka_GhostShip_DamageAbsorb::OnDestroy()
{
    if (GetParentUnit(this)->m_iHealth > 0 && m_nAbsorbedDamage > 0) {
        KeyValues kv("modifier_kunkka_ghost_ship_damage_delay");
        kv.SetFloat("duration", m_flDelayDuration);
        kv.SetInt("damage", m_nAbsorbedDamage);
        GetParentUnit(this)->AddNewModifier(GetParentUnit(this), GetSourceAbility(this), "modifier_kunkka_ghost_ship_damage_delay", &kv, false);
    }
}
