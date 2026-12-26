// src: public Source SDK nav_mesh.h CNavMesh::AllocateGrid (spatial grid helper, server.dll:0xba6ce0, 336 B, 5-chunk)
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include "source2/mathlib_types.h"
#include "source2/tier1/utlvector.h"

class CNavArea;

extern template void CUtlVector<CUtlVector<CNavArea*>>::Purge();
extern template int CUtlVector<CUtlVector<CNavArea*>>::InsertMultipleBefore(int elem, int num);

struct CNavSpatialGrid {
    void AllocateGrid(const Vector& mins, const Vector& maxs);

    CUtlVector<CUtlVector<CNavArea*>> m_Grid; // +0x00
    float m_flCellSize;                       // +0x18
    int32_t m_nGridSizeX;                     // +0x1c
    int32_t m_nGridSizeY;                     // +0x20
    float m_flMinX;                           // +0x24
    float m_flMinY;                           // +0x28
};
static_assert(sizeof(CNavSpatialGrid) == 0x30, "CNavSpatialGrid size");

void CNavSpatialGrid::AllocateGrid(const Vector& mins, const Vector& maxs) {
    m_Grid.Purge();
    m_flMinX = mins.x;
    m_flMinY = mins.y;
    m_nGridSizeX = static_cast<int>((maxs.x - mins.x) / m_flCellSize) + 1;
    m_nGridSizeY = static_cast<int>((maxs.y - mins.y) / m_flCellSize) + 1;
    m_Grid.SetCountNonDestructively(m_nGridSizeX * m_nGridSizeY);
}
