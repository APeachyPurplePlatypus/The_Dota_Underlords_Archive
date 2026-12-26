// src: RTTI CDAC_Modifier_* named below; str "attach_hitloc", particle names
// Modifiers that call CGameParticleManager::SetParticleControlEnt (0x725f60) and AddParticle (0x2a3a20).
#include "server_particle_control_ent_body_ltcg.cpp"
#include "../server.dll/include/dac_modifier_handles.h"

class CDAC_Modifier_HealingAura_PFX_Old : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
};

// server.dll:0x2526b0 (405 B, slot 68)
void CDAC_Modifier_HealingAura_PFX_Old::OnCreated(KeyValues* pKV)
{
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/gameplay/synergy/druids/druid_death_heal.vpcf", 1, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 1, "attach_hitloc", vec3_invalid);
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_Anessix_EnthrallSpawn : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
};

// server.dll:0x3604f0 (520 B, slot 68)
void CDAC_Modifier_Anessix_EnthrallSpawn::OnCreated(KeyValues* pKV)
{
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/underlords/anessix/anessix_enthrall_buff.vpcf", 1, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_WildAlliance_Roar_Buff : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nAttackSpeed; // +0x840 str "attack_speed"
};

// server.dll:0x313450 (545 B, slot 68)
void CDAC_Modifier_WildAlliance_Roar_Buff::OnCreated(KeyValues* pKV)
{
    m_nAttackSpeed = pKV->GetInt("attack_speed", 0);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/items2_fx/mask_of_madness.vpcf", 1, GetModifierCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_MaskOfMadness : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nLifestealPercentage; // +0x840 str "lifesteal_percentage"
    int32_t m_nAttackSpeed; // +0x844 str "attack_speed"
    int32_t m_nOffensiveAspd; // +0x848 str "offensive_aspd"
    int32_t m_nDefensiveLifesteal; // +0x84c str "defensive_lifesteal"
};

// server.dll:0x2781b0 (617 B, slot 68)
void CDAC_Modifier_MaskOfMadness::OnCreated(KeyValues* pKV)
{
    m_nLifestealPercentage = pKV->GetInt("lifesteal_percentage", 0);
    m_nAttackSpeed = pKV->GetInt("attack_speed", 0);
    m_nOffensiveAspd = pKV->GetInt("offensive_aspd", 0);
    m_nDefensiveLifesteal = pKV->GetInt("defensive_lifesteal", 0);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/items2_fx/mask_of_madness.vpcf", 1, GetModifierCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_Death_Prophet_Exorcism_Spirit : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
};

// server.dll:0x2f8d50 (641 B, slot 68)
void CDAC_Modifier_Death_Prophet_Exorcism_Spirit::OnCreated(KeyValues* pKV)
{
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_death_prophet/death_prophet_spirit_glow.vpcf", 2, GetModifierParent(this), nullptr, GetModifierCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierCaster(this), 5, "attach_hitloc", vec3_invalid);
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_Alchemist_ChemicalRage : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nAttackSpeed; // +0x840 str "attack_speed"
};

// server.dll:0x310400 (700 B, slot 68)
void CDAC_Modifier_Alchemist_ChemicalRage::OnCreated(KeyValues* pKV)
{
    m_nAttackSpeed = pKV->GetInt("attack_speed", 0);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_alchemist/alchemist_chemichalrage_effect.vpcf", 2, GetModifierCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierCaster(this), 1, nullptr, UnitOrigin(GetModifierCaster(this)));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierCaster(this), 5, "attach_ogerhead", vec3_invalid);
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_Hobgen_Supercharge_DamageReduce : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nDamageReduction; // +0x840 str "damage_reduction"
};

// server.dll:0x38ea60 (700 B, slot 68)
void CDAC_Modifier_Hobgen_Supercharge_DamageReduce::OnCreated(KeyValues* pKV)
{
    m_nDamageReduction = pKV->GetInt("damage_reduction", 0);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/underlords/hobgen/hobgen_firebreak.vpcf", 2, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_Hobgen_LetsGoCrazy : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nUnknown840;   // +0x840 not read here
    float m_flBurnBonusPct;  // +0x844 str "burn_bonus_pct"
    bool m_bUnknown848;      // +0x848 not read here
    bool m_bLetsGetNuts;     // +0x849 str "hobgen_lets_get_nuts_talent"
};

// server.dll:0x3906d0 (894 B, slot 68)
void CDAC_Modifier_Hobgen_LetsGoCrazy::OnCreated(KeyValues* pKV)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    CDAC_NPC* pCaster = GetModifierCaster(this);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/underlords/hobgen/hobgen_letsgocrazy_buff.vpcf", 2, pParent, nullptr, pCaster);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    AddParticle(nFXIndex.m_Data);
    if (CDAC_Talent* pTalent = FUN_2bfec0(GetModifierCaster(this), "hobgen_lets_get_nuts_talent")) {
        m_bLetsGetNuts = true;
        m_flBurnBonusPct = pTalent->m_pTalentKV->GetFloat("burn_bonus_pct", 0.0f);
    }
}

class CDAC_Modifier_Kaya : public CDAC_Modifier {
public:
    CModifierFunctionResult GetModifierTotal_ConstantBlock(const CModifierParams& params);

    int32_t m_nBonusSpellDamage;                  // +0x840 str "bonus_spell_damage"
    int32_t m_nOffensiveBonusSpellDamage;         // +0x844 str "offensive_bonus_spell_damage"
    int32_t m_nDefensiveOutgoingDamageIntoShell;  // +0x848 str "defensive_outgoing_damage_into_shell"
    int32_t m_nSupportBonusDebuffDuration;        // +0x84c str "support_bonus_debuff_duration"
    float m_flShell;                              // +0x850 guess: name
};

// server.dll:0x272630 (692 B, handler 109 MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK, registered by slot 69, 0x272970)
CModifierFunctionResult CDAC_Modifier_Kaya::GetModifierTotal_ConstantBlock(const CModifierParams& params)
{
    if ((params.nDamageflags & 0x20) || params.fDamage <= 0.0f || m_flShell == 0.0f || HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_abaddon/abaddon_aphotic_shield_hit.vpcf", 2, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 5, "attach_hitloc", vec3_invalid);
    GameParticleManager()->SetParticleControl(nFXIndex.m_Data, 1, Vector(90.909088f, 90.909088f, 90.909088f));
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    if (m_flShell > params.fDamage) {
        m_flShell -= params.fDamage;
        return params.fDamage;
    }
    int nBlocked = m_flShell;
    m_flShell = 0.0f;
    return nBlocked;
}
