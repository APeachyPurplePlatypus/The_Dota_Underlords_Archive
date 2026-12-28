// CUtlVector<T>::InsertMultipleBefore for VPhysics2 aggregate shape/body descriptors (src/physicslib/physaggregatedata.cpp).
// src: caller server.dll:0xbcc390 -> 0xbcdc00 (PhysPartNameEntry_t), 0xbcdd50 (RnCapsuleDesc_t),
//      0xbcded0 (RnHullDesc_t), 0xbce150 (RnMeshDesc_t), 0xbce330 (RnSphereDesc_t), 0xbce5a0 (VPhysXBodyPart_t);
//      companion dtors server.dll:0xbcba40 (~CUtlVector<RnMeshDesc_t>), 0xbcbee0 (~VPhysics2ShapeDef_t);
//      client twins client.dll:0xbe40e0, 0xbe4230, 0x8ca410, 0xbe43b0, 0xbe4590, 0xbe4800.
// Canonical tier1/physicslib recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/mathlib_types.h"
#include "source2/tier1_containers.h"

extern const Vector vec3_origin;           // src: server.dll:0x12557a0, client.dll:0x111d0b0
extern const matrix3x4_t g_MatrixIdentity; // src: server.dll:0x1255770

struct RnSphereDesc_t {
    RnSphereDesc_t()
        : m_nCollisionAttributeIndex(0)
        , m_nSurfacePropertyIndex(0)
        , m_vCenter(vec3_origin)
        , m_flRadius(0.0f) {
    }

    uint32_t m_nCollisionAttributeIndex; // +0x00
    uint32_t m_nSurfacePropertyIndex;    // +0x04
    CUtlString m_UserFriendlyName;       // +0x08
    Vector m_vCenter;                    // +0x10
    float m_flRadius;                    // +0x1c
};
static_assert(sizeof(RnSphereDesc_t) == 0x20, "RnSphereDesc_t size");

struct RnCapsule_t {
    RnCapsule_t() {
        memset(this, 0, sizeof(*this));
    }

    Vector m_vCenter[2]; // +0x00
    float m_flRadius;    // +0x18
};
static_assert(sizeof(RnCapsule_t) == 0x1c, "RnCapsule_t size");

struct RnCapsuleDesc_t {
    RnCapsuleDesc_t()
        : m_nCollisionAttributeIndex(0)
        , m_nSurfacePropertyIndex(0) {
    }

    uint32_t m_nCollisionAttributeIndex; // +0x00
    uint32_t m_nSurfacePropertyIndex;    // +0x04
    CUtlString m_UserFriendlyName;       // +0x08
    RnCapsule_t m_Capsule;               // +0x10
    uint32_t m_nFlags;                   // +0x2c
};
static_assert(sizeof(RnCapsuleDesc_t) == 0x30, "RnCapsuleDesc_t size");

struct RnHalfEdge_t {
    uint8_t m_nNext;
    uint8_t m_nTwin;
    uint8_t m_nOrigin;
    uint8_t m_nFace;
};

struct RnFace_t {
    uint8_t m_nEdge;
};

struct RnPlane_t {
    Vector m_vNormal;
    float m_flOffset;
};

struct RnHull_t {
    RnHull_t()
        : m_vCentroid(vec3_origin)
        , m_flMaxAngularRadius(0.0f)
        , m_vOrthographicAreas(vec3_origin)
        , m_MassProperties(g_MatrixIdentity)
        , m_flVolume(0.0f)
        , m_flSurfaceArea(0.0f)
        , m_nRegionCount(0) {
        m_vMinBounds = vec3_origin;
        m_vMaxBounds = vec3_origin;
        m_nFlags = 0;
    }
    ~RnHull_t();

    Vector m_vCentroid;                 // +0x00
    float m_flMaxAngularRadius;         // +0x0c
    CUtlVector<Vector> m_Vertices;      // +0x10
    CUtlVector<RnHalfEdge_t> m_Edges;   // +0x28
    CUtlVector<RnFace_t> m_Faces;       // +0x40
    CUtlVector<RnPlane_t> m_Planes;     // +0x58
    Vector m_vOrthographicAreas;        // +0x70
    matrix3x4_t m_MassProperties;       // +0x7c guess: name
    float m_flVolume;                   // +0xac
    float m_flSurfaceArea;              // +0xb0 guess: name
    uint32_t m_nRegionCount;            // +0xb4 guess: name
    Vector m_vMinBounds;                // +0xb8
    Vector m_vMaxBounds;                // +0xc4
    uint32_t m_nFlags;                  // +0xd0
};
static_assert(sizeof(RnHull_t) == 0xd8, "RnHull_t size");

struct RnHullDesc_t {
    RnHullDesc_t()
        : m_nCollisionAttributeIndex(0)
        , m_nSurfacePropertyIndex(0) {
    }

    uint32_t m_nCollisionAttributeIndex; // +0x00
    uint32_t m_nSurfacePropertyIndex;    // +0x04
    CUtlString m_UserFriendlyName;       // +0x08
    RnHull_t m_Hull;                     // +0x10
};
static_assert(sizeof(RnHullDesc_t) == 0xe8, "RnHullDesc_t size");

struct RnNode_t {
    Vector m_vMin;
    uint32_t m_nChildren;
    Vector m_vMax;
    uint32_t m_nTriangleOffset;
};

struct RnTriangle_t {
    int32_t m_nIndex[3];
};

struct RnWing_t {
    int32_t m_nIndex[3];
};

struct RnMesh_t {
    RnMesh_t()
        : m_vMin(vec3_origin)
        , m_vMax(vec3_origin)
        , m_vOrthographicAreas(vec3_origin) {
    }
    ~RnMesh_t();

    Vector m_vMin;                        // +0x00
    Vector m_vMax;                        // +0x0c
    CUtlVector<RnNode_t> m_Nodes;         // +0x18
    CUtlVector<Vector> m_Vertices;        // +0x30
    CUtlVector<RnTriangle_t> m_Triangles; // +0x48
    CUtlVector<RnWing_t> m_Wings;         // +0x60
    Vector m_vOrthographicAreas;          // +0x78
    uint32_t m_nFlags;                    // +0x84
};
static_assert(sizeof(RnMesh_t) == 0x88, "RnMesh_t size");

struct RnMeshDesc_t {
    RnMeshDesc_t()
        : m_nCollisionAttributeIndex(0)
        , m_nSurfacePropertyIndex(0) {
    }

    uint32_t m_nCollisionAttributeIndex; // +0x00
    uint32_t m_nSurfacePropertyIndex;    // +0x04
    CUtlString m_UserFriendlyName;       // +0x08
    RnMesh_t m_Mesh;                     // +0x10
};
static_assert(sizeof(RnMeshDesc_t) == 0x98, "RnMeshDesc_t size");

struct VPhysics2ShapeDef_t {
    CUtlVector<RnSphereDesc_t> m_Spheres;             // +0x00
    CUtlVector<RnCapsuleDesc_t> m_Capsules;           // +0x18
    CUtlVector<RnHullDesc_t> m_Hulls;                 // +0x30
    CUtlVector<RnMeshDesc_t> m_Meshes;                // +0x48
    CUtlVector<uint16_t> m_CollisionAttributeIndices; // +0x60
};
static_assert(sizeof(VPhysics2ShapeDef_t) == 0x78, "VPhysics2ShapeDef_t size");

// src: public Source 2 physicslib VPhysXBodyPart_t; shrink/dtor verified at server.dll:0xbcc750..0xbcc7d7 (calls ~VPhysics2ShapeDef_t at +0x08)
struct VPhysXBodyPart_t {
    VPhysXBodyPart_t()
        : m_nFlags(0)
        , m_flMass(0.0f)
        , m_flInertiaScale(0.0f)
        , m_flLinearDamping(0.0f)
        , m_flAngularDamping(0.0f)
        , m_nCollisionAttributeIndex(0)
        , m_bOverrideMassCenter(false)
        , m_vMassCenterOverride(vec3_origin) {
    }

    uint32_t m_nFlags;                            // +0x00
    float m_flMass;                               // +0x04
    VPhysics2ShapeDef_t m_rnShape;                // +0x08
    CUtlVector<uint16_t> m_nShapeMaterialIndices; // +0x80 guess: name
    float m_flInertiaScale;                       // +0x98 guess: name
    float m_flLinearDamping;                      // +0x9c guess: name
    float m_flAngularDamping;                     // +0xa0 guess: name
    uint32_t m_nCollisionAttributeIndex;          // +0xa4 guess: name
    bool m_bOverrideMassCenter;                   // +0xa8
    Vector m_vMassCenterOverride;                 // +0xac
};
static_assert(sizeof(VPhysXBodyPart_t) == 0xb8, "VPhysXBodyPart_t size");

// src: server.dll:0xbcd3cf..0xbcd4f0 (part index + name hash + name sorted by V_qsort; guess: struct name)
struct PhysPartNameEntry_t {
    int32_t m_nPartIndex;       // +0x00
    CUtlStringToken m_NameHash; // +0x04
    CUtlString m_Name;          // +0x08
};
static_assert(sizeof(PhysPartNameEntry_t) == 0x10, "PhysPartNameEntry_t size");

// src: server.dll:0xbcdc00 (326 B, 6 chunks), client.dll:0xbe40e0 (326 B, 6 chunks)
template int CUtlVector<PhysPartNameEntry_t>::InsertMultipleBefore(int, int);

// src: server.dll:0xbcdd50 (378 B, 6 chunks), client.dll:0xbe4230 (378 B, 6 chunks)
template int CUtlVector<RnCapsuleDesc_t>::InsertMultipleBefore(int, int);

// src: server.dll:0xbcded0 (631 B, 7 chunks), client.dll:0x8ca410 (631 B, 7 chunks)
template int CUtlVector<RnHullDesc_t>::InsertMultipleBefore(int, int);

// src: server.dll:0xbce150 (472 B, 7 chunks), client.dll:0xbe43b0 (472 B, 7 chunks)
template int CUtlVector<RnMeshDesc_t>::InsertMultipleBefore(int, int);

// src: server.dll:0xbce330 (609 B, 6 chunks), client.dll:0xbe4590 (609 B, 6 chunks)
template int CUtlVector<RnSphereDesc_t>::InsertMultipleBefore(int, int);

// src: server.dll:0xbce5a0 (494 B, 7 chunks), client.dll:0xbe4800 (494 B, 7 chunks)
template int CUtlVector<VPhysXBodyPart_t>::InsertMultipleBefore(int, int);
