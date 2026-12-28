// src: RTTI CDAC_Modifier_Demon_Hunter_Demon_Self_Buff; key names and the particle name are strings of the shipped function
// A caller of CDAC_Modifier::AddParticle (0x2a3a20). The shipped call does not pass bDestroyImmediately, so the body stands in the same link.
#include "server_add_particle_bodies_ltcg.cpp"
#include "../server.dll/include/i2_dac_modifier_synergy.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED // kv3.h: Vector, QAngle and Color come from the entity headers
#include "source2/dac_kv3_special_loaders.h"

static const int32_t PATTACH_ABSORIGIN_FOLLOW = 1; // src: public SDK particle_parse.h, ParticleAttachment_t

class CDAC_Modifier_Demon_Hunter_Demon_Self_Buff : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecDamageBonusPct; // +0x850 str "damage_bonus_pct"
};
static_assert(offsetof(CDAC_Modifier_Demon_Hunter_Demon_Self_Buff, m_vecDamageBonusPct) == 0x850, "m_vecDamageBonusPct");

// server.dll:0x33ef80 (414 B, slot 68)
void CDAC_Modifier_Demon_Hunter_Demon_Self_Buff::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = g_pDACGameManager->FindSynergyDefinition(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecDamageBonusPct, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xa5e8571b, "damage_bonus_pct"));
    if (GetSynergyLevelValue(m_vecDamageBonusPct, GetSynergyLevel()) <= 0)
        return;
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/gameplay/synergy/demon/demon_buff.vpcf", PATTACH_ABSORIGIN_FOLLOW, GetModifierCaster(this));
    AddParticle(nFXIndex.m_Data);
}
