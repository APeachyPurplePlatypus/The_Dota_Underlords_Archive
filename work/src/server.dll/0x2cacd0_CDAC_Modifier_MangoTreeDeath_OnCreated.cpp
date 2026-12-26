// src: RTTI CDAC_Modifier_MangoTreeDeath (vtable slot 68 = 0x2cacd0, 578 B);
//      str "particles/world_destruction_fx/tree_destroy.vpcf", "Item.MangoTree.Destroy".
#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "include/dac_modifier_handles.h"
#include "source2/server_dac_particlemgr.h"
#include "source2/server_dac_combat_sound.h"

class CDAC_Modifier_MangoTreeDeath : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // slot 68, server.dll:0x2cacd0
};

void CDAC_Modifier_MangoTreeDeath::OnCreated(KeyValues* pKV)
{
    CDAC_ParticleManager* pParticles = g_pDACParticleManager;
    pParticles->ReleaseParticleIndex(pParticles->CreateParticle(CDACParticleCreateInfo(
        "particles/world_destruction_fx/tree_destroy.vpcf", 0, GetParentUnit(this), nullptr, GetParentUnit(this))));
    RecordSoundEvent(GetModifierParent(this), "Item.MangoTree.Destroy");
}
