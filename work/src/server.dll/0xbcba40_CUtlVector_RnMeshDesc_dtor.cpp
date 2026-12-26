// src: guess - CUtlVector<RnMeshDesc_t>::~CUtlVector (server.dll:0xbcba40, 210 B, 5 chunks;
//      destroys 0x98-byte RnMeshDesc_t elements containing CUtlString at +0x08 and RnMesh_t at +0x10).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include "source2/mathlib_types.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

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

template CUtlVector<RnMeshDesc_t>::~CUtlVector();
