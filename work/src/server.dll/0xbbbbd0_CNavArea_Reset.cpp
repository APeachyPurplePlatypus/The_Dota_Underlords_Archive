// src: RTTI .?AVCNavArea@@ / .?AVCNavPoly@@ (server.dll); the name Reset is the shared header's (navlib_volumes.h
//      declares server.dll:0xbbbbd0 as CNavArea::Reset; no string names it). GenerationStepSize: public SDK nav.h.
// server.dll:0xbbbbd0 (490 B): sets bit 0x20 of the area state when a quad area is a corridor along one axis
// (neighbours on two opposite sides only) narrower than 2.1 generation steps, and clears it otherwise.
// Recipe: static-library area, 14.29.30148 valve /Ob3 /fp:fast /Iwork/include.
#include "source2/navlib_volumes.h"

extern float GenerationStepSize; // src: server.dll:0x1136160 (25.0f)

// Number of areas connected through one of the eight connection lists (four directions, two lists each).
inline int AdjacentCount(const CNavArea* pArea, int nList)
{
    const NavConnectList_t* pList = pArea->m_pConnect[nList];
    return pList ? (int)pList->m_nCount : 0;
}

inline bool HasAdjacent(const CNavArea* pArea, int nDir)
{
    if (AdjacentCount(pArea, nDir) > 0)
        return true;
    if (AdjacentCount(pArea, nDir + 4) > 0)
        return true;
    return false;
}

void CNavArea::Reset()
{
    float flMaxWidth = GenerationStepSize * 2.1f;
    if (m_nVertCount < 4)
    {
        m_nAreaState84 &= ~0x20u;
        return;
    }
    bool bNarrow = false;
    if (!HasAdjacent(this, 0) && HasAdjacent(this, 1) && !HasAdjacent(this, 2) && HasAdjacent(this, 3))
    {
        if (GetEdgeLength(1) < flMaxWidth || GetEdgeLength(3) < flMaxWidth)
            bNarrow = true;
    }
    else if (HasAdjacent(this, 0) && !HasAdjacent(this, 1) && HasAdjacent(this, 2) && !HasAdjacent(this, 3))
    {
        if (GetEdgeLength(0) < flMaxWidth || GetEdgeLength(2) < flMaxWidth)
            bNarrow = true;
    }
    if (bNarrow)
        m_nAreaState84 |= 0x20u;
    else
        m_nAreaState84 &= ~0x20u;
}
