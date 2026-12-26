// src: RTTI CDAC_Modifier_SheepStick_Debuff (server.dll vtable slot 71 = OnDestroy);
//      str "particles/items_fx/item_sheepstick.vpcf".
// One-shot particle on the modifier's parent when the hex debuff ends.
// Recipe: --toolset 14.29 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast

#include "include/w184_dac_entity_lookup.h"
#include "../../include/source2/server_dac_particlemgr.h"

class CDAC_Modifier_SheepStick_Debuff : public CDAC_Modifier {
public:
    void OnDestroy() override;
};

// server.dll:0x24e570 (199 B)
void CDAC_Modifier_SheepStick_Debuff::OnDestroy()
{
    CDAC_ParticleManager* pParticles = g_pDACParticleManager;
    pParticles->ReleaseParticleIndex(pParticles->CreateParticle(
        "particles/items_fx/item_sheepstick.vpcf", 1, GetModifierParent(this)));
}
