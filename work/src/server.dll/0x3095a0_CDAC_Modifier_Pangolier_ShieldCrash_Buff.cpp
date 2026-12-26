// src: RTTI CDAC_Modifier_Pangolier_ShieldCrash_Buff; str "particles/units/heroes/hero_pangolier/pangolier_tailthump_shield_impact.vpcf".
// Modifier-function handler: plays the shield impact particle on the parent, sized by the incoming damage.
// Recipe: --toolset 14.29 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast

#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_particlemgr.h"

class CDAC_Modifier_Pangolier_ShieldCrash_Buff : public CDAC_Modifier {
public:
    CModifierFunctionResult FUN_3095a0(const CModifierParams& params);
};

// server.dll:0x3095a0 (281 B)
CModifierFunctionResult CDAC_Modifier_Pangolier_ShieldCrash_Buff::FUN_3095a0(const CModifierParams& params)
{
    ParticleIndex_t nFXIndex = g_pDACParticleManager->CreateParticle(
        "particles/units/heroes/hero_pangolier/pangolier_tailthump_shield_impact.vpcf", 1, GetModifierParent(this));
    Vector vecDamage = { params.fDamage, 0.0f, 0.0f };
    g_pDACParticleManager->SetParticleControl(nFXIndex.m_Data, 1, vecDamage);
    g_pDACParticleManager->ReleaseParticleIndex(nFXIndex);
    return 0.0f;
}
