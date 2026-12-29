// src: server.dll:0xbcbb20 (576 B, 3 chunks), client.dll:0xbe2340 (576 B, 3 chunks);
//      vphysics2 / physaggregatedata.cpp; PhysPartInput_t layout verified against ctor server.dll:0xbcb8e0,
//      AddCapsule 0xbcc0a0, and consumer 0xbcc390; calls IVPhysics2 slots 35 & 40 via g_pPhysics2
//      (server.dll:0x1254548, client.dll:0x111be48).
// Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>

#include "source2/server_gamemovement.h"
#include "source2/interfaces/ivphysics2.h"
#include "source2/vphysics2_shape_def.h"

// guess: struct name; 64-byte capsule shape input entry in PhysPartInput_t::m_Capsules
struct PhysCapsuleShapeInput_t {
    RnCapsule_t m_Capsule;    // +0x00
    RnCollisionAttr_t m_Attr; // +0x20
};
static_assert(sizeof(PhysCapsuleShapeInput_t) == 0x40, "PhysCapsuleShapeInput_t size");

// guess: struct name; 0x28-byte hull/mesh pointer + collision attr entry (stride 0x28 in server.dll:0xbcbb6d/0xbcbbad)
struct PhysShapePtrInput_t {
    void* m_pShape;           // +0x00
    RnCollisionAttr_t m_Attr; // +0x08
};
static_assert(sizeof(PhysShapePtrInput_t) == 0x28, "PhysShapePtrInput_t size");

// guess: struct/method names; src: ctor server.dll:0xbcb8e0, dtor 0xbcbb20, AddCapsule 0xbcc0a0, consumer 0xbcc390
struct PhysPartInput_t {
    float m_flMass;                                 // +0x00
    const char* m_pszName;                          // +0x08
    bool m_bFreeShapes;                             // +0x10
    matrix3x4_t m_Transform;                        // +0x14
    const void* m_pSurfaceProperty;                 // +0x48
    CUtlVector<void*> m_Spheres;                    // +0x50
    CUtlVector<PhysCapsuleShapeInput_t> m_Capsules; // +0x68
    CUtlVector<PhysShapePtrInput_t> m_Hulls;        // +0x80
    CUtlVector<PhysShapePtrInput_t> m_Meshes;       // +0x98

    ~PhysPartInput_t();
};
static_assert(offsetof(PhysPartInput_t, m_bFreeShapes) == 0x10, "PhysPartInput_t::m_bFreeShapes offset");
static_assert(offsetof(PhysPartInput_t, m_Spheres) == 0x50, "PhysPartInput_t::m_Spheres offset");
static_assert(offsetof(PhysPartInput_t, m_Capsules) == 0x68, "PhysPartInput_t::m_Capsules offset");
static_assert(offsetof(PhysPartInput_t, m_Hulls) == 0x80, "PhysPartInput_t::m_Hulls offset");
static_assert(offsetof(PhysPartInput_t, m_Meshes) == 0x98, "PhysPartInput_t::m_Meshes offset");
static_assert(sizeof(PhysPartInput_t) == 0xb0, "PhysPartInput_t size");

// server.dll:0xbcbb20 (576 B, 3 chunks), client.dll:0xbe2340 (576 B, 3 chunks)
PhysPartInput_t::~PhysPartInput_t() {
    if (m_bFreeShapes) {
        for (int i = 0; i < m_Hulls.Count(); ++i) {
            g_pPhysics2->DestroyPhysicsHull(m_Hulls[i].m_pShape);
        }
        for (int i = 0; i < m_Meshes.Count(); ++i) {
            g_pPhysics2->DestroyPhysicsMesh(m_Meshes[i].m_pShape);
        }
    }
}
