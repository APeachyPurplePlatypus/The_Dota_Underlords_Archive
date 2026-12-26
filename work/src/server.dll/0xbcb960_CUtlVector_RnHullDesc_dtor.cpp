// src: guess - CUtlVector<RnHullDesc_t>::~CUtlVector (server.dll:0xbcb960, 210 B, 5 chunks;
//      destroys 0xe8-byte RnHullDesc_t elements containing CUtlString at +0x08 and RnHull_t at +0x10).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include "source2/mathlib_types.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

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

template CUtlVector<RnHullDesc_t>::~CUtlVector();
