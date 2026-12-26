// src: RTTI CDAC_Ability_Nyx_Assassin_SpikedCarapace, server.dll vtable slot 245; str "modifier_nyx_assassin_spiked_carapace",
//      "duration", "stun_duration", "damage_taken_reflect_percentage", "Hero_NyxAssassin.SpikedCarapace"
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_Nyx_Assassin_SpikedCarapace : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<float> m_vecReflectDuration;  // +0x538 src: ability key "reflect_duration" (0x142c80, the loader of this class)
    CUtlVector<float> m_vecStunDuration;     // +0x550 used for the modifier key "stun_duration"
    CUtlVector<int32_t> m_vecReflectPercent; // +0x568 used for the modifier key "damage_taken_reflect_percentage"
};
static_assert(offsetof(CDAC_Ability_Nyx_Assassin_SpikedCarapace, m_vecReflectPercent) == 0x568, "m_vecReflectPercent");

// server.dll:0x142e30 (894 B)
void CDAC_Ability_Nyx_Assassin_SpikedCarapace::OnSpellStart()
{
    float flDuration = GetLevelSpecialValue(m_vecReflectDuration, m_iLevel);
    float flStunDuration = GetLevelSpecialValue(m_vecStunDuration, m_iLevel);
    int nReflectPercent = GetLevelSpecialValue(m_vecReflectPercent, m_iLevel);
    KeyValues kv("modifier_nyx_assassin_spiked_carapace");
    kv.SetFloat("duration", flDuration);
    kv.SetFloat("stun_duration", flStunDuration);
    kv.SetInt("damage_taken_reflect_percentage", nReflectPercent);
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_nyx_assassin_spiked_carapace", &kv, false);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_NyxAssassin.SpikedCarapace", nullptr, false);
}
