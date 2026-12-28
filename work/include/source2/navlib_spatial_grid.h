#pragma once
// Source 2 navlib CNavSpatialGrid spatial grid subobject (CNavMesh+0xa0..+0xd0, sizeof == 0x30).
// src: public Source SDK nav_mesh.h / nav_mesh.cpp (CNavMesh::AllocateGrid 0xba6ce0,
//      CNavMesh::AddNavArea 0xba6810, CNavMesh::RemoveNavArea 0xbab4d0,
//      CNavSpatialGrid::ValidateAreas 0xbacd40).

#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/tier1/utlvector.h"

class CNavArea;

// src: server.dll:0xba6ce0, 0xba6810, 0xbab4d0, 0xbacd40
struct CNavSpatialGrid {
    void AllocateGrid(const Vector& mins, const Vector& maxs);     // src: server.dll:0xba6ce0 (336 B, 5 chunks)
    void AddNavArea(CNavArea* pArea);                              // src: server.dll:0xba6810 (793 B, 3 chunks)
    void RemoveNavArea(CNavArea* pArea);                           // src: server.dll:0xbab4d0 (649 B, 4 chunks)
    void ValidateAreas(const CUtlVector<CNavArea*>& areas) const;  // src: server.dll:0xbacd40 (580 B, 5 chunks); guess: name

    int ClampToGrid(int n, int nLast) const {
        if (n < 0)
            return 0;
        return n > nLast ? nLast : n;
    }
    int WorldToGridX(float wx) const { return ClampToGrid(static_cast<int>((wx - m_flMinX) / m_flCellSize), m_nGridSizeX - 1); }
    int WorldToGridY(float wy) const { return ClampToGrid(static_cast<int>((wy - m_flMinY) / m_flCellSize), m_nGridSizeY - 1); }

    CUtlVector<CUtlVector<CNavArea*>> m_Grid; // +0x00
    float m_flCellSize;                       // +0x18
    int32_t m_nGridSizeX;                     // +0x1c
    int32_t m_nGridSizeY;                     // +0x20
    float m_flMinX;                           // +0x24
    float m_flMinY;                           // +0x28
};
static_assert(sizeof(CNavSpatialGrid) == 0x30, "CNavSpatialGrid size");
