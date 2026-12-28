// src: RTTI CDAC_Modifier_ArcWarden_Clone; particle and value names below
// A modifier whose effects call SetParticleControlEnt (0x725f60) and SetParticleControl (0x723500).
#include "server_particle_control_callers_ltcg.cpp"

class CDAC_Modifier_ArcWarden_Clone : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nCloneDamageReduction; // +0x840 str "clone_dmg_reduction"
    int32_t m_nCloneManaPctLossPer;  // +0x844 str "clone_mana_pct_loss_per"
};
static_assert(offsetof(CDAC_Modifier_ArcWarden_Clone, m_nCloneManaPctLossPer) == 0x844, "m_nCloneManaPctLossPer");

// server.dll:0x134810 (1597 B, vtable slot 68)
void CDAC_Modifier_ArcWarden_Clone::OnCreated(KeyValues* pKV)
{
    m_nCloneDamageReduction = pKV->GetInt("clone_dmg_reduction");
    m_nCloneManaPctLossPer = pKV->GetInt("clone_mana_pct_loss_per");

    ParticleIndex_t nBuffFX = GameParticleManager()->CreateParticle("particles/units/heroes/hero_arc_warden/arc_warden_tempest_buff.vpcf", 2, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nBuffFX, 0, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    GameParticleManager()->SetParticleControlEnt(nBuffFX, 1, GetModifierParent(this), 1, nullptr, vec3_invalid);
    AddParticle(nBuffFX.m_Data);

    ParticleIndex_t nEyesFX = GameParticleManager()->CreateParticle("particles/units/heroes/hero_arc_warden/arc_warden_tempest_eyes.vpcf", 2, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nEyesFX, 0, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    GameParticleManager()->SetParticleControlEnt(nEyesFX, 1, GetModifierParent(this), 5, "attach_head", UnitOrigin(GetModifierParent(this)));
    GameParticleManager()->SetParticleControlEnt(nEyesFX, 2, GetModifierParent(this), 1, nullptr, vec3_invalid);
    AddParticle(nEyesFX.m_Data);
}
