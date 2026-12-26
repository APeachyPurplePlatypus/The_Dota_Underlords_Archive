// src: RTTI CDAC_Ability_Meepo_Poof, server.dll vtable slot 243; str "modifier_meepo_poof_channel",
//      "particles/units/heroes/hero_meepo/meepo_poof_start.vpcf"
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "include/dac_ability_owner_handles.h"
#include "include/dac_unit_origin.h"

class CDAC_Ability_Meepo_Poof : public CDAC_Ability {
public:
    void OnAbilityPhaseStart() override;

    CUtlVectorRaw m_vecUnk538; // +0x538 not read here
    CUtlVectorRaw m_vecUnk550; // +0x550 not read here
    ParticleIndex_t m_nFXIndex;        // +0x568 guess: name
};
static_assert(offsetof(CDAC_Ability_Meepo_Poof, m_nFXIndex) == 0x568, "m_nFXIndex");

// server.dll:0x2fe9c0 (995 B)
void CDAC_Ability_Meepo_Poof::OnAbilityPhaseStart()
{
    m_nFXIndex = g_pDACParticleManager->CreateParticle("particles/units/heroes/hero_meepo/meepo_poof_start.vpcf", 2, GetAbilityCaster(this));
    g_pDACParticleManager->SetParticleControl(m_nFXIndex.m_Data, 0, UnitOrigin(GetAbilityCaster(this)));
    g_pDACParticleManager->SetParticleControl(m_nFXIndex.m_Data, 1, UnitOrigin(GetAbilityCaster(this)));

    KeyValues kv("modifier_meepo_poof_channel");
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_meepo_poof_channel", &kv, false);
}
