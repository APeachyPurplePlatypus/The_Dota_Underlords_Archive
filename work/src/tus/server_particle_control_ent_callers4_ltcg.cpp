// src: RTTI CDAC_Modifier_* and CDAC_Ability_* named below; key names, particle names, attachment names, sound names
// Fourth group of functions that call CGameParticleManager::SetParticleControlEnt (0x725f60) and CDAC_Modifier::AddParticle (0x2a3a20).
#include "server_particle_control_ent_body_ltcg.cpp"
#include "source2/server_dac_ability_cast.h"
#include "../server.dll/include/dac_ability_owner_handles.h"
#include "../server.dll/include/dac_modifier_handles.h"
#include "../server.dll/include/i2_dac_modifier_synergy.h"

// guess: member names, taken from the keys
class CDAC_Modifier_Spectre_SpectralDagger_Buff : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nBonusMovePct;     // +0x840
    int32_t m_nBonusAttackSpeed; // +0x844
    CDAC_NPC* m_pTarget;         // +0x848
};

// server.dll:0x30b8b0 (512 B, slot 68)
void CDAC_Modifier_Spectre_SpectralDagger_Buff::OnCreated(KeyValues* pKV)
{
    m_nBonusMovePct = pKV->GetInt("bonus_move_pct");
    m_nBonusAttackSpeed = pKV->GetInt("bonus_aspd");
    m_pTarget = ToDACNPC(static_cast<CBaseEntity*>(pKV->GetPtr("target")));
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_spectre/spectre_shadow_path_owner.vpcf", 2, GetModifierCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 1, nullptr, vec3_invalid);
    AddParticle(nFXIndex.m_Data);
    m_flThinkInterval = 0.125f;
    m_flThinkTimeAccumulator = 0.0f;
    OnIntervalThink();
}

class CDAC_Modifier_Wisp_Relocate_Channel : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
};

// server.dll:0x153d80 (560 B, slot 68)
void CDAC_Modifier_Wisp_Relocate_Channel::OnCreated(KeyValues* pKV)
{
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_wisp/wisp_relocate_channel.vpcf", 2, GetModifierCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierCaster(this), 5, "attach_hitloc", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierCaster(this), 1, nullptr, vec3_invalid);
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_Storm_Spirit_Ball_Lightning : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
};

// server.dll:0x15f270 (560 B, slot 68)
void CDAC_Modifier_Storm_Spirit_Ball_Lightning::OnCreated(KeyValues* pKV)
{
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_stormspirit/stormspirit_ball_lightning.vpcf", 2, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 5, "attach_hitloc", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 1, nullptr, vec3_invalid);
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_RadianceOld_Debuff : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nAuraDamage; // +0x840
};

// server.dll:0x23faf0 (565 B, slot 68). As in the newer 0x284260, an invisible caster does not show where the effect comes from.
void CDAC_Modifier_RadianceOld_Debuff::OnCreated(KeyValues* pKV)
{
    m_nAuraDamage = pKV->GetInt("aura_damage");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/items2_fx/radiance.vpcf", 1, GetModifierParent(this));
    if (HasModifierState(GetModifierCaster(this), MODIFIER_STATE_INVISIBLE))
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 1, nullptr, vec3_invalid);
    else
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierCaster(this), 1, nullptr, vec3_invalid);
    AddParticle(nFXIndex.m_Data);
    m_flThinkInterval = 1.0f;
    m_flThinkTimeAccumulator = 0.0f;
}

class CDAC_Modifier_AeonDiskBuff : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nSupportExplosiveRadius; // +0x840
    int32_t m_nUnread844;              // +0x844 not accessed here
    int32_t m_nMaxDamage;              // +0x848
};

// server.dll:0x223260 (569 B, slot 68)
void CDAC_Modifier_AeonDiskBuff::OnCreated(KeyValues* pKV)
{
    m_nSupportExplosiveRadius = pKV->GetInt("support_explosive_radius");
    m_nMaxDamage = pKV->GetInt("max_damage");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/items4_fx/combo_breaker_buff.vpcf", 1, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_MaskOfMadnessOld : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nLifestealPercentage; // +0x840
    int32_t m_nAttackSpeed;         // +0x844
};

// server.dll:0x238350 (569 B, slot 68)
void CDAC_Modifier_MaskOfMadnessOld::OnCreated(KeyValues* pKV)
{
    m_nLifestealPercentage = pKV->GetInt("lifesteal_percentage");
    m_nAttackSpeed = pKV->GetInt("attack_speed");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/items2_fx/mask_of_madness.vpcf", 1, GetModifierCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_RadianceOld : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nAttackDamage; // +0x840
    int32_t m_nRadius;       // +0x844
    int32_t m_nAuraDamage;   // +0x848
};

// server.dll:0x23f7f0 (593 B, slot 68)
void CDAC_Modifier_RadianceOld::OnCreated(KeyValues* pKV)
{
    m_nAttackDamage = pKV->GetInt("attack_damage");
    m_nRadius = pKV->GetInt("radius");
    m_nAuraDamage = pKV->GetInt("aura_damage");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/items2_fx/radiance_owner.vpcf", 1, GetModifierCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    AddParticle(nFXIndex.m_Data);
}

class CDAC_Modifier_Synergy_Knight_Buff : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nPhysicalReduction; // +0x850
    int32_t m_nMagicalReduction;  // +0x854
};

// server.dll:0x2f3ee0 (609 B, slot 68)
void CDAC_Modifier_Synergy_Knight_Buff::OnCreated(KeyValues* pKV)
{
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_pangolier/pangolier_tailthump_buff.vpcf", GetEffectAttachType(), GetModifierParent(this), nullptr, GetModifierCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierCaster(this), 1, nullptr, vec3_invalid);
    AddParticle(nFXIndex.m_Data, false, false, -1, false, ShouldUseOverheadOffset());
    m_nPhysicalReduction = pKV->GetInt("physical_reduction");
    m_nMagicalReduction = pKV->GetInt("magical_reduction");
    m_flThinkInterval = gpGlobals->m_flTickInterval;
    m_flThinkTimeAccumulator = 0.0f;
}

class CDAC_Modifier_Medusa_StoneGaze_Slow : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nSlow; // +0x840
};

// server.dll:0x111a60 (706 B, slot 68)
void CDAC_Modifier_Medusa_StoneGaze_Slow::OnCreated(KeyValues* pKV)
{
    m_nSlow = pKV->GetInt("slow");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_medusa/medusa_stone_gaze_debuff.vpcf", 3, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierCaster(this), 1, nullptr, vec3_invalid);
    AddParticle(nFXIndex.m_Data);
    DACGameRules()->EmitSoundOnUnit(GetModifierParent(this), true, "Hero_Medusa.StoneGaze.Target", nullptr, false);
}

class CDAC_Modifier_Medusa_StoneGaze_Stone : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nBonusPhysicalDamage; // +0x840
};

// server.dll:0x113170 (706 B, slot 68)
void CDAC_Modifier_Medusa_StoneGaze_Stone::OnCreated(KeyValues* pKV)
{
    m_nBonusPhysicalDamage = pKV->GetInt("bonus_physical_damage");
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_medusa/medusa_stone_gaze_debuff_stoned.vpcf", 3, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierCaster(this), 1, nullptr, vec3_invalid);
    AddParticle(nFXIndex.m_Data);
    DACGameRules()->EmitSoundOnUnit(GetModifierParent(this), true, "Hero_Medusa.StoneGaze.Stun", nullptr, false);
}

class CDAC_Ability_WraithKing_WraithfireBlast : public CDAC_Ability {
public:
    void OnAbilityPhaseStart() override;

    ParticleIndex_t m_nWarmupParticle; // +0x538 guess: name
};

// server.dll:0x3021d0 (545 B, slot 243)
void CDAC_Ability_WraithKing_WraithfireBlast::OnAbilityPhaseStart()
{
    m_nWarmupParticle = GameParticleManager()->CreateParticle("particles/units/heroes/hero_skeletonking/skeletonking_hellfireblast_warmup.vpcf", 2, GetOwnerUnit(this), nullptr, GetOwnerUnit(this));
    GameParticleManager()->SetParticleControlEnt(m_nWarmupParticle, 0, GetAbilityCaster(this), 5, "attach_attack2", vec3_invalid);
}
