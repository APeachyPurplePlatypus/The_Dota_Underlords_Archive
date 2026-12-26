// src: RTTI modifier hook; str windwalk_start and evasion_pct.
#include "source2/server_dac_modifier_elves_start_invisible.h"
// server.dll:0x2439a0 (256 B)
void CDAC_Modifier_Elves_StartInvisible::OnCreated(KeyValues* pKV)
{
    CDAC_ParticleManager* pParticles = g_pDACParticleManager;
    pParticles->ReleaseParticleIndex(pParticles->CreateParticle(CDACParticleCreateInfo(
        "particles/units/heroes/hero_bounty_hunter/bounty_hunter_windwalk_start.vpcf", 1, DACJullHappyHourDetail::LookupModifierDACNPC(m_hParent))));
    m_nEvasionPct = static_cast<int32_t>(DACJullHappyHourDetail::KVGetFloat(pKV, "evasion_pct", 0.0f));
}

