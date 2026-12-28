// src: RTTI CDAC_ProjectileManager and the abilities named below; particle, sound and attachment names
// CreateTrackingProjectile (0x2ef230) with abilities that call it. The shipped calls do not pass the manager, a global object: they were compiled with
// the body known, as in this link. Its own calls of SetParticleControlEnt (0x725f60) need the body of that function in the same way.
// 0x2ef230 does not match: 1851 B, the shipped code reads g_pEntityList after the entry index in each lookup, ours before it.
#include "server_particle_control_ent_body_ltcg.cpp"
#include "source2/server_dac_ability_cast.h"
#include "../server.dll/include/dac_ability_owner_handles.h"
#include "../server.dll/include/dac_modifier_handles.h"
#include "../server.dll/include/dac_particle_untracked.h"
#include "../server.dll/include/dac_particle_control_value.h"
#include "../server.dll/include/dac_projectile_manager.h"
#include "source2/entity_handle_set.h"

CDAC_ProjectileManager g_DACProjectileManager; // src: server.dll:0x11f0cd0

void ParticleManager_MarkProjectileParticle(CGameParticleManager* pManager, int32_t nIndex); // server.dll:0x725d20 guess: name

// server.dll:0x2ef230 (1870 B). Tracking projectiles have bit 30 set in their ID.
int32_t CDAC_ProjectileManager::CreateTrackingProjectile(const DACTrackingProjectileInfo_t& info)
{
    const int32_t k_nTrackingProjectileFlag = 1 << 30;
    if (info.m_bReplaceExisting) {
        for (int i = 0; i < m_vecTracking.Count(); ++i) {
            DACTrackingProjectile* pPrevious = m_vecTracking[i];
            if (EntityOfHandle(pPrevious->m_hAbility) == info.m_pAbility)
                pPrevious->m_hAbility = CEntityHandle();
        }
    }

    DACTrackingProjectile* pProjectile = new DACTrackingProjectile;
    pProjectile->m_vecPosition = info.m_vecOrigin;
    if (IdentityOfHandle(info.m_hSource))
        pProjectile->m_vecPosition = EntityOfHandle(info.m_hSource)->m_pGameSceneNode->GetAbsOrigin();
    pProjectile->m_nSpeed = info.m_nSpeed;
    pProjectile->m_hTarget = info.m_hTarget;
    pProjectile->m_vecTargetPosition = IdentityOfHandle(info.m_hTarget) ? EntityOfHandle(info.m_hTarget)->m_pGameSceneNode->GetAbsOrigin() : info.m_vecTargetPosition;
    pProjectile->m_pAttackRecord = info.m_pAttackRecord;
    SetHandlePartsFromEntity(pProjectile->m_hAbility, info.m_pAbility);
    pProjectile->m_pExtraData = info.m_pExtraData ? info.m_pExtraData->MakeCopy() : nullptr;
    pProjectile->m_bDodgeable = info.m_bDodgeable;
    pProjectile->m_bAttack = info.m_bAttack;
    pProjectile->m_bDodged = false;
    pProjectile->m_bProvidesVision = info.m_bProvidesVision;
    pProjectile->m_nVisionRadius = info.m_nVisionRadius;
    pProjectile->m_nVisionTeam = info.m_nVisionTeam;
    pProjectile->m_hSource = info.m_hSource;
    pProjectile->m_nID = m_nNextProjectileID | k_nTrackingProjectileFlag;
    pProjectile->m_nFXIndex = ParticleIndex_t();

    if (info.m_pszEffectName && info.m_pszEffectName[0]) {
        pProjectile->m_nFXIndex = GameParticleManager()->CreateParticle(info.m_pszEffectName, 2, EntityOfHandle(info.m_hTarget));
        if (IdentityOfHandle(info.m_hSource)) {
            GameParticleManager()->SetParticleControlEnt(pProjectile->m_nFXIndex, 0, EntityOfHandle(info.m_hSource), 4, "attach_attack1", vec3_invalid);
            GameParticleManager()->SetParticleControlEnt(pProjectile->m_nFXIndex, 9, EntityOfHandle(info.m_hSource), 4, "attach_attack1", vec3_invalid);
        } else {
            SetParticleControlUntracked(pProjectile->m_nFXIndex.m_Data, 0, pProjectile->m_vecPosition);
            SetParticleControlUntracked(pProjectile->m_nFXIndex.m_Data, 9, pProjectile->m_vecPosition);
        }
        SetParticleControlValue(pProjectile->m_nFXIndex, 2, Vector((float)info.m_nSpeed, 0.0f, 0.0f));
        if (IdentityOfHandle(info.m_hTarget)) {
            GameParticleManager()->SetParticleControlEnt(pProjectile->m_nFXIndex, 1, EntityOfHandle(info.m_hTarget), 5, "attach_hitloc", vec3_invalid);
            GameParticleManager()->SetParticleControlEnt(pProjectile->m_nFXIndex, 3, EntityOfHandle(info.m_hTarget), 5, "attach_hitloc", vec3_invalid);
        } else {
            SetParticleControlUntracked(pProjectile->m_nFXIndex.m_Data, 1, pProjectile->m_vecTargetPosition);
            SetParticleControlUntracked(pProjectile->m_nFXIndex.m_Data, 3, pProjectile->m_vecTargetPosition);
        }
        ParticleManager_MarkProjectileParticle(GameParticleManager(), pProjectile->m_nFXIndex.m_Data);
    }

    ++m_nNextProjectileID;
    m_vecTracking.AddToTail(pProjectile);
    return pProjectile->m_nID;
}

class CDAC_Ability_Viper_ViperStrike : public CDAC_Ability {
public:
    void OnSpellStart() override;

    ParticleIndex_t m_nFXIndex;               // +0x538 schema
    CUtlVector<int32_t> m_vecUnread[4];       // +0x540 ability values, not read here
    CUtlVector<int32_t> m_vecProjectileSpeed; // +0x5a0
};

// server.dll:0xdc1f0 (1976 B, slot 245). The projectile has no particle of its own; the beam follows it with one control point per barb.
void CDAC_Ability_Viper_ViperStrike::OnSpellStart()
{
    DACGameRules()->EmitSoundOnUnit(GetOwnerUnit(this), true, "hero_viper.viperStrike", nullptr, false);
    CDAC_NPC* pTarget = UnitOfHandle(m_hCastTarget);
    Vector vecTarget = UnitOrigin(pTarget);
    DACTrackingProjectileInfo_t info;
    info.m_pAbility = this;
    info.m_nSpeed = GetLevelSpecialValue(m_vecProjectileSpeed, m_iLevel);
    SetHandleFromEntity(info.m_hSource, GetOwnerUnit(this));
    SetHandleFromEntity(info.m_hTarget, pTarget);
    info.m_vecTargetPosition = vecTarget;
    info.m_bDodgeable = true;
    g_DACProjectileManager.CreateTrackingProjectile(info);
    m_nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_viper/viper_viper_strike_beam.vpcf", 1, GetOwnerUnit(this), nullptr, GetOwnerUnit(this));
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 1, pTarget, 5, "attach_hitloc", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 2, GetOwnerUnit(this), 5, "attach_wing_barb_1", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 3, GetOwnerUnit(this), 5, "attach_wing_barb_2", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 4, GetOwnerUnit(this), 5, "attach_wing_barb_3", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 5, GetOwnerUnit(this), 5, "attach_wing_barb_4", vec3_invalid);
    SetParticleControlValue(m_nFXIndex, 6, Vector((float)info.m_nSpeed, 0.0f, 0.0f));
}

class CDAC_Ability_Viper_3star : public CDAC_Ability {
public:
    virtual void StrikeTarget(CDAC_NPC* pTarget); // slot 271 guess: name

    CUtlVector<int32_t> m_vecUnread[4];       // +0x538 ability values, not read here
    CUtlVector<int32_t> m_vecProjectileSpeed; // +0x598
    ParticleIndex_t m_nFXIndex;               // +0x5b0 schema
};

// server.dll:0x178360 (1887 B, slot 271)
void CDAC_Ability_Viper_3star::StrikeTarget(CDAC_NPC* pTarget)
{
    DACGameRules()->EmitSoundOnUnit(GetOwnerUnit(this), true, "hero_viper.viperStrike", nullptr, false);
    Vector vecTarget = UnitOrigin(pTarget);
    DACTrackingProjectileInfo_t info;
    info.m_pAbility = this;
    info.m_nSpeed = GetLevelSpecialValue(m_vecProjectileSpeed, m_iLevel);
    SetHandleFromEntity(info.m_hSource, GetOwnerUnit(this));
    SetHandleFromEntity(info.m_hTarget, pTarget);
    info.m_vecTargetPosition = vecTarget;
    info.m_bDodgeable = true;
    g_DACProjectileManager.CreateTrackingProjectile(info);
    m_nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_viper/viper_viper_strike_beam.vpcf", 1, GetOwnerUnit(this), nullptr, GetOwnerUnit(this));
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 1, pTarget, 5, "attach_hitloc", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 2, GetOwnerUnit(this), 5, "attach_wing_barb_1", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 3, GetOwnerUnit(this), 5, "attach_wing_barb_2", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 4, GetOwnerUnit(this), 5, "attach_wing_barb_3", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 5, GetOwnerUnit(this), 5, "attach_wing_barb_4", vec3_invalid);
    SetParticleControlValue(m_nFXIndex, 6, Vector((float)info.m_nSpeed, 0.0f, 0.0f));
}
