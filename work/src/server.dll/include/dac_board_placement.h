#pragma once
// Where a unit is put on the board: a cell next to another unit, seen from the direction that unit looks in.
// src: server.dll:0x1219e0, 0x11f540, 0x133510, 0x109670, 0x245450, 0x2bab40 (all expanded inline). guess: names
#include "dac_board_grid.h"
#include "dac_board_cell_center.h"
#include "source2/dac_pathfinder.h"
#include "source2/mathlib/vector_inlines.h"

// The columns of a node's matrix, as in public SDK matrix3x4_t (GetForward, GetLeft)
const int k_nForwardColumn = 0;
const int k_nLeftColumn = 1;

// The column by value and assigned: the parts are loaded before the first one is stored (as in server.dll:0x2bab40).
inline Vector MatrixColumn(const float (*pMatrix)[4], int nColumn)
{
    Vector vecColumn;
    vecColumn.x = pMatrix[0][nColumn];
    vecColumn.y = pMatrix[1][nColumn];
    vecColumn.z = pMatrix[2][nColumn];
    return vecColumn;
}

inline Vector NodeDirection(CGameSceneNode* pNode, int nColumn)
{
    pNode->UpdateWorldSpace();
    Vector vecDirection;
    vecDirection = MatrixColumn(reinterpret_cast<const float(*)[4]>(pNode->m_mNodeToWorld), nColumn);
    VectorNormalize(vecDirection);
    return vecDirection;
}

// guess: name. A cell of the board that no unit has reserved
inline bool IsBoardCellFree(DACBoardCell_t cell)
{
    const CDAC_PathfindingCell* pCell = g_DACPathfinder.GetCell(DACBoardPosition_t{cell.m_nRow, cell.m_nColumn});
    return pCell && !pCell->m_bReserved;
}

// By value: the shipped code compares a copy of the position. guess: name
inline bool IsBoardPosition(Vector vecPosition)
{
    return !(vecPosition == vec3_invalid);
}
