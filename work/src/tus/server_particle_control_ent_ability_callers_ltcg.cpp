// src: RTTI CDAC_Ability_* and CDAC_Item_* named below; str "attach_hitloc", "attach_attack1", "attach_attack2", particle and sound names
// Abilities and items that call CGameParticleManager::SetParticleControlEnt (0x725f60).
#include "server_particle_control_ent_body_ltcg.cpp"
#include "source2/server_dac_ability_cast.h"
#include "source2/dac_item_dtors.h"
#include "../server.dll/include/dac_ability_move_parent.h"
#include "../server.dll/include/dac_ability_owner_handles.h"
#include "../server.dll/include/dac_modifier_handles.h"

class CDAC_Ability_Luna_Eclipse : public CDAC_Ability {
public:
    void OnAbilityPhaseStart() override;
};

// server.dll:0x174300 (447 B, slot 243)
void CDAC_Ability_Luna_Eclipse::OnAbilityPhaseStart()
{
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_luna/luna_eclipse_precast.vpcf", 2, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetAbilityCaster(this), 5, "attach_attack1", vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
}

class CDAC_Ability_KeeperOfTheLight_Illuminate : public CDAC_Ability {
public:
    void OnAbilityPhaseStart() override;

    CUtlVector<int32_t> m_vecUnread[5]; // +0x538 ability values, not read here
    float m_fPower;                     // +0x5b0 schema, as the next three
    int32_t m_iProjectile;              // +0x5b4
    ParticleIndex_t m_nFXIndex;         // +0x5b8
    int32_t m_nFXIndexB;                // +0x5bc
};
static_assert(offsetof(CDAC_Ability_KeeperOfTheLight_Illuminate, m_nFXIndex) == 0x5b8, "m_nFXIndex");

// server.dll:0x0f04c0 (708 B, slot 243)
void CDAC_Ability_KeeperOfTheLight_Illuminate::OnAbilityPhaseStart()
{
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_KeeperOfTheLight.Illuminate.Charge", nullptr, false);
    m_nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_keeper_of_the_light/keeper_of_the_light_illuminate_charge.vpcf", 2, GetOwnerUnit(this), nullptr, GetOwnerUnit(this));
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 0, GetAbilityCaster(this), 5, "attach_attack1", vec3_invalid);
    m_fPower = 1.0f;
}

class CDAC_Ability_Magnus_3star : public CDAC_Ability {
public:
    void OnAbilityPhaseStart() override;

    CUtlVector<int32_t> m_vecDamage;
    CUtlVector<float> m_vecDuration;
    CUtlVector<int32_t> m_vecRadius;
    ParticleIndex_t m_nFXIndex; // +0x580 schema
};
static_assert(offsetof(CDAC_Ability_Magnus_3star, m_nFXIndex) == 0x580, "m_nFXIndex");

// server.dll:0x17c0a0 (720 B, slot 243)
void CDAC_Ability_Magnus_3star::OnAbilityPhaseStart()
{
    if (m_nFXIndex.m_Data != -1)
        GameParticleManager()->DestroyParticle(m_nFXIndex, true);
    m_nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_magnataur/magnataur_reverse_polarity.vpcf", 2, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 3, GetAbilityCaster(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControl(m_nFXIndex.m_Data, 1, Vector(410.0f, 0.0f, 0.0f));
    GameParticleManager()->SetParticleControl(m_nFXIndex.m_Data, 2, Vector(GetEffectiveCastPoint(), 0.0f, 0.0f));
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Magnataur.ReversePolarity.Anim", nullptr, false);
}

class CDAC_Ability_Windrunner_Powershot : public CDAC_Ability {
public:
    bool OnProjectileHit(const DACProjectileHitInfo_t& info) override;

    int32_t m_iProjectile;                     // +0x538 schema, as the next three
    int32_t m_nFXIndex;                        // +0x53c
    float m_flPower;                           // +0x540
    float m_flChannelingPower;                 // +0x544
    CUtlVector<int32_t> m_vecDamage;           // +0x548 guess: name
    CUtlVector<int32_t> m_vecUnread[3];        // +0x560 ability values, not read here
    CUtlVector<float> m_vecDamageReduction;    // +0x5a8 guess: name
};
static_assert(offsetof(CDAC_Ability_Windrunner_Powershot, m_vecDamageReduction) == 0x5a8, "m_vecDamageReduction");

// server.dll:0x124240 (934 B, slot 255)
bool CDAC_Ability_Windrunner_Powershot::OnProjectileHit(const DACProjectileHitInfo_t& info)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(info.m_hTarget));
    if (pTarget) {
        float flDamage = GetLevelSpecialValue(m_vecDamage, m_iLevel) * m_flPower * m_flChannelingPower;
        FUN_2b65f0(GetAbilityCaster(this), pTarget, this, flDamage, 2, 0, 0);
        m_flPower *= 1.0f - GetLevelSpecialValue(m_vecDamageReduction, m_iLevel) * 0.01f;
        ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_windrunner/windrunner_powershot_dmg.vpcf", 2, pTarget, nullptr, GetAbilityCaster(this));
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, pTarget, 5, "attach_hitloc", UnitOrigin(pTarget));
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, pTarget, 1, nullptr, vec3_invalid);
        GameParticleManager()->ReleaseParticleIndex(nFXIndex);
        DACGameRules()->EmitSoundOnUnit(pTarget, true, "Hero_Windrunner.PowershotDamage", nullptr, false);
    }
    return false;
}

void FUN_2b4580(CDAC_NPC* pUnit, float flMana); // src: server.dll:0x2b4580, gives mana (as in 0x235280)

class CDAC_Item_BlinkDaggerOld : public CDAC_Item {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecManaGain; // +0x578
};
static_assert(offsetof(CDAC_Item_BlinkDaggerOld, m_vecManaGain) == 0x578, "m_vecManaGain");

// server.dll:0x237d70 (972 B, slot 245)
void CDAC_Item_BlinkDaggerOld::OnSpellStart()
{
    Vector vecPosition = m_vCastPosition;
    GetAbilityCaster(this)->ClearCurrentEnemy();
    GetAbilityCaster(this)->Teleport(&vecPosition, nullptr, nullptr);
    FUN_2b4580(GetAbilityCaster(this), GetLevelSpecialValue(m_vecManaGain, m_iLevel));
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/items/blink_dagger/blink_dagger_end.vpcf", 1, GetAbilityMoveParent(this), nullptr, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetAbilityCaster(this), 5, "attach_hitloc", vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
}
