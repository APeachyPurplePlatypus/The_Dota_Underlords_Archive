#pragma once
// Standalone Source 2 RayTracingEnvironment CMemberFunctor8<...> declarations (Phase 18 Milestone 3).
// src: RTTI (`.?AV?$CMemberFunctor8@PEAVRayTracingEnvironment@@P81@EAAXHPEBHHPEBUTriangleBounds_t@@VVector@@2HPEAVCUtlMultiJobProcessor@@@ZHPEAHHPEAU2@V3@V3@HPEAV4@V?$CRefCounted1@VCFunctor@@V?$CRefCountServiceBase@$00VCRefMT@@@@@@VCFuncMemPolicyNone@@@@`,
//            `.?AV?$CMemberFunctor8@PEAVRayTracingEnvironment@@P81@EBAXHHPEAUSplitStats_t@@PEBHHPEBUTriangleBounds_t@@VVector@@3@ZHHPEAU2@PEBHHPEBU3@V4@V4@V?$CRefCounted1@VCFunctor@@V?$CRefCountServiceBase@$00VCRefMT@@@@@@VCFuncMemPolicyNone@@@@` in client.dll);
//      RayTracingEnvironment ctor client.dll:0x8bd340..0x8bd4bf, AddTriangle 0xbedcb0 (1,212 B, 3-chunk chain);
//      verified against client.dll:0xbedb20 (112 B, exact-refs) and client.dll:0xbedb90 (112 B, exact-refs).
// Canonical recipe: area=tier1 (`14.29.30037` / `14.29.30148`, `--profile valve`, `/Iwork/include /Iwork/include/source2`,
//                   0 opaque filler).

#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

#include "source2/mathlib/vector.h"
#include "source2/tier1/utlvector.h"
#include "../../src/client.dll/include/utlblockmemory.h"

// Forward-declared as `class Vector2D` matching public/mathlib/vector2d.h and shipped
// "CUtlBlockMemory<class Vector2D,int>::ChangeSize" at client.dll:0x8cdfe0 / 0xea39d8.
class Vector2D;
struct TriangleBounds_t;
struct SplitStats_t;
struct CacheOptimizedKDNode;
struct LightDesc_t;
class CUtlMultiJobProcessor;

extern Vector2D vec2_origin; // src: public/mathlib/vector2d.h

// src: public/mathlib/ssemath.h FourVectors (3x __m128, 0x30 B, 16-byte aligned; client.dll:0x8bd474..0x8bd47c)
struct alignas(16) FourVectors {
    __m128 x; // +0x00
    __m128 y; // +0x10
    __m128 z; // +0x20
};
static_assert(sizeof(FourVectors) == 0x30, "FourVectors size");

// src: public/raytrace.h (Source SDK); shipped name string in client.dll:0x8cde30 is "struct CacheOptimizedTriangle_t".
struct TriIntersectData_t {
    Vector m_vNormal;                  // +0x00
    float m_flD;                       // +0x0c
    int32_t m_nTriangleID;             // +0x10
    float m_ProjectedEdgeEquations[6]; // +0x14
    uint8_t m_nCoordSelect0;           // +0x2c
    uint8_t m_nCoordSelect1;           // +0x2d
    uint16_t m_nFlags;                 // +0x2e
};

struct TriGeometryData_t {
    int32_t m_nTriangleID;      // +0x00
    float m_VertexCoordData[9]; // +0x04
    uint16_t m_nFlags;          // +0x28
};

struct CacheOptimizedTriangle_t {
    union {
        TriIntersectData_t m_IntersectData;
        TriGeometryData_t m_GeometryData;
    } m_Data;
};
static_assert(sizeof(CacheOptimizedTriangle_t) == 0x30, "CacheOptimizedTriangle_t size");

enum {
    RTE_FLAGS_DONT_STORE_TRIANGLE_COLORS = 0x20000,
    RTE_FLAGS_DONT_STORE_TRIANGLE_MATERIALS = 0x40000,
    RTE_FLAGS_STORE_TRIANGLE_UVS = 0x80000, // guess: name; tested in client.dll:0xbedcb0
};

// Complete single-inheritance class definition guarantees 8-byte MSVC member-function pointer ABI.
// src: public/raytrace.h; all fields verified in ctor client.dll:0x8bd340..0x8bd4bf, 0xbf0918..0xbf0b45, and AddTriangle 0xbedcb0.
class RayTracingEnvironment {
public:
    uint32_t Flags;                                                                                             // +0x00
    Vector m_MinBound;                                                                                          // +0x04 (0x8bd48e, 0xbf0b30)
    Vector m_MaxBound;                                                                                          // +0x10 (0x8bd4a3, 0xbf0b45; natural 4 B pad +0x1c..+0x1f)
    void* m_pUserData;                                                                                          // +0x20 (0x8bd483; natural 8 B pad +0x28..+0x2f; guess: name)
    FourVectors BackgroundColor;                                                                                // +0x30 (0x8bd474..0x8bd47c)
    CUtlVector<CacheOptimizedKDNode> OptimizedKDTree;                                                           // +0x60 (0x8bd348..0x8bd358, 0xbf0918)
    CUtlVector<CacheOptimizedTriangle_t, CUtlBlockMemory<CacheOptimizedTriangle_t, int>> OptimizedTriangleList; // +0x78
    CUtlVector<int32_t> TriangleIndexList;                                                                      // +0x90 (0x8bd386..0x8bd394, 0xbf0968)
    CUtlVector<LightDesc_t> LightList;                                                                          // +0xa8 (0x8bd39b..0x8bd3a9)
    CUtlVector<Vector> TriangleColors;                                                                          // +0xc0
    CUtlVector<void*> TriangleMaterials;                                                                        // +0xd8
    CUtlVector<Vector2D, CUtlBlockMemory<Vector2D, int>> m_TriangleUVs;                                         // +0xf0 (guess: name)

    // src: client.dll:0xbedcb0 (1,212 B, 3-chunk chain)
    int AddTriangle(int32_t id, const Vector& v1, const Vector& v2, const Vector& v3,
                    const Vector& color, uint16_t flags, void* pMaterial);
};
static_assert(offsetof(RayTracingEnvironment, m_MinBound) == 0x04, "RayTracingEnvironment::m_MinBound");
static_assert(offsetof(RayTracingEnvironment, m_MaxBound) == 0x10, "RayTracingEnvironment::m_MaxBound");
static_assert(offsetof(RayTracingEnvironment, m_pUserData) == 0x20, "RayTracingEnvironment::m_pUserData");
static_assert(offsetof(RayTracingEnvironment, BackgroundColor) == 0x30, "RayTracingEnvironment::BackgroundColor");
static_assert(offsetof(RayTracingEnvironment, OptimizedKDTree) == 0x60, "RayTracingEnvironment::OptimizedKDTree");
static_assert(offsetof(RayTracingEnvironment, OptimizedTriangleList) == 0x78, "RayTracingEnvironment::OptimizedTriangleList");
static_assert(offsetof(RayTracingEnvironment, TriangleIndexList) == 0x90, "RayTracingEnvironment::TriangleIndexList");
static_assert(offsetof(RayTracingEnvironment, LightList) == 0xa8, "RayTracingEnvironment::LightList");
static_assert(offsetof(RayTracingEnvironment, TriangleColors) == 0xc0, "RayTracingEnvironment::TriangleColors");
static_assert(offsetof(RayTracingEnvironment, TriangleMaterials) == 0xd8, "RayTracingEnvironment::TriangleMaterials");
static_assert(offsetof(RayTracingEnvironment, m_TriangleUVs) == 0xf0, "RayTracingEnvironment::m_TriangleUVs");

// src: public/tier1/functors.h (CRefCounted1<CFunctor, CRefCountServiceBase<true, CRefMT>>, sizeof 0x20)
class CFunctorRayTraceBase {
public:
    virtual ~CFunctorRayTraceBase();
    virtual void operator()() = 0;

    // volatile: MT reference count (CRefMT)
    volatile long m_nRefCount; // +0x08
    uint64_t m_nQueueNext;     // +0x10
    uint64_t m_nFlags;         // +0x18
};
static_assert(sizeof(CFunctorRayTraceBase) == 0x20, "CFunctorRayTraceBase size");

template <typename OBJ_TYPE_PTR, typename FUNCTION_TYPE,
          typename P1, typename P2, typename P3, typename P4,
          typename P5, typename P6, typename P7, typename P8>
class CMemberFunctor8 : public CFunctorRayTraceBase {
public:
    void operator()() override {
        (m_pObject->*m_pfnProxied)(m_Param1, m_Param2, m_Param3, m_Param4,
                                   m_Param5, m_Param6, m_Param7, m_Param8);
    }

    FUNCTION_TYPE m_pfnProxied; // +0x20
    OBJ_TYPE_PTR m_pObject;     // +0x28
    P1 m_Param1;
    P2 m_Param2;
    P3 m_Param3;
    P4 m_Param4;
    P5 m_Param5;
    P6 m_Param6;
    P7 m_Param7;
    P8 m_Param8;
};

using FnRayTraceBuildNode = void (RayTracingEnvironment::*)(
    int, const int*, int, const TriangleBounds_t*, Vector, Vector, int, CUtlMultiJobProcessor*);
using FnRayTraceSplitStats = void (RayTracingEnvironment::*)(
    int, int, SplitStats_t*, const int*, int, const TriangleBounds_t*, Vector, Vector) const;

using CRayTraceBuildNodeFunctor = CMemberFunctor8<
    RayTracingEnvironment*, FnRayTraceBuildNode,
    int, int*, int, TriangleBounds_t*, Vector, Vector, int, CUtlMultiJobProcessor*>;

using CRayTraceSplitStatsFunctor = CMemberFunctor8<
    RayTracingEnvironment*, FnRayTraceSplitStats,
    int, int, SplitStats_t*, const int*, int, const TriangleBounds_t*, Vector, Vector>;
