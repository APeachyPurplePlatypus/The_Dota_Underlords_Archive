// src: RTTI CDAC_Modifier_Elves_StartInvisible (CDAC_Modifier vtable slot 71 OnDestroy);
//      str "particles/units/heroes/hero_bounty_hunter/bounty_hunter_windwalk_end.vpcf".
// One-shot windwalk-end particle on the parent when the starting invisibility ends.
// Recipe: --toolset 14.29 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast

#include "include/w184_dac_entity_lookup.h"
#include "../../include/source2/server_dac_particlemgr.h"

class CDAC_Modifier_Elves_StartInvisible : public CDAC_Modifier {
public:
    void OnDestroy() override;
};

// server.dll:0x243aa0 (199 B)
void CDAC_Modifier_Elves_StartInvisible::OnDestroy()
{
    CDAC_ParticleManager* pParticles = g_pDACParticleManager;
    pParticles->ReleaseParticleIndex(pParticles->CreateParticle(
        "particles/units/heroes/hero_bounty_hunter/bounty_hunter_windwalk_end.vpcf", 1, GetModifierParent(this)));
}
