// Reconstructed Source 2 Translation Unit: raytrace/member_functor8_instances.cpp (Phase 18 Milestone 3)
// src: RTTI CMemberFunctor8<RayTracingEnvironment*, ...> in client.dll;
//      verified against client.dll:0xbedb20 (112 B, exact-refs) and client.dll:0xbedb90 (112 B, exact-refs).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include /Iwork/include/source2`,
//                   0 `/d2`, 0 `/fp:fast`, 0 `/Ob3`).

#include "source2/particles_raytrace_p18.h"

template class CMemberFunctor8<
    RayTracingEnvironment*, FnRayTraceBuildNode,
    int, int*, int, TriangleBounds_t*, Vector, Vector, int, CUtlMultiJobProcessor*>;

template class CMemberFunctor8<
    RayTracingEnvironment*, FnRayTraceSplitStats,
    int, int, SplitStats_t*, const int*, int, const TriangleBounds_t*, Vector, Vector>;
