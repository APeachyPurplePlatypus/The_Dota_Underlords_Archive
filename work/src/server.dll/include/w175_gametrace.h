#pragma once
// src: server.dll:0xb9ca20 (out-of-line trace initialiser: m_flFraction = 1.0f, default surface
//      properties pointer, lazily created default hitbox named "invalid_hitbox"/"invalid_bone"/"default",
//      m_nTriangle = -1, m_nHitboxBoneIndex = -1) and its 153 game-code callers, which all construct the
//      0x20-byte collision-attribute member inline (three zero qwords, zero entity id, function mask 7)
//      before calling it. Size 0xb8 from the std::sort instantiation over trace arrays (server.dll:0x77b370).
// Field names follow the public Source 2 SDK gametrace.h lineage (CGameTrace / RnCollisionAttr_t); they are
// marked `guess:` where only the offset and use are known.

#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"

class CPhysSurfaceProperties;

// src: Source SDK mathlib/vector.h VectorCopy (component-wise copy)
inline void VectorCopy(const Vector& src, Vector& dst) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}
class CHitBox;

// guess: RnCollisionAttr_t (layout matches schema VPhysicsCollisionAttribute_t without its vtable)
struct RnCollisionAttr_t {
    RnCollisionAttr_t() {
        m_nInteractsAs = 0;
        m_nInteractsWith = 0;
        m_nInteractsExclude = 0;
        m_nHierarchyId = 0;
        m_nCollisionGroup = 0;
        m_nCollisionFunctionMask = 7;
        m_nEntityId = 0;
    } // mask 7: solid contact, trace query, touch event; store order fixed by the shipped dword merge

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
    CGameTrace() { Init(); }
    void Init(); // src: server.dll:0xb9ca20 (guess: name)
    // Member-wise copy; the shipped one is a separate leaf routine (server.dll:0xb4820, no .pdata entry)
    // that copies Vectors component by component, so callers always call it.
    CGameTrace& operator=(const CGameTrace& other);

    Vector m_vStartPos;                                // +0x00
    Vector m_vEndPos;                                  // +0x0c (ground height readers use .z)
    Vector m_vHitPoint;                                // +0x18 guess:
    Vector m_vHitNormal;                               // +0x24 (zeroed by Init; returned as ground normal)
    float m_flHitOffset;                               // +0x30 guess: (zeroed by Init)
    uint8_t m_eRayType;                                // +0x34 guess: (0xb4820 copies +0x34..+0x37 bytewise)
    bool m_bAllSolid;                                  // +0x35 guess:
    bool m_bExactHitPoint;                             // +0x36 guess:
    bool m_bHitSky;                                    // +0x37 guess:
    float m_flFraction;                                // +0x38 (1.0f after Init; std::sort key)
    uint64_t m_nContents;                              // +0x40 guess: (zeroed by Init)
    bool m_bStartInSolid;                              // +0x48
    const CPhysSurfaceProperties* m_pSurfaceProperties; // +0x50
    CBaseEntity* m_pEnt;                               // +0x58
    const CHitBox* m_pHitbox;                          // +0x60
    void* m_hBody;                                     // +0x68 guess: physics body handle
    void* m_hShape;                                    // +0x70 guess: physics shape handle
    RnCollisionAttr_t m_ShapeAttributes;               // +0x78
    Vector m_vStartPosLocal;                           // +0x98 guess:
    Vector m_vEndPosLocal;                             // +0xa4 guess:
    int32_t m_nTriangle;                               // +0xb0 (-1 after Init)
    int16_t m_nHitboxBoneIndex;                        // +0xb4 (-1 after Init)
    uint16_t m_nHitboxGroup;                           // +0xb6 guess: (0 after Init; copied as a word)
};
static_assert(offsetof(CGameTrace, m_flFraction) == 0x38, "CGameTrace::m_flFraction");
static_assert(offsetof(CGameTrace, m_bStartInSolid) == 0x48, "CGameTrace::m_bStartInSolid");
static_assert(offsetof(CGameTrace, m_pSurfaceProperties) == 0x50, "CGameTrace::m_pSurfaceProperties");
static_assert(offsetof(CGameTrace, m_ShapeAttributes) == 0x78, "CGameTrace::m_ShapeAttributes");
static_assert(offsetof(CGameTrace, m_nTriangle) == 0xb0, "CGameTrace::m_nTriangle");
static_assert(sizeof(CGameTrace) == 0xb8, "CGameTrace size");

typedef CGameTrace trace_t;
