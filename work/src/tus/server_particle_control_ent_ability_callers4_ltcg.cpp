// src: schema CDAC_Ogre_Magi_Bloodlust, RTTI CDAC_Ability_Windrunner_Powershot, CDAC_Ability_Slark_DarkPact; modifier, key, particle and sound names
// Fourth group of abilities that call CGameParticleManager::SetParticleControlEnt (0x725f60).
#include "server_particle_control_ent_body_ltcg.cpp"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "../server.dll/include/dac_ability_owner_handles.h"

// Members from the keys they are written to
class CDAC_Ogre_Magi_Bloodlust : public CDAC_Ability {
public:
    void ApplyBloodlust(CDAC_NPC* pTarget); // guess: name, as in the source of its caller 0x108240

    CUtlVector<int32_t> m_vecModelScale;         // +0x538
    CUtlVector<int32_t> m_vecBonusMovementSpeed; // +0x550
    CUtlVector<int32_t> m_vecBonusAttackSpeed;   // +0x568
    CUtlVector<int32_t> m_vecSelfBonus;          // +0x580
    CUtlVector<float> m_vecDuration;             // +0x598
    CUtlVector<int32_t> m_vecMulticastChance;    // +0x5b0
};
static_assert(offsetof(CDAC_Ogre_Magi_Bloodlust, m_vecDuration) == 0x598, "m_vecDuration");

// server.dll:0x1084a0 (1788 B)
void CDAC_Ogre_Magi_Bloodlust::ApplyBloodlust(CDAC_NPC* pTarget)
{
    KeyValues kv("ogre_magi_bloodlust");
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    kv.SetInt("bonus_movement_speed", GetLevelSpecialValue(m_vecBonusMovementSpeed, m_iLevel));
    kv.SetInt("bonus_attack_speed", GetLevelSpecialValue(m_vecBonusAttackSpeed, m_iLevel));
    kv.SetInt("self_bonus", GetLevelSpecialValue(m_vecSelfBonus, m_iLevel));
    kv.SetInt("modelscale", GetLevelSpecialValue(m_vecModelScale, m_iLevel));
    pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_ogre_magi_bloodlust", &kv, false);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_OgreMagi.Bloodlust.Target", nullptr, false);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_ogre_magi/ogre_magi_bloodlust_cast.vpcf", 2, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetAbilityCaster(this), 5, "attach_attack1", UnitOrigin(GetAbilityCaster(this)));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetAbilityCaster(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 2, pTarget, 5, "attach_hitloc", UnitOrigin(pTarget));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 3, pTarget, 1, nullptr, vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
}

class CDAC_Ability_Windrunner_Powershot : public CDAC_Ability {
public:
    void OnAbilityPhaseStart() override;

    int32_t m_iProjectile;            // +0x538 schema, as the next three
    ParticleIndex_t m_nFXIndex;       // +0x53c
    float m_flPower;                  // +0x540
    float m_flChannelingPower;        // +0x544
    CUtlVector<int32_t> m_vecUnread[5]; // +0x548 ability values, not read here
    CUtlVector<int32_t> m_vecEvasion; // +0x5c0
    CUtlVector<float> m_vecDuration;  // +0x5d8
};
static_assert(offsetof(CDAC_Ability_Windrunner_Powershot, m_vecEvasion) == 0x5c0, "m_vecEvasion");

// server.dll:0x1234a0 (1810 B, slot 243)
void CDAC_Ability_Windrunner_Powershot::OnAbilityPhaseStart()
{
    m_nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_windrunner/windrunner_spell_powershot_channel.vpcf", 2, GetOwnerUnit(this), nullptr, GetOwnerUnit(this));
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 0, GetOwnerUnit(this), 5, "bow_mid1", UnitOrigin(GetOwnerUnit(this)));
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 1, GetOwnerUnit(this), 1, nullptr, vec3_invalid);
    DACGameRules()->EmitSoundOnUnit(GetOwnerUnit(this), true, "Ability.PowershotPull", nullptr, false);
    m_flChannelingPower = 1.0f;
    if (DACGameRules()->m_pGameMode->AreThreeStarAbilitiesEnabled() && GetOwnerUnit(this)->m_nRank == 3) {
        KeyValues kv("modifier_winrunner_3star");
        kv.AddInt("evasion", GetLevelSpecialValue(m_vecEvasion, m_iLevel));
        kv.AddFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
        GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_windrunner_3star", &kv, false);
    }
}

// Members from the keys they are written to
class CDAC_Ability_Slark_DarkPact : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<float> m_vecDuration;      // +0x538
    CUtlVector<int32_t> m_vecRadius;      // +0x550
    CUtlVector<int32_t> m_vecTotalDamage; // +0x568
    CUtlVector<int32_t> m_vecTotalPulses; // +0x580
    CUtlVector<int32_t> m_vecSelfHarmPct; // +0x598
    CUtlVector<float> m_vecPulseInterval; // +0x5b0
};

// server.dll:0xe77a0 (1948 B, slot 245)
void CDAC_Ability_Slark_DarkPact::OnSpellStart()
{
    KeyValues kv("modifier_slark_dark_pact");
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    kv.SetFloat("pulse_interval", GetLevelSpecialValue(m_vecPulseInterval, m_iLevel));
    kv.SetInt("radius", GetLevelSpecialValue(m_vecRadius, m_iLevel));
    kv.SetInt("total_damage", GetLevelSpecialValue(m_vecTotalDamage, m_iLevel));
    kv.SetInt("total_pulses", GetLevelSpecialValue(m_vecTotalPulses, m_iLevel));
    kv.SetInt("self_harm_pct", GetLevelSpecialValue(m_vecSelfHarmPct, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_slark_dark_pact", &kv, false);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_slark/slark_dark_pact_start.vpcf", 2, GetOwnerUnit(this), nullptr, GetOwnerUnit(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetOwnerUnit(this), 5, "attach_hitloc", UnitOrigin(GetOwnerUnit(this)));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetOwnerUnit(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    DACGameRules()->EmitSoundOnUnit(GetOwnerUnit(this), true, "Hero_Slark.DarkPact.PreCast", nullptr, false);
}
