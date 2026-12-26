// src: server.dll:0x2ef980 CDAC_ProjectileManager::CreateLinearProjectile (1,093 B, 3 chunks);
//      RTTI .?AVCDAC_ProjectileManager@@ (vtable 0xdf77a0), str "ERROR: CreateLinearProjectile()".
//      Real shipped callers in the same /GL link unit (0x30a5b0, 0x2f4e20, 0x30c4e0) allow MSVC /LTCG
//      to drop the dead singleton `this` parameter (`&g_DACProjectileManager`), matching shipped codegen.
// Recipe: game area, 14.29.30148 valve /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-
//         /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src
#define GAME_DLL
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entities.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_dac_particlemgr.h"
#include "source2/server_game_particle_manager_system.h"
#include "source2/tier1/keyvalues.h"
#include "source2/tier1/utlvector.h"
#include "source2/mathlib/vector_inlines.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode);                               // src: server.dll:0xb49a0
void AngleVectors(const QAngle& angles, Vector* forward, Vector* right, Vector* up);        // src: server.dll:0xb88db0
extern Vector vec3_origin;                                                                  // src: server.dll:0x12557a0
extern bool g_bTrackParticleUpdates;                                                        // src: server.dll:0x114dde0

// src: server.dll:0x127a728 (ConVar checked alongside CDAC_Ability::m_bRefCountsModifiers; int value at +0x58)
struct CAbilityRefCountConVar {
    uint8_t m_Opaque00[0x58]; // RULE-EXCEPTION: filler-member, opaque ConVar prefix before m_nIntValue (+0x58)
    int32_t m_nIntValue;      // +0x58
};
static_assert(offsetof(CAbilityRefCountConVar, m_nIntValue) == 0x58, "CAbilityRefCountConVar::m_nIntValue");
extern CAbilityRefCountConVar* g_pForceAbilityRefCount;

// src: server.dll:0x724960 (CGameParticleManager helper called right after CreateParticle + CP0/CP1; guess: name)
void ParticleManager_SetSceneObjectGenericFlag(CGameParticleManager* pMgr, int32_t nIndex);

// src: server.dll:0x11f6948 (CGameParticleManagerSystem singleton; m_pParticleManager at +0x18 = 0x11f6960)
CGameParticleManagerSystem g_GameParticleManagerSystem;

static inline const CConcreteEntityListView* GameEntityListLocal()
{
    return reinterpret_cast<const CConcreteEntityListView*>(&g_pGameEntitySystem->m_EntityList);
}

static inline int EntitySystemEntryIndexLocal(const CBaseHandle& h)
{
    if (!h.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

// forceinline: expanded at every call site in shipped code (server.dll 0x2ef980, 0x30a5b0, 0x2f4e20)
static __forceinline CEntityIdentity* EntityListIdentityLocal(const CConcreteEntityListView* pList, const CBaseHandle& hEnt)
{
    if (hEnt.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int i = EntitySystemEntryIndexLocal(hEnt);
    CEntityIdentity* pChunk = pList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index)
        return nullptr;
    return pIdentity;
}

static inline CBaseEntity* EntityFromHandleLocal(const CBaseHandle& hEnt)
{
    CEntityIdentity* pIdentity = EntityListIdentityLocal(g_pEntityList, hEnt);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

static inline CBaseEntity* GameEntityFromHandleLocal(const CBaseHandle& hEnt)
{
    CEntityIdentity* pIdentity = EntityListIdentityLocal(GameEntityListLocal(), hEnt);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

static inline CDAC_NPC* ToDACNPCLocal(CBaseEntity* pEntity)
{
    if (pEntity == nullptr)
        return nullptr;
    if (pEntity->m_bIsDACNPC)
        return static_cast<CDAC_NPC*>(pEntity);
    return nullptr;
}

static inline CDAC_NPC* GetAbilityCasterLocal(const CDAC_Ability* pAbility)
{
    CBaseHandle h(EntitySystemEntryIndexLocal(pAbility->m_hOwnerEntity) |
        (static_cast<int>(pAbility->m_hOwnerEntity.GetSerialNumber()) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS));
    return ToDACNPCLocal(GameEntityFromHandleLocal(h));
}

template <typename T>
static inline T GetLevelSpecialValueLocal(const CUtlVector<T>& vec, int32_t nLevel)
{
    if (vec.Count() == 0)
        return static_cast<T>(0);
    int32_t nIdx = nLevel - 1;
    if (nIdx >= vec.Count() - 1)
        nIdx = vec.Count() - 1;
    if (nIdx < 0)
        nIdx = 0;
    return vec[nIdx];
}

static inline const Vector& EntityAbsOriginLocal(const CBaseEntity* pEntity)
{
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

static inline Vector CopyEntityAbsOriginLocal(const CBaseEntity* pEntity)
{
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

static inline const QAngle& EntityAbsAnglesLocal(const CBaseEntity* pEntity)
{
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_angAbsRotation;
}

static inline void SetParticleControlUntrackedSys(int32_t nParticle, int32_t nControlPoint, const Vector& vecValue)
{
    g_bTrackParticleUpdates = false;
    GameParticleManager()->SetParticleControl(nParticle, nControlPoint, vecValue);
    g_bTrackParticleUpdates = true;
}

// src: server.dll:0x2ef980 and callers (0x30a5b0, 0x2f4e20, 0x30c4e0, 0x0f2c70, 0x0ee2c0, 0x123bc0, 0x0de7e0)
struct DACLinearProjectileInfo_t {
    DACLinearProjectileInfo_t()
    {
        m_vAcceleration.x = vec3_origin.x;
        m_vAcceleration.y = vec3_origin.y;
        m_vAcceleration.z = vec3_origin.z;
        m_flExpireTime = -1.0f;
        m_bHasFrontalCone = true;
        m_bReplaceExisting = false;
        m_bProvidesVision = false;
        m_pExtraData = nullptr;
        m_nVisionRadius = 0;
        m_nVisionTeam = 0;
    }

    const char* m_pszEffectName; // +0x00
    CDAC_Ability* m_pAbility;    // +0x08
    Vector m_vSpawnOrigin;       // +0x10
    Vector m_vVelocity;          // +0x1c
    Vector m_vAcceleration;      // +0x28
    float m_flDistance;          // +0x34
    float m_flStartRadius;       // +0x38
    float m_flEndRadius;         // +0x3c
    float m_flExpireTime;        // +0x40
    CEntityHandle m_hSource;     // +0x44
    int32_t m_nTargetTeam;       // +0x48
    int32_t m_nTargetType;       // +0x4c
    int32_t m_nTargetFlags;      // +0x50
    bool m_bHasFrontalCone;      // +0x54
    bool m_bReplaceExisting;     // +0x55
    bool m_bProvidesVision;      // +0x56
    int32_t m_nVisionRadius;     // +0x58
    int32_t m_nVisionTeam;       // +0x5c
    KeyValues* m_pExtraData;     // +0x60
};
static_assert(sizeof(DACLinearProjectileInfo_t) == 0x68, "DACLinearProjectileInfo_t size");

struct DACTrackingProjectile;

// src: server.dll:0x2ef980 (operator new 0x90 bytes; CUtlVector<CEntityHandle> at +0x68; matches 0x2ef0e0)
struct DACLinearProjectile {
    DACLinearProjectile()
        : m_nParticle(-1),
          m_hSource(CEntityHandle::INVALID_EHANDLE_INDEX),
          m_hUnused64(CEntityHandle::INVALID_EHANDLE_INDEX),
          m_hAbility(CEntityHandle::INVALID_EHANDLE_INDEX) {}

    Vector m_vOrigin;                        // +0x00
    Vector m_vPosition;                      // +0x0c
    Vector m_vVelocity;                      // +0x18
    Vector m_vAcceleration;                  // +0x24
    float m_flRadius;                        // +0x30
    float m_flRadiusChange;                  // +0x34
    float m_flDistance;                      // +0x38
    int32_t m_nTargetTeam;                   // +0x3c
    int32_t m_nTargetType;                   // +0x40
    int32_t m_nTargetFlags;                  // +0x44
    int32_t m_nID;                           // +0x48
    int32_t m_nParticle;                     // +0x4c
    bool m_bHit : 1;                         // +0x50 bit 0
    bool m_bHasFrontalCone : 1;              // +0x50 bit 1
    bool m_bReplaceExisting : 1;             // +0x50 bit 2
    bool m_bExpired : 1;                     // +0x50 bit 3
    bool m_bProvidesVision : 1;              // +0x50 bit 4
    int32_t m_nVisionRadius;                 // +0x54
    int32_t m_nVisionTeam;                   // +0x58
    float m_flExpireTime;                    // +0x5c
    CEntityHandle m_hSource;                 // +0x60
    CEntityHandle m_hUnused64;               // +0x64
    CUtlVector<CEntityHandle> m_vecUnitsHit; // +0x68
    CEntityHandle m_hAbility;                // +0x80
    KeyValues* m_pExtraData;                 // +0x88
};
static_assert(sizeof(DACLinearProjectile) == 0x90, "DACLinearProjectile size");

// src: RTTI .?AVCDAC_ProjectileManager@@ (server.dll:0x11c2110, vtable 0xdf77a0), inherits CAutoGameSystem
class CDAC_ProjectileManager : public CAutoGameSystem {
public:
    int32_t CreateLinearProjectile(const DACLinearProjectileInfo_t& info); // server.dll:0x2ef980 (1,093 B, 3 chunks)

    void* m_pState;                                   // +0x10
    CUtlVector<DACTrackingProjectile*> m_vecTracking; // +0x18
    CUtlVector<DACLinearProjectile*> m_vecLinear;     // +0x30
    int32_t m_nNextProjectileID;                      // +0x48
};
static_assert(offsetof(CDAC_ProjectileManager, m_vecLinear) == 0x30, "CDAC_ProjectileManager::m_vecLinear");
static_assert(offsetof(CDAC_ProjectileManager, m_nNextProjectileID) == 0x48, "CDAC_ProjectileManager::m_nNextProjectileID");

// src: server.dll:0x11c2110 (global projectile manager singleton)
CDAC_ProjectileManager g_DACProjectileManager;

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
    pProj->m_nVisionRadius = info.m_nVisionRadius;
    pProj->m_nVisionTeam = info.m_nVisionTeam;
    pProj->m_flExpireTime = info.m_flExpireTime;
    pProj->m_nID = m_nNextProjectileID;
    pProj->m_nParticle = -1;
    m_nNextProjectileID++;

    if (info.m_pAbility) {
        if (info.m_pAbility->m_bRefCountsModifiers || g_pForceAbilityRefCount->m_nIntValue != 0)
            info.m_pAbility->m_iModifierRefCount++;
    }

    if (info.m_pszEffectName && info.m_pszEffectName[0]) {
        pProj->m_nParticle = GameParticleManager()->CreateParticle(
            info.m_pszEffectName, 2, EntityFromHandleLocal(info.m_hSource)).m_Data;
        SetParticleControlUntrackedSys(pProj->m_nParticle, 0, pProj->m_vPosition);
        SetParticleControlUntrackedSys(pProj->m_nParticle, 1, pProj->m_vVelocity);
        ParticleManager_SetSceneObjectGenericFlag(GameParticleManager(), pProj->m_nParticle);
    }

    return m_vecLinear[nIdx]->m_nID;
}

// ---- Neighbour 1: server.dll:0x30a5b0 (536 B, 129/130 insns exact) ----
// src: str "particles/units/heroes/hero_spectre/spectre_spectral_dagger.vpcf", "extra", "isFirst" (server.dll:0x30a5b0)
class CDAC_Ability_Spectre_SpectralDagger : public CDAC_Ability {
public:
    void LaunchDagger(bool bIsFirst);

    uint8_t m_Opaque538[0x90];      // RULE-EXCEPTION: filler-member, opaque ability fields before m_vecRadius (+0x5c8)
    CUtlVector<int32_t> m_vecRadius; // +0x5c8
    uint8_t m_Opaque5e0[0x60];      // RULE-EXCEPTION: filler-member, opaque ability fields before m_vSpawnOrigin (+0x640)
    Vector m_vSpawnOrigin;          // +0x640
    Vector m_vVelocity;             // +0x64c
    float m_flDistance;             // +0x658
};
static_assert(offsetof(CDAC_Ability_Spectre_SpectralDagger, m_vecRadius) == 0x5c8, "Spectre::m_vecRadius");
static_assert(offsetof(CDAC_Ability_Spectre_SpectralDagger, m_vSpawnOrigin) == 0x640, "Spectre::m_vSpawnOrigin");

void CDAC_Ability_Spectre_SpectralDagger::LaunchDagger(bool bIsFirst)
{
    DACLinearProjectileInfo_t info;
    info.m_pszEffectName = "particles/units/heroes/hero_spectre/spectre_spectral_dagger.vpcf";
    info.m_pAbility = this;
    info.m_vSpawnOrigin = m_vSpawnOrigin;
    info.m_vVelocity = m_vVelocity;
    info.m_flDistance = m_flDistance;
    info.m_flStartRadius = static_cast<float>(GetLevelSpecialValueLocal(m_vecRadius, m_iLevel));
    info.m_flEndRadius = static_cast<float>(GetLevelSpecialValueLocal(m_vecRadius, m_iLevel));
    SetHandlePartsFromEntity(info.m_hSource, GetAbilityCasterLocal(this));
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

// ---- Neighbour 2: server.dll:0x2f4e20 (1,418 B, 357/357 insns, reg-coloring diff) ----
// src: str "particles/units/heroes/hero_vengeful/vengeful_wave_of_terror.vpcf", "Hero_VengefulSpirit.WaveOfTerror"
class CDAC_Ability_VengefulSpirit_WaveOfTerror : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecSpecial0; // +0x538
    CUtlVector<int32_t> m_vecSpecial1; // +0x550
    CUtlVector<int32_t> m_vecSpecial2; // +0x568
    CUtlVector<int32_t> m_vecRange;    // +0x580
    CUtlVector<int32_t> m_vecWidth;    // +0x598
    CUtlVector<int32_t> m_vecSpeed;    // +0x5b0
};
static_assert(offsetof(CDAC_Ability_VengefulSpirit_WaveOfTerror, m_vecRange) == 0x580, "Venge::m_vecRange");
static_assert(offsetof(CDAC_Ability_VengefulSpirit_WaveOfTerror, m_vecSpeed) == 0x5b0, "Venge::m_vecSpeed");

void CDAC_Ability_VengefulSpirit_WaveOfTerror::OnSpellStart()
{
    Vector vCaster = CopyEntityAbsOriginLocal(GetAbilityCasterLocal(this));
    Vector vTarget = CopyEntityAbsOriginLocal(ToDACNPCLocal(EntityFromHandleLocal(m_hCastTarget)));
    int nSpeed = GetLevelSpecialValueLocal(m_vecSpeed, m_iLevel);
    int nTargetDist = static_cast<int>(vCaster.DistTo(vTarget));
    int nMinDist = GetLevelSpecialValueLocal(m_vecRange, m_iLevel) * 128;
    int nDist = (nMinDist <= nTargetDist) ? nTargetDist : nMinDist;
    Vector vDir;
    vDir.x = vTarget.x - vCaster.x;
    vDir.y = vTarget.y - vCaster.y;
    vDir.z = 0.0f;
    if (VectorNormalize(vDir) < 0.01f)
        AngleVectors(EntityAbsAnglesLocal(GetAbilityCasterLocal(this)), &vDir, nullptr, nullptr);
    DACLinearProjectileInfo_t info;
    info.m_pszEffectName = "particles/units/heroes/hero_vengeful/vengeful_wave_of_terror.vpcf";
    info.m_pAbility = this;
    info.m_vSpawnOrigin = vCaster;
    VectorScale(vDir, static_cast<float>(nSpeed), info.m_vVelocity);
    info.m_flDistance = static_cast<float>(nDist);
    info.m_flStartRadius = static_cast<float>(GetLevelSpecialValueLocal(m_vecWidth, m_iLevel));
    info.m_flEndRadius = static_cast<float>(GetLevelSpecialValueLocal(m_vecWidth, m_iLevel));
    SetHandlePartsFromEntity(info.m_hSource, GetAbilityCasterLocal(this));
    info.m_nTargetTeam = 2;
    info.m_nTargetType = 3;
    info.m_nTargetFlags = 0x4000000;
    g_DACProjectileManager.CreateLinearProjectile(info);
    g_pDACGameRules->EmitSoundOnUnit(GetAbilityCasterLocal(this), true, "Hero_VengefulSpirit.WaveOfTerror", nullptr, false);
}

// ---- Neighbour 3: server.dll:0x30c4e0 (831 B, 6 chunks, 829/831 B) ----
// src: str "particles/units/heroes/hero_dragon_knight/dragon_knight_breathe_fire.vpcf", "Hero_DragonKnight.BreathFire"
class CDAC_Ability_DragonBreath_Helper : public CDAC_Ability {
public:
    void FireBreath(CDAC_NPC* pCaster, CDAC_NPC* pTarget);

    CUtlVector<int32_t> m_vecStartRadius; // +0x538
    CUtlVector<int32_t> m_vecEndRadius;   // +0x550
    CUtlVector<int32_t> m_vecSpecial2;    // +0x568
    CUtlVector<int32_t> m_vecSpeed;       // +0x580
    CUtlVector<int32_t> m_vecRange;       // +0x598
    uint8_t m_Opaque5b0[0x18];            // RULE-EXCEPTION: filler-member, opaque ability fields before m_vStartPos (+0x5c8)
    Vector m_vStartPos;                   // +0x5c8
};
static_assert(offsetof(CDAC_Ability_DragonBreath_Helper, m_vStartPos) == 0x5c8, "DragonBreath::m_vStartPos");

void CDAC_Ability_DragonBreath_Helper::FireBreath(CDAC_NPC* pCaster, CDAC_NPC* pTarget)
{
    Vector vDir;
    bool bHaveDir = false;
    if (pTarget) {
        Vector vTarget = CopyEntityAbsOriginLocal(pTarget);
        const Vector& vCaster = EntityAbsOriginLocal(pCaster);
        vDir.x = vTarget.x - vCaster.x;
        vDir.y = vTarget.y - vCaster.y;
        vDir.z = 0.0f;
        if (VectorNormalize(vDir) >= 0.01f)
            bHaveDir = true;
    }
    if (!bHaveDir)
        AngleVectors(EntityAbsAnglesLocal(pCaster), &vDir, nullptr, nullptr);

    m_vStartPos = EntityAbsOriginLocal(pCaster);
    int nRange = GetLevelSpecialValueLocal(m_vecRange, m_iLevel);
    int nSpeed = GetLevelSpecialValueLocal(m_vecSpeed, m_iLevel);
    DACLinearProjectileInfo_t info;
    info.m_pszEffectName = "particles/units/heroes/hero_dragon_knight/dragon_knight_breathe_fire.vpcf";
    info.m_pAbility = this;
    info.m_vSpawnOrigin = m_vStartPos;
    VectorScale(vDir, static_cast<float>(nSpeed), info.m_vVelocity);
    info.m_flDistance = static_cast<float>(nRange * 128);
    info.m_flStartRadius = static_cast<float>(GetLevelSpecialValueLocal(m_vecStartRadius, m_iLevel));
    info.m_flEndRadius = static_cast<float>(GetLevelSpecialValueLocal(m_vecEndRadius, m_iLevel));
    SetHandlePartsFromEntity(info.m_hSource, pCaster);
    info.m_nTargetTeam = 2;
    info.m_nTargetType = 0x13;
    info.m_nTargetFlags = 0x4000000;
    g_DACProjectileManager.CreateLinearProjectile(info);
    g_pDACGameRules->EmitSoundOnUnit(pCaster, true, "Hero_DragonKnight.BreathFire", nullptr, false);
}
