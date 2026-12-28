// src: server.dll:0xbcc0a0 (324 B, 5 chunks), client.dll:0xbe2580 (324 B, 5 chunks);
//      called by server.dll:0x0ad200 @ 0x0ad2e9 right before 0xbcc390 (physaggregatedata.cpp);
//      PhysPartInput_t layout verified against ctor server.dll:0xbcb8e0, dtor 0xbcbb20, and consumer 0xbcc390;
//      public Source 2 physicslib RnCapsule_t / RnCollisionAttr_t.
// Canonical tier1/physicslib recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/tier1/utlvector.h"

struct RnCapsule_t {
    Vector m_vCenter[2]; // +0x00
    float m_flRadius;    // +0x18
};
static_assert(sizeof(RnCapsule_t) == 0x1c, "RnCapsule_t size");

// src: server.dll:0x0ad290..0x0ad2af (32 B collision attribute block passed in r8; matches gamemovement.h RnCollisionAttr_t)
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

// guess: struct name; 64-byte capsule shape input entry in PhysPartInput_t::m_Capsules
struct PhysCapsuleShapeInput_t {
    RnCapsule_t m_Capsule;            // +0x00
    RnCollisionAttr_t m_Attr;         // +0x20
};
static_assert(sizeof(PhysCapsuleShapeInput_t) == 0x40, "PhysCapsuleShapeInput_t size");

// guess: struct name; 0x28-byte hull/mesh pointer + collision attr entry (stride 0x28 in dtor server.dll:0xbcbb6d/0xbcbbad)
struct PhysShapePtrInput_t {
    void* m_pShape;                   // +0x00
    RnCollisionAttr_t m_Attr;         // +0x08
};
static_assert(sizeof(PhysShapePtrInput_t) == 0x28, "PhysShapePtrInput_t size");

// guess: struct/method names; src: ctor server.dll:0xbcb8e0, dtor 0xbcbb20, consumer 0xbcc390 (0xb0 B part input)
struct PhysPartInput_t {
    float m_flMass;                                 // +0x00 (natural 4 B pad at +0x04..+0x07)
    const char* m_pszName;                          // +0x08
    bool m_bFreeShapes;                             // +0x10 guess: name (ctor 0xbcb92d, dtor 0xbcbb2f guards hull/mesh free; natural 3 B pad at +0x11..+0x13)
    matrix3x4_t m_Transform;                        // +0x14 (natural 4 B pad at +0x44..+0x47)
    const void* m_pSurfaceProperty;                 // +0x48 guess: name (zeroed in ctor 0xbcb922, read at 0xbcc81f)
    CUtlVector<void*> m_Spheres;                    // +0x50
    CUtlVector<PhysCapsuleShapeInput_t> m_Capsules; // +0x68
    CUtlVector<PhysShapePtrInput_t> m_Hulls;        // +0x80
    CUtlVector<PhysShapePtrInput_t> m_Meshes;       // +0x98

    void AddCapsule(const RnCapsule_t& capsule, const RnCollisionAttr_t& attr);
};
static_assert(offsetof(PhysPartInput_t, m_pszName) == 0x08, "PhysPartInput_t::m_pszName offset");
static_assert(offsetof(PhysPartInput_t, m_bFreeShapes) == 0x10, "PhysPartInput_t::m_bFreeShapes offset");
static_assert(offsetof(PhysPartInput_t, m_Transform) == 0x14, "PhysPartInput_t::m_Transform offset");
static_assert(offsetof(PhysPartInput_t, m_pSurfaceProperty) == 0x48, "PhysPartInput_t::m_pSurfaceProperty offset");
static_assert(offsetof(PhysPartInput_t, m_Spheres) == 0x50, "PhysPartInput_t::m_Spheres offset");
static_assert(offsetof(PhysPartInput_t, m_Capsules) == 0x68, "PhysPartInput_t::m_Capsules offset");
static_assert(offsetof(PhysPartInput_t, m_Hulls) == 0x80, "PhysPartInput_t::m_Hulls offset");
static_assert(offsetof(PhysPartInput_t, m_Meshes) == 0x98, "PhysPartInput_t::m_Meshes offset");
static_assert(sizeof(PhysPartInput_t) == 0xb0, "PhysPartInput_t size");

// src: server.dll:0xbcc0a0 (324 B, 5 chunks), client.dll:0xbe2580 (324 B, 5 chunks)
void PhysPartInput_t::AddCapsule(const RnCapsule_t& capsule, const RnCollisionAttr_t& attr) {
    PhysCapsuleShapeInput_t entry;
    entry.m_Capsule = capsule;
    entry.m_Attr = attr;
    m_Capsules.AddToTail(entry);
}
