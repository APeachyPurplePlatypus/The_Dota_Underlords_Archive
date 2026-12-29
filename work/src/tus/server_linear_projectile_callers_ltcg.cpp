// src: RTTI CDAC_ProjectileManager and the abilities named below; particle and sound names
// CreateLinearProjectile (0x2ef980) with abilities that call it. The shipped calls do not pass the manager, a global object: they were compiled with the
// body known, as in this link. The body is the one recorded from server_dac_linear_projectile_w5g_ltcg.cpp.
#include "server_particle_control_ent_callers6_ltcg.cpp"
#include "../server.dll/include/dac_ability_owner_handles.h"
#include "../server.dll/include/dac_projectile_manager.h"
#include "source2/entity_handle_set.h"

CDAC_ProjectileManager g_DACProjectileManager; // src: server.dll:0x11c2110

// src: server.dll:0x127a728 (ConVar checked alongside CDAC_Ability::m_bRefCountsModifiers; int value at +0x58)
struct CAbilityRefCountConVar {
    uint8_t m_Opaque00[0x58]; // RULE-EXCEPTION: filler-member, opaque ConVar prefix before m_nIntValue (+0x58)
    int32_t m_nIntValue;      // +0x58
};
static_assert(offsetof(CAbilityRefCountConVar, m_nIntValue) == 0x58, "CAbilityRefCountConVar::m_nIntValue");
extern CAbilityRefCountConVar* g_pForceAbilityRefCount;

// src: server.dll:0x724960 (CGameParticleManager helper called right after CreateParticle + CP0/CP1; guess: name)
void ParticleManager_SetSceneObjectGenericFlag(CGameParticleManager* pMgr, int32_t nIndex);

extern bool g_bTrackParticleUpdates; // src: server.dll:0x114dde0

// as in server_dac_linear_projectile_w5g_ltcg.cpp; the combat replay does not record these updates
static inline void SetParticleControlUntrackedSys(int32_t nParticle, int32_t nControlPoint, const Vector& vecValue)
{
    g_bTrackParticleUpdates = false;
    GameParticleManager()->SetParticleControl(nParticle, nControlPoint, vecValue);
    g_bTrackParticleUpdates = true;
}

// server.dll:0x2ef980 (1,093 B, 3 chunks: 0x2ef980 + 0x2ef994 + 0x2ef9c8)
int32_t CDAC_ProjectileManager::CreateLinearProjectile(const DACLinearProjectileInfo_t& info)
{
    if (info.m_vVelocity.z != 0.0f)
        Warning("ERROR: CreateLinearProjectile() called with non-zero vertical velocity! Projectile velocity must be two-dimensional.\n");
    Vector vVel = info.m_vVelocity;
    vVel.z = 0.0f;
    if (info.m_vAcceleration.z != 0.0f)
        Warning("ERROR: CreateLinearProjectile() called with non-zero vertical acceleration! Projectile acceleration must be two-dimensional.\n");
    Vector vAccel = info.m_vAcceleration;
    vAccel.z = 0.0f;

    DACLinearProjectile* pProj = new DACLinearProjectile();
    int nIdx = m_vecLinear.AddToTail(pProj);
    pProj->m_vOrigin = info.m_vSpawnOrigin;
    pProj->m_vPosition = info.m_vSpawnOrigin;
    pProj->m_vVelocity = vVel;
    pProj->m_vAcceleration = vAccel;
    pProj->m_flRadius = info.m_flStartRadius;
    float flX = vVel.x;
    float flY = vVel.y;
    float flDuration = info.m_flDistance / FastSqrt(flY * flY + flX * flX);
    pProj->m_flRadiusChange = (info.m_flEndRadius - info.m_flStartRadius) / flDuration;
    pProj->m_flDistance = info.m_flDistance;
    pProj->m_hSource = info.m_hSource;
    pProj->m_nTargetTeam = info.m_nTargetTeam;
    pProj->m_nTargetType = info.m_nTargetType;
    pProj->m_nTargetFlags = info.m_nTargetFlags;
    SetHandlePartsFromEntity(pProj->m_hAbility, info.m_pAbility);
    pProj->m_bHit = false;
    pProj->m_bHasFrontalCone = info.m_bHasFrontalCone;
    pProj->m_bReplaceExisting = info.m_bReplaceExisting;
    pProj->m_pExtraData = info.m_pExtraData ? info.m_pExtraData->MakeCopy() : nullptr;
    pProj->m_bExpired = false;
    pProj->m_bProvidesVision = info.m_bProvidesVision;
    pProj->m_flVisionRadius = info.m_flVisionRadius;
    pProj->m_nVisionTeam = info.m_nVisionTeam;
    pProj->m_flExpireTime = info.m_flExpireTime;
    pProj->m_nID = m_nNextProjectileID;
    pProj->m_nParticle.m_Data = 0xffffffffu;
    m_nNextProjectileID++;

    if (info.m_pAbility) {
        if (info.m_pAbility->m_bRefCountsModifiers || g_pForceAbilityRefCount->m_nIntValue != 0)
            info.m_pAbility->m_iModifierRefCount++;
    }

    if (info.m_pszEffectName && info.m_pszEffectName[0]) {
        pProj->m_nParticle = GameParticleManager()->CreateParticle(
            info.m_pszEffectName, 2, EntityFromHandle(info.m_hSource));
        SetParticleControlUntrackedSys(pProj->m_nParticle.m_Data, 0, pProj->m_vPosition);
        SetParticleControlUntrackedSys(pProj->m_nParticle.m_Data, 1, pProj->m_vVelocity);
        ParticleManager_SetSceneObjectGenericFlag(GameParticleManager(), pProj->m_nParticle.m_Data);
    }

    return m_vecLinear[nIdx]->m_nID;
}

class CDAC_Ability_Venomancer_VenomousGale : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecProjectileDamage; // +0x538
    CUtlVector<int32_t> m_vecTickDamage;       // +0x550
    CUtlVector<float> m_vecTickDuration;       // +0x568
    CUtlVector<float> m_vecTickInterval;       // +0x580
    CUtlVector<int32_t> m_vecMovementSlow;     // +0x598
    CUtlVector<int32_t> m_vecAttackSlow;       // +0x5b0
    CUtlVector<int32_t> m_vecAbilityRange;     // +0x5c8
    CUtlVector<int32_t> m_vecProjectileWidth;  // +0x5e0
    CUtlVector<int32_t> m_vecProjectileRange;  // +0x5f8
    CUtlVector<int32_t> m_vecProjectileSpeed;  // +0x610
};

// server.dll:0x11cc10 (1771 B, slot 245)
void CDAC_Ability_Venomancer_VenomousGale::OnSpellStart()
{
    Vector vecCaster = UnitOrigin(GetAbilityCaster(this));
    Vector vecTarget = UnitOrigin(ToDACNPC(EntityFromHandle(m_hCastTarget)));
    int32_t nSpeed = GetLevelSpecialValue(m_vecProjectileSpeed, m_iLevel);
    int32_t nDistance = GetLevelSpecialValue(m_vecProjectileRange, m_iLevel);
    Vector vecDirection;
    VectorSubtract(vecTarget, vecCaster, vecDirection);
    vecDirection.z = 0.0f;
    if (VectorNormalize(vecDirection) < 0.01f)
        AngleVectors(UnitAngles(GetAbilityCaster(this)), &vecDirection, nullptr, nullptr);

    DACLinearProjectileInfo_t info;
    info.m_pszEffectName = "particles/units/heroes/hero_venomancer/venomancer_venomous_gale.vpcf";
    info.m_pAbility = this;
    info.m_vSpawnOrigin = vecCaster;
    VectorScale(vecDirection, (float)nSpeed, info.m_vVelocity);
    info.m_flDistance = (float)nDistance;
    info.m_flStartRadius = (float)GetLevelSpecialValue(m_vecProjectileWidth, m_iLevel);
    info.m_flEndRadius = (float)GetLevelSpecialValue(m_vecProjectileWidth, m_iLevel);
    SetHandlePartsFromEntity(info.m_hSource, GetAbilityCaster(this));
    info.m_nTargetTeam = 2;
    info.m_nTargetType = 3;
    info.m_nTargetFlags = 0x4000000;
    g_DACProjectileManager.CreateLinearProjectile(info);

    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_venomancer/venomancer_venomous_gale_mouth.vpcf", 2, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetAbilityCaster(this), 5, "attach_mouth", vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Venomancer.VenomousGale", nullptr, false);
    OnOwnerTeleported();
}

class CDAC_Ability_Puck_IllusoryOrb : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecRadius;   // +0x538 guess: name
    CUtlVector<int32_t> m_vecDistance; // +0x550 guess: name
    CUtlVector<int32_t> m_vec568;      // +0x568 not read here
    CUtlVector<int32_t> m_vecSpeed;    // +0x580 guess: name
    int32_t m_iProjectile;             // +0x598 (schema)
};

// server.dll:0xee2c0 (1421 B, slot 245)
void CDAC_Ability_Puck_IllusoryOrb::OnSpellStart()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    int32_t nDistance = GetLevelSpecialValue(m_vecDistance, m_iLevel);
    int32_t nSpeed = GetLevelSpecialValue(m_vecSpeed, m_iLevel);
    const Vector& vecCaster = UnitOrigin(GetAbilityCaster(this));
    const Vector& vecTarget = UnitOrigin(ToDACNPC(EntityFromHandle(m_hCastTarget)));
    Vector vecDirection;
    VectorSubtract(vecTarget, vecCaster, vecDirection);
    vecDirection.z = 0.0f;
    if (VectorNormalize(vecDirection) < 0.01f)
        AngleVectors(UnitAngles(GetAbilityCaster(this)), &vecDirection, nullptr, nullptr);

    DACLinearProjectileInfo_t info;
    info.m_pszEffectName = "particles/units/heroes/hero_puck/puck_illusory_orb.vpcf";
    info.m_pAbility = this;
    info.m_vSpawnOrigin = UnitOrigin(GetAbilityCaster(this));
    float flSpeed = (float)nSpeed;
    VectorScale(vecDirection, flSpeed, info.m_vVelocity);
    info.m_flDistance = (float)nDistance;
    info.m_flStartRadius = (float)nRadius;
    info.m_flEndRadius = (float)nRadius;
    SetHandlePartsFromEntity(info.m_hSource, GetAbilityCaster(this));
    info.m_nTargetTeam = 2;
    info.m_nTargetType = 0x13;
    info.m_nTargetFlags = 0x4000000;
    info.m_bHasFrontalCone = false;
    m_iProjectile = g_DACProjectileManager.CreateLinearProjectile(info);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Puck.Illusory_Orb", nullptr, false);
}

class CDAC_Ability_Spectre_SpectralDagger : public CDAC_Ability {
public:
    void LaunchDagger(bool bIsFirst); // guess: name; a virtual of the class itself, slot 271

    CUtlVector<int32_t> m_vec538;    // +0x538 .. +0x5b0 not read here
    CUtlVector<int32_t> m_vec550;    // +0x550
    CUtlVector<int32_t> m_vec568;    // +0x568
    CUtlVector<int32_t> m_vec580;    // +0x580
    CUtlVector<int32_t> m_vec598;    // +0x598
    CUtlVector<int32_t> m_vec5b0;    // +0x5b0
    CUtlVector<int32_t> m_vecRadius; // +0x5c8 guess: name
    CUtlVector<int32_t> m_vec5e0;    // +0x5e0 .. +0x628 not read here
    CUtlVector<int32_t> m_vec5f8;    // +0x5f8
    CUtlVector<int32_t> m_vec610;    // +0x610
    CUtlVector<int32_t> m_vec628;    // +0x628
    Vector m_vStart;                 // +0x640 (schema)
    Vector m_vVelocity;              // +0x64c (schema)
    float m_flDistance;              // +0x658 (schema)
};

// server.dll:0x30a5b0 (536 B, slot 271)
void CDAC_Ability_Spectre_SpectralDagger::LaunchDagger(bool bIsFirst)
{
    DACLinearProjectileInfo_t info;
    info.m_pszEffectName = "particles/units/heroes/hero_spectre/spectre_spectral_dagger.vpcf";
    info.m_pAbility = this;
    info.m_vSpawnOrigin = m_vStart;
    info.m_vVelocity = m_vVelocity;
    info.m_flDistance = m_flDistance;
    info.m_flStartRadius = (float)GetLevelSpecialValue(m_vecRadius, m_iLevel);
    info.m_flEndRadius = (float)GetLevelSpecialValue(m_vecRadius, m_iLevel);
    SetHandlePartsFromEntity(info.m_hSource, GetAbilityCaster(this));
    info.m_nTargetTeam = 2;
    info.m_nTargetType = 0x13;
    info.m_nTargetFlags = 0x4000000;
    if (bIsFirst) {
        KeyValues kv("extra");
        kv.SetInt("isFirst", 1);
        info.m_pExtraData = &kv;
    }
    info.m_bHasFrontalCone = false;
    g_DACProjectileManager.CreateLinearProjectile(info);
}
