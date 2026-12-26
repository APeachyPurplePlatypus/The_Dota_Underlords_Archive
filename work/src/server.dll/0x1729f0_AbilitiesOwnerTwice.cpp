// Abilities that name their owner twice in one expression.
// src: RTTI CDAC_Ability_Terrorblade_3star, CDAC_Ability_Wisp_Relocate; the key strings
#include "include/dac_modifier_events.h"
#include "include/dac_ability_owner_handles.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_ability_terrorblade_3star.h"
#include "source2/server_dac_ability_wisp_relocate.h"

// server.dll:0x1729f0 (625 B)
void CDAC_Ability_Terrorblade_3star::OnSpellStart()
{
    KeyValues kv("modifier_terrorblade_3star");
    kv.AddInt("damage_bonus_pct", GetLevelSpecialValue(m_vecDamageBonusPct, m_iLevel));
    kv.AddFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_terrorblade_3star", &kv, false);
}

// server.dll:0x1535e0 (459 B)
void CDAC_Ability_Wisp_Relocate::OnAbilityPhaseStart()
{
    KeyValues kv("modifier_wisp_relocate_channel");
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_wisp_relocate_channel", &kv, false);
}
