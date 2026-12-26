// src: guess - VPhysics2ShapeDef_t::~VPhysics2ShapeDef_t (server.dll:0xbcbee0;
//      destroys spheres (0x20), capsules (0x30), hulls (0xe8), meshes (0x98), and collision attribute indices).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include "source2/mathlib_types.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct RnSphereDesc_t {
    uint32_t m_nCollisionAttributeIndex; // +0x00
    uint32_t m_nSurfacePropertyIndex;    // +0x04
    CUtlString m_UserFriendlyName;       // +0x08
    Vector m_vCenter;                    // +0x10
    float m_flRadius;                    // +0x1c
};
static_assert(sizeof(RnSphereDesc_t) == 0x20, "RnSphereDesc_t size");

struct RnCapsuleDesc_t {
    uint32_t m_nCollisionAttributeIndex; // +0x00
    uint32_t m_nSurfacePropertyIndex;    // +0x04
    CUtlString m_UserFriendlyName;       // +0x08
    Vector m_vCenter0;                   // +0x10
    Vector m_vCenter1;                   // +0x1c
    float m_flRadius;                    // +0x28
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
    ~RnHull_t();

    Vector m_vCentroid;                 // +0x00
    float m_flMaxAngularRadius;         // +0x0c
    CUtlVector<Vector> m_Vertices;      // +0x10
    CUtlVector<RnHalfEdge_t> m_Edges;   // +0x28
    CUtlVector<RnFace_t> m_Faces;       // +0x40
    CUtlVector<RnPlane_t> m_Planes;     // +0x58
    Vector m_vMinBounds;                // +0x70
    Vector m_vMaxBounds;                // +0x7c
    Vector m_vOrthographicAreas;        // +0x88
    float m_flVolume;                   // +0x94
    matrix3x4_t m_LocalTransform;       // +0x98
    uint32_t m_nFlags;                  // +0xc8
    void* m_pRegionSVM;                 // +0xd0
};
static_assert(sizeof(RnHull_t) == 0xd8, "RnHull_t size");

struct RnHullDesc_t {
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
    ~RnMesh_t();

    Vector m_vMin;                       // +0x00
    Vector m_vMax;                       // +0x0c
    CUtlVector<RnNode_t> m_Nodes;        // +0x18
    CUtlVector<Vector> m_Vertices;       // +0x30
    CUtlVector<RnTriangle_t> m_Triangles;// +0x48
    CUtlVector<RnWing_t> m_Wings;        // +0x60
    Vector m_vOrthographicAreas;         // +0x78
    uint32_t m_nFlags;                   // +0x84
};
static_assert(sizeof(RnMesh_t) == 0x88, "RnMesh_t size");

struct RnMeshDesc_t {
    uint32_t m_nCollisionAttributeIndex; // +0x00
    uint32_t m_nSurfacePropertyIndex;    // +0x04
    CUtlString m_UserFriendlyName;       // +0x08
    RnMesh_t m_Mesh;                     // +0x10
};
static_assert(sizeof(RnMeshDesc_t) == 0x98, "RnMeshDesc_t size");

extern template CUtlVector<RnHullDesc_t>::~CUtlVector();
extern template CUtlVector<RnMeshDesc_t>::~CUtlVector();

struct VPhysics2ShapeDef_t {
    ~VPhysics2ShapeDef_t();

    CUtlVector<RnSphereDesc_t> m_Spheres;          // +0x00
    CUtlVector<RnCapsuleDesc_t> m_Capsules;        // +0x18
    CUtlVector<RnHullDesc_t> m_Hulls;              // +0x30
    CUtlVector<RnMeshDesc_t> m_Meshes;             // +0x48
    CUtlVector<uint16_t> m_CollisionAttributeIndices; // +0x60
};

VPhysics2ShapeDef_t::~VPhysics2ShapeDef_t() {}
