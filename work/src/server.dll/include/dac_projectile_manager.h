#pragma once
// src: RTTI CDAC_ProjectileManager (server.dll vtable 0xdf77a0), layout from GameInit (0x2ef0e0) and the two create functions (0x2ef230, 0x2ef980)
#include "../../../include/source2/entity_common.h"
#include "../../../include/source2/entity_handle_parts.h"
#include "../../../include/source2/server_entities.h"
#include "../../../include/source2/server_dac_particlemgr.h"
#include "../../../include/source2/tier1/keyvalues.h"
#include "../../../include/source2/tier1/utlvector.h"

extern Vector vec3_origin;        // src: public Source SDK mathlib; server.dll:0x12557a0
extern const Vector vec3_invalid; // src: public Source SDK mathlib; server.dll:0x1134bf0

class CDAC_AttackRecord;

// What a caller of CreateTrackingProjectile (0x2ef230) fills in. The constructor stands in every caller (0x102820, 0xed070, 0x302430 ..).
// The two names are set before the handles (0x0ffb80, 0x3828f0), the rest after them.
// guess: type and member names; the members after m_bDodgeable that no caller sets are named after the projectile they are copied to
struct DACTrackingProjectileInfo_t {
    DACTrackingProjectileInfo_t() : m_pszEffectName(nullptr), m_pAttackRecord(nullptr)
    {
        m_vecOrigin.x = vec3_origin.x;
        m_vecOrigin.y = vec3_origin.y;
        m_vecOrigin.z = vec3_origin.z;
        m_vecTargetPosition.x = vec3_invalid.x;
        m_vecTargetPosition.y = vec3_invalid.y;
        m_vecTargetPosition.z = vec3_invalid.z;
        m_bVisibleToEnemies = false;
        m_bDodgeable = true;
        m_bAttack = false;
        m_bDrawOnMinimap = true;
        m_pExtraData = nullptr;
        m_bReplaceExisting = false;
        m_bIgnoreObstructions = false;
        m_nVisionRadius = 0;
        m_nVisionTeam = 0;
        m_bProvidesVision = false;
    }

    const char* m_pszEffectName; // +0x00
    CDAC_Ability* m_pAbility;    // +0x08
    CDAC_AttackRecord* m_pAttackRecord; // +0x10
    int32_t m_nSpeed;            // +0x18
    CEntityHandle m_hSource;     // +0x1c
    CEntityHandle m_hTarget;     // +0x20
    Vector m_vecOrigin;          // +0x24
    Vector m_vecTargetPosition;  // +0x30
    bool m_bVisibleToEnemies;    // +0x3c
    bool m_bDodgeable;           // +0x3d
    bool m_bAttack;              // +0x3e
    bool m_bDrawOnMinimap;       // +0x3f
    bool m_bReplaceExisting;     // +0x40
    bool m_bIgnoreObstructions;  // +0x41
    bool m_bProvidesVision;      // +0x42
    int32_t m_nVisionRadius;    // +0x44
    int32_t m_nVisionTeam;       // +0x48
    KeyValues* m_pExtraData;     // +0x50
};
static_assert(sizeof(DACTrackingProjectileInfo_t) == 0x58, "DACTrackingProjectileInfo_t size");

// guess: type and member names; 0x2ef230 allocates it, 0x2ef0e0 deletes it with its size
struct DACTrackingProjectile {
    int32_t m_nID;               // +0x00
    Vector m_vecPosition;        // +0x04
    int32_t m_nSpeed;            // +0x10
    ParticleIndex_t m_nFXIndex;  // +0x14
    CEntityHandle m_hTarget;     // +0x18
    Vector m_vecTargetPosition;  // +0x1c
    CDAC_AttackRecord* m_pAttackRecord; // +0x28 src: 0x2f23e0 reads m_iRecord, m_hSource and m_flDamagePhysical of it
    CEntityHandle m_hAbility;    // +0x30
    CEntityHandle m_hSource;     // +0x34
    bool m_bDodgeable;           // +0x38
    bool m_bAttack;              // +0x39
    bool m_bDodged;              // +0x3a
    bool m_bProvidesVision;      // +0x3b
    int32_t m_nVisionRadius;    // +0x3c
    int32_t m_nVisionTeam;       // +0x40
    KeyValues* m_pExtraData;     // +0x48
};
static_assert(sizeof(DACTrackingProjectile) == 0x50, "DACTrackingProjectile size");

// The vision radius is a float: the callers store other lone float zeros (a z of 0.0f) as integers, which the compiler does only when a second float zero
// is stored in the same function (0x0ee2c0, 0x30a5b0, 0x11cc10; an invented example shows it).
// What a caller of CreateLinearProjectile (0x2ef980) fills in; types and names as in server_dac_linear_projectile_w5g_ltcg.cpp, where that function matches
struct DACLinearProjectileInfo_t {
    DACLinearProjectileInfo_t()
    {
        m_vAcceleration.x = vec3_origin.x;
        m_vAcceleration.y = vec3_origin.y;
        m_vAcceleration.z = vec3_origin.z;
        m_bHasFrontalCone = true;
        m_bReplaceExisting = false;
        m_bProvidesVision = false;
        m_pExtraData = nullptr;
        m_flVisionRadius = 0.0f;
        m_nVisionTeam = 0;
        m_flExpireTime = -1.0f;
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
    float m_flVisionRadius;      // +0x58
    int32_t m_nVisionTeam;       // +0x5c
    KeyValues* m_pExtraData;     // +0x60
};
static_assert(sizeof(DACLinearProjectileInfo_t) == 0x68, "DACLinearProjectileInfo_t size");

struct DACLinearProjectile {
    DACLinearProjectile()
        : m_nParticle(),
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
    ParticleIndex_t m_nParticle;             // +0x4c src: server.dll:0x1c3993 compares in memory and reloads by value as ParticleIndex_t
    bool m_bHit : 1;                         // +0x50 bit 0
    bool m_bHasFrontalCone : 1;              // +0x50 bit 1
    bool m_bReplaceExisting : 1;             // +0x50 bit 2
    bool m_bExpired : 1;                     // +0x50 bit 3
    bool m_bProvidesVision : 1;              // +0x50 bit 4
    float m_flVisionRadius;                  // +0x54
    int32_t m_nVisionTeam;                   // +0x58
    float m_flExpireTime;                    // +0x5c
    CEntityHandle m_hSource;                 // +0x60
    CEntityHandle m_hUnused64;               // +0x64
    CUtlVector<CEntityHandle> m_vecUnitsHit; // +0x68
    CEntityHandle m_hAbility;                // +0x80
    KeyValues* m_pExtraData;                 // +0x88
};
static_assert(sizeof(DACLinearProjectile) == 0x90, "DACLinearProjectile size");

class CDAC_ProjectileManager : public CAutoGameSystem {
public:
    int32_t CreateTrackingProjectile(const DACTrackingProjectileInfo_t& info); // server.dll:0x2ef230
    void ProjectileDodge(CEntityHandle hUnit);                                 // server.dll:0x2f23e0 guess: name
    int32_t CreateLinearProjectile(const DACLinearProjectileInfo_t& info);     // server.dll:0x2ef980

    // Expanded in 0xe2820 and 0x15e290, which show the test of the bit, the search and the mark. guess: names
    DACLinearProjectile* FindLinearProjectile(int32_t nID) const
    {
        for (int i = 0; i < m_vecLinear.Count(); ++i) {
            if (m_vecLinear[i] && m_vecLinear[i]->m_nID == nID)
                return m_vecLinear[i];
        }
        return nullptr;
    }

    void DestroyLinearProjectile(int32_t nID)
    {
        if (nID == -1 || (nID & TRACKING_PROJECTILE_ID))
            return;
        DACLinearProjectile* pProjectile = FindLinearProjectile(nID);
        if (pProjectile)
            pProjectile->m_bHit = true;
    }

    enum { TRACKING_PROJECTILE_ID = 1 << 30 }; // set in the numbers of tracking projectiles

    void* m_pState;                                   // +0x10
    CUtlVector<DACTrackingProjectile*> m_vecTracking; // +0x18
    CUtlVector<DACLinearProjectile*> m_vecLinear;     // +0x30
    int32_t m_nNextProjectileID;                      // +0x48
};
static_assert(offsetof(CDAC_ProjectileManager, m_nNextProjectileID) == 0x48, "CDAC_ProjectileManager::m_nNextProjectileID");
