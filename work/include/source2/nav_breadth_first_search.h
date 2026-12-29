#pragma once
// The breadth first search over nav areas and the SearchSurroundingAreas functions built on it (public Source SDK 2013
// game/server/nav_pathfind.h has the latter as templates).
// src: RTTI .?AVCNavBreadthFirstSearch@@ (vtable server.dll:0xfac760), .?AVCNavShortestPathCost@@ : .?AVCPathCostBase@@ : .?AVIPathCost@@
//      (vtables 0xfac7d0, 0xfac828), str "CNavBreadthFirstSearch:BreadthFirstSearchCore"; offsets from server.dll:0x9deb90, 0x9dff10,
//      0xa563a0, 0xa3be20 and the constructor expanded at 0xa3cffa. Member names are guesses.
// server_entity_dtors_wave37.cpp, nav_path_cost_core_g14.h and server_nav_shortest_path.h have older views of these classes.

#include <stddef.h>
#include <stdint.h>

#include <functional>

#include "source2/navlib_volumes.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_path_cost_recorder.h"
#include "source2/tier0/basetypes.h"
#include "source2/tier1/utlhashtable.h"

enum NavSearchAreaResult_t : int { // enum name from RTTI, value names are guesses; as in nav_func_ref.h
    NAV_SEARCH_AREA_STOP = 0,
    NAV_SEARCH_AREA_CONTINUE = 1,
    NAV_SEARCH_AREA_SKIP = 2, // 0xa3be20 does not go on from this area
};

struct NavSearchAreaInfo_t { // name from RTTI; built at server.dll:0xa3bfa0
    CNavArea* m_pParent; // +0x00
    float m_flDistance;  // +0x08
};
static_assert(sizeof(NavSearchAreaInfo_t) == 0x10, "NavSearchAreaInfo_t size");

struct NavIncludeAreaInfo_t { // name from RTTI (server.dll:0xfaadd8, 0xfaac50)
    const CNavArea* m_pArea; // +0x00
    int32_t m_nEdge;         // +0x08
    int32_t m_nOtherEdge;    // +0x0c
};
static_assert(sizeof(NavIncludeAreaInfo_t) == 0x10, "NavIncludeAreaInfo_t size");

typedef std::function<NavSearchAreaResult_t(CNavArea&, NavSearchAreaInfo_t*)> NavSearchAreaFunc_t;
typedef std::function<bool(CNavArea&, NavIncludeAreaInfo_t&)> NavIncludeAreaFunc_t;

class CPathCostBase : public IPathCost {
public:
    explicit CPathCostBase(int nHull = 0) : m_nHull(nHull) {} // m_nHull read via CPathCostBase* at server.dll:0xa3fca0, 0xa3f880, 0xa3e100
    ~CPathCostBase() override {} // expanded with its vtable store at server.dll:0x9e012a
    bool IsAreaTraversable(CNavArea* pFromArea, CNavArea* pArea) override { return true; } // server.dll:0x951f0

    int m_nHull; // +0x08
};
static_assert(sizeof(CPathCostBase) == 0x10, "CPathCostBase size");

class CNavShortestPathCost : public CPathCostBase {
public:
    explicit CNavShortestPathCost(int nHull) : CPathCostBase(nHull) {}

    bool PcSlot2() override;                // server.dll:0x9de5b0
    bool PcSlot3() override;                // server.dll:0x951f0
    void ComputeAreaCost(float* pCostOut, CNavArea* pArea, CNavArea* pFromArea, int nArg4, int nArg5, bool bArg6, void* pArg7) override; // server.dll:0x9de650
    void PcSlot5(float* pCostOut) override; // server.dll:0x9de7a0
    void PcSlot6(float* pCostOut) override; // server.dll:0x9de7e0
};
static_assert(sizeof(CNavShortestPathCost) == 0x10, "CNavShortestPathCost size");

class CNavBreadthFirstSearch {
public:
    enum { DEFAULT_CONNECTIONS = 0x1d }; // the constructor's value for m_nConnections

    explicit CNavBreadthFirstSearch(int nHull)
        : m_searchedAreas(1024), m_nConnections(DEFAULT_CONNECTIONS), m_pPathCost(&m_shortestPathCost), m_shortestPathCost(nHull) {}
    // Expanded at server.dll:0xa3cffa, 0xa3fca0, 0xa3f880, 0xa3e100. Delegating constructor emits the base vtable store after member init.
    template <class Functor>
    CNavBreadthFirstSearch(int nHull, Functor& func) : CNavBreadthFirstSearch(nHull) {
        m_areaFunc = std::ref(func);
    }
    virtual ~CNavBreadthFirstSearch() {} // server.dll:0x9dea90

    void SetPathCost(IPathCost* pPathCost) { // expanded at server.dll:0xa56486
        if (pPathCost)
            m_pPathCost = pPathCost;
    }

    // Starts at pPos, or at the center of the area without one. src: server.dll:0xa3c070
    void Search(CNavArea* pStartArea, const Vector* pPos, float flMaxRange);

    // Starts at the point of the mesh nearest to pos. Expanded at server.dll:0xa3d207. guess: that this is a function of the class
    void Search(const Vector& pos, float flMaxRange) {
        // The hull is read behind the vtable of whatever path cost is set
        const CPathCostBase* pPathCost = m_pPathCost ? static_cast<CPathCostBase*>(m_pPathCost) : &m_shortestPathCost;
        Vector vecNearest;
        CNavArea* pStartArea = g_pTheNavMesh->GetNearestNavArea(pos, pPathCost->m_nHull, 16, &vecNearest);
        if (!pStartArea)
            return;
        if (flMaxRange >= 0.0f)
            flMaxRange = Max(flMaxRange - pos.DistTo(vecNearest), 0.0f);
        Search(pStartArea, &vecNearest, flMaxRange);
    }

    CUtlHashtable<CNavArea*, NavSearchAreaInfo_t> m_searchedAreas; // +0x08
    int m_nConnections;                                           // +0x28 which connections are followed (0xbc89d0)
    NavSearchAreaFunc_t m_areaFunc;                               // +0x30 called for each area found
    NavIncludeAreaFunc_t m_includeAreaFunc;                       // +0x70 called to filter candidate portals (0xa3fca0, 0xa3f880, 0xa3e100)
    IPathCost* m_pPathCost;                                       // +0xb0
    CNavShortestPathCost m_shortestPathCost;                      // +0xb8
};
static_assert(offsetof(CNavBreadthFirstSearch, m_nConnections) == 0x28, "CNavBreadthFirstSearch::m_nConnections");
static_assert(offsetof(CNavBreadthFirstSearch, m_areaFunc) == 0x30, "CNavBreadthFirstSearch::m_areaFunc");
static_assert(offsetof(CNavBreadthFirstSearch, m_pPathCost) == 0xb0, "CNavBreadthFirstSearch::m_pPathCost");
static_assert(sizeof(CNavBreadthFirstSearch) == 0xc8, "CNavBreadthFirstSearch size");

// src: server.dll:0x9deb90, 0x9dee80; name and body as in the public SDK
void SearchSurroundingAreas(CNavArea* startArea, int nHull, const NavSearchAreaFunc_t& func, float maxRange, int connections);
void SearchSurroundingAreas(CNavArea* startArea, const Vector& startPos, int nHull, const NavSearchAreaFunc_t& func, float maxRange, int connections);

// Expanded at server.dll:0x9e0082 with the functor by reference. guess: that this is a template like the SDK's
template <class Functor>
inline void SearchSurroundingAreas(CNavArea* startArea, int nHull, Functor& func, float maxRange, int connections) {
    if (startArea == nullptr || g_pTheNavMesh == nullptr)
        return;

    CNavBreadthFirstSearch search(nHull);
    search.m_areaFunc = std::ref(func);
    search.m_nConnections = connections;
    search.Search(startArea, nullptr, maxRange);
}

// src: RTTI .?AV?$_Func_impl_no_alloc@V?$reference_wrapper@VSelectCollector@@@std@@...; public Source SDK 2013 nav_edit.cpp
class SelectCollector {
public:
    explicit SelectCollector(NavAreaSet* pSelectedSet) : m_count(0), m_pSelectedSet(pSelectedSet) {}

    NavSearchAreaResult_t operator()(CNavArea& area, NavSearchAreaInfo_t* pInfo); // src: server.dll:0x9dfda0

    int m_count;                // +0x00
    NavAreaSet* m_pSelectedSet; // +0x08
};
