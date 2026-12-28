// src: RTTI CDAC_Item_DagonOLD; str "particles/items_fx/dagon.vpcf"
// /GL group: the callers and bodies of server_particle_control_ent_ability_callers_ltcg.cpp with one more caller of SetParticleControlEnt (0x725f60).
// The object build of 0x239420 has 1071 B: it passes arguments that the shipped callees do not receive.
#include "server_particle_control_ent_ability_callers_ltcg.cpp"
#include "source2/dac_item_dtors.h"
#include "../server.dll/include/dac_ability_move_parent.h"

class CDAC_Item_DagonOLD : public CDAC_Item {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecDamage; // +0x578
};
static_assert(offsetof(CDAC_Item_DagonOLD, m_vecDamage) == 0x578, "m_vecDamage");

// server.dll:0x239420 (1051 B, vtable slot 245): damages the cast target
void CDAC_Item_DagonOLD::OnSpellStart()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (!pTarget)
        return;
    int32_t nDamage = GetLevelSpecialValue(m_vecDamage, m_iLevel);
    CUtlString strParticle("particles/items_fx/dagon.vpcf");
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    const char* pszParticle = strParticle.Get();
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle(pszParticle, 2, pCaster, nullptr, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetAbilityMoveParent(this), 5, "attach_attack1", UnitOrigin(GetAbilityMoveParent(this)));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, pTarget, 5, "attach_hitloc", UnitOrigin(pTarget));
    GameParticleManager()->SetParticleControl(nFXIndex.m_Data, 2, Vector(nDamage, nDamage, nDamage));
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    FUN_2b65f0(GetAbilityCaster(this), pTarget, this, nDamage, 2, 0, 0);
}
