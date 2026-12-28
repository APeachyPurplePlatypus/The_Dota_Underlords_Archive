// src: RTTI CDAC_Modifier_Legion_Commander_Will_Of_The_Bullsnake; str "heal_percentage",
//      "particles/generic_gameplay/generic_lifesteal.vpcf"
#include "include/dac_modifier_events.h"
#include "include/dac_modifier_handles.h"
#include "source2/server_dac_particlemgr.h"

class CDAC_Modifier_Legion_Commander_Will_Of_The_Bullsnake : public CDAC_Modifier {
public:
    void OnIntervalThink() override;

    int32_t m_nHealPercentage; // +0x840 str "heal_percentage"
};
static_assert(offsetof(CDAC_Modifier_Legion_Commander_Will_Of_The_Bullsnake, m_nHealPercentage) == 0x840, "m_nHealPercentage");

// server.dll:0x13e3f0 (763 B, vtable slot 67): heals the unit once by a share of its maximum health and stops thinking
void CDAC_Modifier_Legion_Commander_Will_Of_The_Bullsnake::OnIntervalThink()
{
    int nPercentage = static_cast<float>(m_nHealPercentage);
    DAC_HealUnit(GetParentUnit(this), GetParentUnit(this)->GetMaxHealth() * nPercentage / 100, GetParentUnit(this), false, true, GetParentUnit(this));
    CDAC_ParticleManager* pParticles = g_pDACParticleManager;
    pParticles->ReleaseParticleIndex(pParticles->CreateParticle(
        "particles/generic_gameplay/generic_lifesteal.vpcf", 1, GetParentUnit(this)));
    m_flThinkInterval = -1.0f;
}
