#pragma once
// Standalone Source 2 RayTracingEnvironment CMemberFunctor8<...> declarations (Phase 18 Milestone 3).
// src: RTTI (`.?AV?$CMemberFunctor8@PEAVRayTracingEnvironment@@P81@EAAXHPEBHHPEBUTriangleBounds_t@@VVector@@2HPEAVCUtlMultiJobProcessor@@@ZHPEAHHPEAU2@V3@V3@HPEAV4@V?$CRefCounted1@VCFunctor@@V?$CRefCountServiceBase@$00VCRefMT@@@@@@VCFuncMemPolicyNone@@@@`,
//            `.?AV?$CMemberFunctor8@PEAVRayTracingEnvironment@@P81@EBAXHHPEAUSplitStats_t@@PEBHHPEBUTriangleBounds_t@@VVector@@3@ZHHPEAU2@PEBHHPEBU3@V4@V4@V?$CRefCounted1@VCFunctor@@V?$CRefCountServiceBase@$00VCRefMT@@@@@@VCFuncMemPolicyNone@@@@` in client.dll);
//      verified against client.dll:0xbedb20 (112 B, exact-refs) and client.dll:0xbedb90 (112 B, exact-refs).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include /Iwork/include/source2`,
//                   0 `/d2`, 0 `/fp:fast`; reads mathlib_types.h read-only; 0 opaque filler).

#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib_types.h"

struct TriangleBounds_t;
struct SplitStats_t;
class CUtlMultiJobProcessor;

// Complete single-inheritance class definition guarantees 8-byte MSVC member-function pointer ABI.
class RayTracingEnvironment {
public:
    int32_t m_nBuildState;
};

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
