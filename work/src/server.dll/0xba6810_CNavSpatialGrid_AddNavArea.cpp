// src: public Source SDK nav_mesh.cpp CNavMesh::AddNavArea (server.dll:0xba6810, 793 B, 3 chunks),
//      CNavMesh::RemoveNavArea (server.dll:0xbab4d0, 649 B, 4 chunks),
//      & CNavSpatialGrid::ValidateAreas (server.dll:0xbacd40, 580 B, 5 chunks; guess: name);
//      str "CNavMesh::AddNavArea - Adding nav area to mesh with no grid extents defined." (0xc78de0);
//      companion to 0xba6ce0_CNavSpatialGrid_AllocateGrid.cpp.
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include.

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include <float.h>
#include <stddef.h>
#include <stdint.h>
#include "source2/nav_extent.h"
#include "source2/navlib_spatial_grid.h"
#include "source2/navlib_volumes.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // imp:tier0.dll!Warning
extern const Vector vec3_origin; // src: server.dll:0x1255748

// src: public Source SDK nav_mesh.cpp CNavMesh::AddNavArea (server.dll:0xba6810, 793 B, 3 chunks)
void CNavSpatialGrid::AddNavArea(CNavArea* pArea) {
    if (m_Grid.Count() == 0) {
        Warning("CNavMesh::AddNavArea - Adding nav area to mesh with no grid extents defined.");
        AllocateGrid(vec3_origin, vec3_origin);
    }

    Extent areaExtent;
    areaExtent.lo = pArea->m_vBoundsMin;
    areaExtent.hi = pArea->m_vBoundsMax;

    int loX = WorldToGridX(areaExtent.lo.x);
    int loY = WorldToGridY(areaExtent.lo.y);
    int hiX = WorldToGridX(areaExtent.hi.x);
    int hiY = WorldToGridY(areaExtent.hi.y);

    for (int y = loY; y <= hiY; ++y) {
        for (int x = loX; x <= hiX; ++x) {
            int cx = ClampToGrid(x, m_nGridSizeX - 1);
            int cy = ClampToGrid(y, m_nGridSizeY - 1);
            Extent extent;
            extent.lo.x = cx * m_flCellSize + m_flMinX;
            extent.lo.y = cy * m_flCellSize + m_flMinY;
            extent.lo.z = -FLT_MAX;
            extent.hi.x = extent.lo.x + m_flCellSize;
            extent.hi.y = extent.lo.y + m_flCellSize;
            extent.hi.z = FLT_MAX;
            if (cx == 0) {
                extent.lo.x = -FLT_MAX;
            } else if (cx == m_nGridSizeX - 1) {
                extent.hi.x = FLT_MAX;
            }
            if (cy == 0) {
                extent.lo.y = -FLT_MAX;
            } else if (cy == m_nGridSizeY - 1) {
                extent.hi.y = FLT_MAX;
            }
            if (pArea->IsOverlapping(extent)) {
                m_Grid[x + y * m_nGridSizeX].AddToTail(pArea);
            }
        }
    }

    pArea->m_bInGrid = true;
}

// src: public Source SDK nav_mesh.cpp CNavMesh::RemoveNavArea (server.dll:0xbab4d0, 649 B, 4 chunks)
void CNavSpatialGrid::RemoveNavArea(CNavArea* pArea) {
    if (!pArea->m_bInGrid) {
        return;
    }

    Extent areaExtent;
    areaExtent.lo = pArea->m_vBoundsMin;
    areaExtent.hi = pArea->m_vBoundsMax;

    int loX = WorldToGridX(areaExtent.lo.x);
    int loY = WorldToGridY(areaExtent.lo.y);
    int hiX = WorldToGridX(areaExtent.hi.x);
    int hiY = WorldToGridY(areaExtent.hi.y);

    for (int y = loY; y <= hiY; ++y) {
        for (int x = loX; x <= hiX; ++x) {
            int cx = ClampToGrid(x, m_nGridSizeX - 1);
            int cy = ClampToGrid(y, m_nGridSizeY - 1);
            Extent extent;
            extent.lo.x = cx * m_flCellSize + m_flMinX;
            extent.lo.y = cy * m_flCellSize + m_flMinY;
            extent.lo.z = -FLT_MAX;
            extent.hi.x = extent.lo.x + m_flCellSize;
            extent.hi.y = extent.lo.y + m_flCellSize;
            extent.hi.z = FLT_MAX;
            if (cx == 0) {
                extent.lo.x = -FLT_MAX;
            } else if (cx == m_nGridSizeX - 1) {
                extent.hi.x = FLT_MAX;
            }
            if (cy == 0) {
                extent.lo.y = -FLT_MAX;
            } else if (cy == m_nGridSizeY - 1) {
                extent.hi.y = FLT_MAX;
            }
            if (pArea->IsOverlapping(extent)) {
                m_Grid[x + y * m_nGridSizeX].FindAndRemove(pArea);
            }
        }
    }

    pArea->m_bInGrid = false;
}

// src: server.dll:0xbacd40 (580 B, 5 chunks); caller server.dll:0xbacff0; guess: name
void CNavSpatialGrid::ValidateAreas(const CUtlVector<CNavArea*>& areas) const {
    if (m_Grid.Count() == 0) {
        return;
    }

    for (CNavArea* pArea : areas) {
        Extent areaExtent;
        areaExtent.lo = pArea->m_vBoundsMin;
        areaExtent.hi = pArea->m_vBoundsMax;

        int loX = WorldToGridX(areaExtent.lo.x);
        int loY = WorldToGridY(areaExtent.lo.y);
        int hiX = WorldToGridX(areaExtent.hi.x);
        int hiY = WorldToGridY(areaExtent.hi.y);

        for (int x = loX; x <= hiX; ++x) {
            for (int y = loY; y <= hiY; ++y) {
                int cx = ClampToGrid(x, m_nGridSizeX - 1);
                int cy = ClampToGrid(y, m_nGridSizeY - 1);
                float flX0 = cx * m_flCellSize + m_flMinX;
                float flY0 = cy * m_flCellSize + m_flMinY;
                float flX1 = flX0 + m_flCellSize;
                float flY1 = flY0 + m_flCellSize;
                Extent extent;
                extent.lo = Vector(flX0, flY0, -FLT_MAX);
                extent.hi = Vector(flX1, flY1, FLT_MAX);
                if (cx == 0) {
                    extent.lo.x = -FLT_MAX;
                } else if (cx == m_nGridSizeX - 1) {
                    extent.hi.x = FLT_MAX;
                }
                if (cy == 0) {
                    extent.lo.y = -FLT_MAX;
                } else if (cy == m_nGridSizeY - 1) {
                    extent.hi.y = FLT_MAX;
                }
                pArea->IsOverlapping(extent);
            }
        }
    }
}
