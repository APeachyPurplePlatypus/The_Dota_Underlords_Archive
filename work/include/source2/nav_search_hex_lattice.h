#pragma once
// Search for a position on the nav mesh: a breadth first search collects the areas in range, then the points of a hexagonal lattice on
// them are passed to a functor, ring by ring with a growing scale, nearest first.
// src: RTTI .?AVCNavSearchHexLattice@@ (vtable server.dll:0xfab278) : .?AVCNavBreadthFirstSearch@@; offsets from the constructor 0xa3cff0
//      and 0xa3d1f0; size from the deleting destructor 0xa3d1b0. Member and method names are guesses.
// utility_scalar_dtors.h has an older view of this class with opaque contents, for the row of the deleting destructor.
#include "source2/nav_breadth_first_search.h"
#include "source2/tier1/utlvector.h"

enum NavSearchPosResult_t : int { // enum name from RTTI, value names are guesses; as in nav_func_ref.h
    NAV_SEARCH_POS_STOP = 0,
    NAV_SEARCH_POS_CONTINUE = 1
};

typedef std::function<NavSearchPosResult_t(const Vector&)> NavSearchPosFunc_t;

class CNavSearchHexLattice : public CNavBreadthFirstSearch {
public:
    CNavSearchHexLattice(int nHull, const Vector& vecCenter, const NavSearchPosFunc_t& posFunc, float flRadius, float flSpacing); // server.dll:0xa3cff0

    void SearchPositions();   // server.dll:0xa3d1f0
    bool SearchRing();        // server.dll:0xa3d410, true when the functor stops the search
    void AddAreaPositions(CNavArea* pArea); // server.dll:0xa3d870

    NavSearchAreaResult_t operator()(CNavArea& area, NavSearchAreaInfo_t* pInfo);

    NavSearchPosFunc_t m_posFunc;                      // +0xc8
    Vector m_vecCenter;                                // +0x108
    float m_flSpacing;                                 // +0x114
    float m_flRadius;                                  // +0x118
    Vector m_vecLatticeOrigin;                         // +0x11c
    float m_flLatticeScale;                            // +0x128
    float m_flRingInner;                               // +0x12c
    float m_flRingOuter;                               // +0x130
    CUtlVectorFixedGrowable<Vector, 1024> m_positions; // +0x138
    CUtlVectorFixedGrowable<CNavArea*, 512> m_areas;   // +0x3150
};
static_assert(offsetof(CNavSearchHexLattice, m_vecCenter) == 0x108, "CNavSearchHexLattice::m_vecCenter");
static_assert(offsetof(CNavSearchHexLattice, m_positions) == 0x138, "CNavSearchHexLattice::m_positions");
static_assert(offsetof(CNavSearchHexLattice, m_areas) == 0x3150, "CNavSearchHexLattice::m_areas");
static_assert(sizeof(CNavSearchHexLattice) == 0x4168, "CNavSearchHexLattice size");
