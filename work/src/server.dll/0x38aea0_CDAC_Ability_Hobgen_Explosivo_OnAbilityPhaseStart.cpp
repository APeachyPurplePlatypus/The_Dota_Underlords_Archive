// src: RTTI CDAC_Ability_Hobgen_Explosivo, server.dll vtable slot 243; str "particles/underlords/hobgen/hobgen_anim_explosivo.vpcf"
#include "include/dac_modifier_events.h"
#include "include/dac_ability_owner_handles.h"
#include "include/dac_modifier_minimum.h"
#include "source2/server_abilities.h"

class CDAC_Ability_Hobgen_Explosivo_PhaseStart : public CDAC_Ability_Hobgen_Explosivo {
public:
    void OnAbilityPhaseStart() override;
};

// server.dll:0x38aea0 (723 B). Control point 2 carries the animation rate: 1 plus the cast time reduction
void CDAC_Ability_Hobgen_Explosivo_PhaseStart::OnAbilityPhaseStart()
{
    CDAC_NPC* pCaster = GetOwnerUnit(this);
    m_nFXIndex = ParticleIndex_t(CreateParticleForUnit("particles/underlords/hobgen/hobgen_anim_explosivo.vpcf", 1, pCaster, GetOwnerUnit(this)));

    float flPercentage = GetModifierMinimum(GetAbilityCaster(this)->m_pModifierManager, MODIFIER_PROPERTY_CASTTIME_PERCENTAGE, g_DefaultModifierParams);
    float flRate = 1.0f - (100.0f - flPercentage) * 0.01f + 1.0f;
    g_pDACParticleManager->SetParticleControl(m_nFXIndex.m_Data, 2, Vector(flRate, flRate, flRate));
}
