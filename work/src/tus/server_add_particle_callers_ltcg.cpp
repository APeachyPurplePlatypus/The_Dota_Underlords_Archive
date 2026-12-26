// src: RTTI CDAC_Modifier_UpgradedRank, CDAC_Modifier_Synergy_DemonHunter_DemonBuff; str "particles/gameplay/synergy/druids/druids.vpcf"
// The two simplest callers of CDAC_Modifier::AddParticle.
#include "server_add_particle_bodies_ltcg.cpp"
#include "../server.dll/include/i2_dac_modifier_synergy.h"

class CDAC_Modifier_UpgradedRank : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
};

// server.dll:0x29cb80 (224 B, slot 68)
void CDAC_Modifier_UpgradedRank::OnCreated(KeyValues* pKV)
{
    AddParticle(GameParticleManager()->CreateParticle("particles/gameplay/synergy/druids/druids.vpcf", 1, GetModifierCaster(this)).m_Data);
}

class CDAC_Modifier_Synergy_DemonHunter_DemonBuff : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecDamageBonusPct; // +0x850 str "damage_bonus_pct"
    CModifierFunctionResult OnCombatStart(const CModifierParams& params);
};

// server.dll:0x339520 (257 B, handler 216 MODIFIER_EVENT_ON_COMBAT_START, registered by 0x339460)
CModifierFunctionResult CDAC_Modifier_Synergy_DemonHunter_DemonBuff::OnCombatStart(const CModifierParams& params)
{
    AddParticle(GameParticleManager()->CreateParticle("particles/gameplay/synergy/demon/demon_buff.vpcf", 1, GetModifierCaster(this)).m_Data);
    return 0.0f;
}
