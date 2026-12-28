// CUtlVector<T>::InsertMultipleBefore for game physics query and surface property element types.
// src: CGameSurfaceProperties: RTTI CSurfacePropReloadableDataTable<CGameSurfaceProperties> (server.dll:0x753550;
//      growth server.dll:0x773ca0, client.dll:0x72bd80).
//      PhysicsQueryHit_t: callers server.dll:0x754bf0 / nav_test_hull_level 0x9fe0ce (server.dll:0x773710, client.dll:0x72b7f0).
//      PhysicsShapeOverlap_t: caller server.dll:0x751f60 (server.dll:0x782430, client.dll:0x735a90; embeds RnCollisionAttr_t).
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/server_gamemovement.h"
#include "source2/tier1/utlvector.h"

class IPhysicsBody;
class IPhysicsShape;

// ---- CGameSurfaceProperties (RTTI CSurfacePropReloadableDataTable<CGameSurfaceProperties>) ----
// src: server.dll:0x753550 ApplySurfaceKV3 (all 8 field names/offsets), 0x773ca0 default values.
struct CGameSurfaceProperties {
    CGameSurfaceProperties()
        : m_flMaxSpeedFactor(1.0f)
        , m_flJumpFactor(1.0f)
        , m_flBulletPenetrationDistanceModifier(1.0f)
        , m_flBulletPenetrationDamageModifier(0.5f)
        , m_LegacyMaterialTag(0)
        , m_nGameMaterial('C')
        , m_bClimbable(false)
        , m_bIsStairs(false) {
    }

    float m_flMaxSpeedFactor;                    // +0x00 "maxspeedfactor"
    float m_flJumpFactor;                        // +0x04 "jumpfactor"
    float m_flBulletPenetrationDistanceModifier; // +0x08 "bulletPenetrationDistanceModifier"
    float m_flBulletPenetrationDamageModifier;   // +0x0c "bulletPenetrationDamageModifier"
    uint32_t m_LegacyMaterialTag;                // +0x10 "legacymaterialtag" (CUtlStringToken)
    uint16_t m_nGameMaterial;                    // +0x14 "gamematerial" (CHAR_TEX_CONCRETE = 'C')
    bool m_bClimbable;                           // +0x16 "climbable"
    bool m_bIsStairs;                            // +0x17 "isstairs"
};
static_assert(sizeof(CGameSurfaceProperties) == 0x18, "CGameSurfaceProperties size");

// ---- Physics query hit & shape overlap entries (server.dll:0x754bf0, 0x751f60) ----

// guess: struct and member names; field access verified at server.dll:0x754c54..0x754dfd.
struct PhysicsQueryHit_t {
    PhysicsQueryHit_t()
        : m_pHitBody(nullptr)
        , m_pHitShape(nullptr)
        , m_flFraction(1.0f)
        , m_nTriangle(-1) {
    }

    IPhysicsBody* m_pHitBody;   // +0x00
    IPhysicsShape* m_pHitShape; // +0x08
    float m_flFraction;         // +0x10
    int32_t m_nTriangle;        // +0x14
};
static_assert(sizeof(PhysicsQueryHit_t) == 0x18, "PhysicsQueryHit_t size");

// guess: struct and member names; embeds canonical RnCollisionAttr_t (gamemovement.h); field writes at server.dll:0x7520b5..0x7520fd.
struct PhysicsShapeOverlap_t {
    PhysicsShapeOverlap_t()
        : m_bTrigger(false) {
    }

    RnCollisionAttr_t m_CollisionAttr; // +0x00 (0x20 B)
    CEntityInstance* m_pEntity;        // +0x20
    IPhysicsBody* m_pBody;             // +0x28
    IPhysicsShape* m_pShape;           // +0x30
    bool m_bTrigger;                   // +0x38
};
static_assert(sizeof(PhysicsShapeOverlap_t) == 0x40, "PhysicsShapeOverlap_t size");

// src: server.dll:0x773ca0 (636 B, 6 chunks), client.dll:0x72bd80 (636 B, 6 chunks)
template int CUtlVector<CGameSurfaceProperties>::InsertMultipleBefore(int, int);

// src: server.dll:0x773710 (561 B, 6 chunks), client.dll:0x72b7f0 (561 B, 6 chunks)
template int CUtlVector<PhysicsQueryHit_t>::InsertMultipleBefore(int, int);

// src: server.dll:0x782430 (349 B, 6 chunks), client.dll:0x735a90 (349 B, 6 chunks)
template int CUtlVector<PhysicsShapeOverlap_t>::InsertMultipleBefore(int, int);
