// Navmesh nearby-area breadth-first search helper.
// src: server.dll:0xa3e100 (CollectAreasNearSegment; encloses 0xa4c390, 454 B, and 0xa4c5c0, 231 B, 5 chunks).
// Canonical recipe: game --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/server_nav_boundary_search.h"

// src: server.dll:0xa3e100 (encloses 0xa4c390 includeFunc and 0xa4c5c0 areaFunc; outer 0xa3e100 awaits
//      SDK Vector2D copy constructor in mathlib_types.h to trigger non-nothrow std::function heap alloc); guess: name
int CollectAreasNearSegment(
    CNavArea* pStartArea,
    const Vector2D& vSegA,
    const Vector2D& vSegB,
    float flMaxDist,
    CPathCostBase* pPathCost,
    CUtlVector<CNavArea*>* pOutAreas)
{
    if (pOutAreas == nullptr || g_pTheNavMesh == nullptr)
        return 0;

    NavSearchAreaFunc_t areaFunc = [pOutAreas](CNavArea& area, NavSearchAreaInfo_t* pInfo) -> NavSearchAreaResult_t {
        pOutAreas->AddToTail(&area);
        return NAV_SEARCH_AREA_CONTINUE;
    };

    NavIncludeAreaFunc_t includeFunc = [vSegA, vSegB, flMaxDist](CNavArea& area, NavIncludeAreaInfo_t& info) -> bool {
        NavPortalSegment portal;
        info.m_pArea->ComputePortal(&area, info.m_nEdge, info.m_nOtherEdge, &portal);
        return CalcDistBetweenNavSegments2D(vSegA, vSegB, NavVecAs2D(portal.m_vStart), NavVecAs2D(portal.m_vEnd)) <= flMaxDist;
    };

    CNavBreadthFirstSearch search(pPathCost->m_nHull, areaFunc);
    search.m_includeAreaFunc = includeFunc;
    search.SetPathCost(pPathCost);
    Vector vStart(vSegA.x, vSegA.y, pStartArea->GetZ(vSegA.x, vSegA.y));
    search.Search(pStartArea, &vStart, -1.0f);
    return pOutAreas->Count();
}
