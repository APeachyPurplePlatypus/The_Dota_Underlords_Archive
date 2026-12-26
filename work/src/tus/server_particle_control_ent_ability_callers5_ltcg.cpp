// src: RTTI CDAC_Thunder_Lizard_Bloodlust, CDAC_ArcWarden_MagneticField, CDAC_Ability_Treant_LeechSeed; modifier, key, particle and sound names
// Fifth group of abilities that call CGameParticleManager::SetParticleControlEnt (0x725f60).
#include "server_particle_control_ent_body_ltcg.cpp"
#include "source2/dac_npc_modifiers.h"
#include "source2/entity_handle_set.h"
#include "source2/server_dac_ability_cast.h"
#include "../server.dll/include/dac_ability_owner_handles.h"

// Members as in dac_ability_lists.h, here and below
class CDAC_Thunder_Lizard_Bloodlust : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecModelscale;          // +0x538
    CUtlVector<int32_t> m_vecBonusMovementSpeed;  // +0x550
    CUtlVector<int32_t> m_vecBonusAttackSpeed;    // +0x568
    CUtlVector<int32_t> m_vecSelfBonus;           // +0x580
    CUtlVector<float> m_vecDuration;              // +0x598
};

// server.dll:0x139ab0 (1908 B, slot 245). As the bloodlust of Ogre Magi (0x1084a0), on the cast target.
void CDAC_Thunder_Lizard_Bloodlust::OnSpellStart()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (pTarget) {
        KeyValues kv("thunder_lizard_bloodlust");
        kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
        kv.SetInt("bonus_movement_speed", GetLevelSpecialValue(m_vecBonusMovementSpeed, m_iLevel));
        kv.SetInt("bonus_attack_speed", GetLevelSpecialValue(m_vecBonusAttackSpeed, m_iLevel));
        kv.SetInt("self_bonus", GetLevelSpecialValue(m_vecSelfBonus, m_iLevel));
        kv.SetInt("modelscale", GetLevelSpecialValue(m_vecModelscale, m_iLevel));
        pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_thunder_lizard_bloodlust", &kv, false);
        DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_OgreMagi.Bloodlust.Target", nullptr, false);
        ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_ogre_magi/ogre_magi_bloodlust_cast.vpcf", 2, GetAbilityCaster(this));
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetAbilityCaster(this), 5, "attach_attack1", UnitOrigin(GetAbilityCaster(this)));
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetAbilityCaster(this), 1, nullptr, vec3_invalid);
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 2, pTarget, 5, "attach_hitloc", UnitOrigin(pTarget));
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 3, pTarget, 1, nullptr, vec3_invalid);
        GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    }
}

class CDAC_ArcWarden_MagneticField : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecEvasionChance;    // +0x538
    CUtlVector<int32_t> m_vecBonusAttackSpeed; // +0x550
    CUtlVector<float> m_vecDuration;           // +0x568
};

// server.dll:0x1321a0 (1943 B, slot 245)
void CDAC_ArcWarden_MagneticField::OnSpellStart()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (pTarget) {
        KeyValues kv("modifier_arc_warden_magnetic_field");
        kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
        kv.SetInt("evasion_chance", GetLevelSpecialValue(m_vecEvasionChance, m_iLevel));
        kv.SetInt("bonus_attack_speed", GetLevelSpecialValue(m_vecBonusAttackSpeed, m_iLevel));
        pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_arc_warden_magnetic_field_aura", &kv, false);
        DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_ArcWarden.MagneticField.Cast", nullptr, false);
        ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_arc_warden/arc_warden_magnetic_cast.vpcf", 2, GetAbilityCaster(this));
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetAbilityCaster(this), 0, nullptr, vec3_invalid);
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetAbilityCaster(this), 5, "attach_attack1", UnitOrigin(GetAbilityCaster(this)));
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 2, GetAbilityCaster(this), 5, "attach_attack2", UnitOrigin(GetAbilityCaster(this)));
        GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    }
}

class CDAC_Ability_Treant_LeechSeed : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<float> m_vecDamageInterval;     // +0x538
    CUtlVector<float> m_vecDuration;           // +0x550
    CUtlVector<int32_t> m_vecLeechDamage;      // +0x568
    CUtlVector<int32_t> m_vecMovementSlow;     // +0x580
    CUtlVector<int32_t> m_vecRadius;           // +0x598
    CUtlVector<int32_t> m_vecProjectileSpeed;  // +0x5b0
};

// server.dll:0x113c70 (1960 B, slot 245). Takes a new target when the first one is no longer possible.
void CDAC_Ability_Treant_LeechSeed::OnSpellStart()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (!pTarget)
        return;
    if (!CanCastOnTarget(pTarget)) {
        SetHandleFromEntity(m_hCastTarget, static_cast<CBaseEntity*>(FindBestTarget()));
        pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
        if (!pTarget)
            return;
    }
    KeyValues kv("modifier_treant_leech_seed");
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    kv.SetFloat("damage_interval", GetLevelSpecialValue(m_vecDamageInterval, m_iLevel));
    kv.SetInt("leech_damage", GetLevelSpecialValue(m_vecLeechDamage, m_iLevel));
    kv.SetInt("movement_slow", GetLevelSpecialValue(m_vecMovementSlow, m_iLevel));
    kv.SetInt("radius", GetLevelSpecialValue(m_vecRadius, m_iLevel));
    kv.SetInt("projectile_speed", GetLevelSpecialValue(m_vecProjectileSpeed, m_iLevel));
    pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_treant_leech_seed", &kv, true);
    DACGameRules()->EmitSoundOnUnit(pTarget, true, "Hero_Treant.LeechSeed.Target", nullptr, false);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Treant.LeechSeed.Cast", nullptr, false);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_treant/treant_leech_seed.vpcf", 2, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetAbilityCaster(this), 5, "attach_attack1", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 2, GetAbilityCaster(this), 0, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, pTarget, 5, "attach_hitloc", vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
}
