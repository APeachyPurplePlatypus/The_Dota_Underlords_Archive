// src: RTTI (.?AVCBaseEntity@@ in server.dll);
//      public Source SDK game/server/physics_main.cpp (CBaseEntity::PhysicsImpact);
//      public Source SDK public/cmodel.h (cplane_t at CGameTrace +0x24) and Source 2 public/gametrace.h (CGameTrace 0xb8);
//      g_TouchTrace at server.dll:0x11f97b0.
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/server_entities.h"

class CPhysSurfaceProperties;
class CHitBox;
typedef void* HPhysicsBody;
typedef void* HPhysicsShape;

struct cplane_t {
    Vector normal;      // +0x00
    float dist;         // +0x0c
    uint8_t type;       // +0x10
    uint8_t signbits;   // +0x11
    uint8_t m_nByte12;  // +0x12
    uint8_t m_nByte13;  // +0x13
};
static_assert(sizeof(cplane_t) == 0x14, "cplane_t size");

struct RnCollisionAttr_t {
    uint64_t m_nInteractsAs;          // +0x00
    uint64_t m_nInteractsWith;        // +0x08
    uint64_t m_nInteractsExclude;     // +0x10
    uint32_t m_nEntityId;             // +0x18
    uint16_t m_nHierarchyId;          // +0x1c
    uint8_t m_nCollisionGroup;        // +0x1e
    uint8_t m_nCollisionFunctionMask; // +0x1f
};
static_assert(sizeof(RnCollisionAttr_t) == 0x20, "RnCollisionAttr_t size");

class CGameTrace {
public:
    Vector m_vStartPos;                                 // +0x00
    Vector m_vEndPos;                                   // +0x0c
    Vector m_vHitPoint;                                 // +0x18
    cplane_t m_Plane;                                   // +0x24
    float m_flFraction;                                 // +0x38
    uint64_t m_nContents;                               // +0x40
    bool m_bStartInSolid;                               // +0x48
    const CPhysSurfaceProperties* m_pSurfaceProperties; // +0x50
    CEntityInstance* m_pEnt;                            // +0x58
    const CHitBox* m_pHitbox;                           // +0x60
    HPhysicsBody m_hBody;                               // +0x68
    HPhysicsShape m_hShape;                             // +0x70
    RnCollisionAttr_t m_ShapeAttributes;                // +0x78
    Vector m_vBodyOrigin;                               // +0x98
    Vector m_vBodyAngles;                               // +0xa4
    int32_t m_nTriangle;                                // +0xb0
    int16_t m_nHitboxBoneIndex;                         // +0xb4
    uint16_t m_nRayFlags;                               // +0xb6
};
static_assert(offsetof(CGameTrace, m_Plane) == 0x24, "CGameTrace::m_Plane");
static_assert(offsetof(CGameTrace, m_flFraction) == 0x38, "CGameTrace::m_flFraction");
static_assert(offsetof(CGameTrace, m_ShapeAttributes) == 0x78, "CGameTrace::m_ShapeAttributes");
static_assert(offsetof(CGameTrace, m_nTriangle) == 0xb0, "CGameTrace::m_nTriangle");
static_assert(sizeof(CGameTrace) == 0xb8, "CGameTrace size");

extern CGameTrace g_TouchTrace; // src: server.dll:0x11f97b0

static inline bool IsEntityMarkedForDeletion(const CBaseEntity* pEntity) {
    return static_cast<bool>((pEntity->m_pEntity->m_flags >> 9) & 1u);
}

// server.dll:0x8b8b70 (652 B)
void CBaseEntity::PhysicsImpact(CBaseEntity* other, const CGameTrace& trace) {
    if (!other)
        return;

    if (IsEntityMarkedForDeletion(this) || IsEntityMarkedForDeletion(other))
        return;

    g_TouchTrace = trace;

    if (!IsEntityMarkedForDeletion(this) && !IsEntityMarkedForDeletion(other)) {
        StartTouch(other);
        Touch(other);
    }

    EndTouch(other);
    other->EndTouch(this);
}
