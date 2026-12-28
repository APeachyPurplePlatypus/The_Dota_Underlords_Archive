// src: public Source SDK nav_mesh.h CNavMesh::AllocateGrid (spatial grid helper, server.dll:0xba6ce0, 336 B, 5-chunk)
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include "source2/navlib_spatial_grid.h"

extern template void CUtlVector<CUtlVector<CNavArea*>>::Purge();
extern template int CUtlVector<CUtlVector<CNavArea*>>::InsertMultipleBefore(int elem, int num);

void CNavSpatialGrid::AllocateGrid(const Vector& mins, const Vector& maxs) {
    m_Grid.Purge();
    m_flMinX = mins.x;
    m_flMinY = mins.y;
    m_nGridSizeX = static_cast<int>((maxs.x - mins.x) / m_flCellSize) + 1;
    m_nGridSizeY = static_cast<int>((maxs.y - mins.y) / m_flCellSize) + 1;
    m_Grid.SetCountNonDestructively(m_nGridSizeX * m_nGridSizeY);
}
