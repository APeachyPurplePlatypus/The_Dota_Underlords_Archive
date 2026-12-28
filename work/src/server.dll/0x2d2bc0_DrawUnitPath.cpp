// Shows the path of a unit as lines over the board, for the console commands dac_pathfind_find_path_to_* (0x2d32b0, 0x2d3450).
// src: both commands pass the path they have found; g_pDebugOverlay slot 53
#include "source2/dac_unit_runtime.h"
#include "source2/interfaces/idebugoverlay.h"
#include "source2/mathlib/vector_inlines.h"

static const float LINE_HEIGHT = 5.0f; // src: guess - keeps the lines above the board

namespace NDebugOverlay { // src: public Source SDK game/shared/debugoverlay_shared.h
inline void Line(const Vector& origin, const Vector& target, int r, int g, int b, bool noDepthTest, float flDuration)
{
    if (g_pDebugOverlay)
        g_pDebugOverlay->AddLineOverlayRGB(origin, target, r, g, b, noDepthTest, flDuration);
}
}

// src: expanded twice below, for the first cell (0x2d2c03) and in the loop (0x2d2c80), both with the test of the index. guess: name
static inline CDAC_PathfindingCell* GetPathCell(DACUnitPath_t* pPath, int nIndex)
{
    if (nIndex < 0 || nIndex >= pPath->m_vecCells.Count())
        return nullptr;
    return g_DACPathfinder.GetCellByIndex(pPath->m_vecCells[nIndex]);
}

// server.dll:0x2d2bc0 (514 B). guess: name
void DrawUnitPath(DACUnitPath_t* pPath)
{
    if (pPath->m_nCurrentCell >= pPath->m_vecCells.Count() || pPath->m_vecCells.Count() == 0)
        return;

    Vector vecFrom = BoardPositionToWorld(GetPathCell(pPath, 0)->m_Position);
    for (int i = 0; i < pPath->m_vecCells.Count(); ++i) {
        CDAC_PathfindingCell* pCell = GetPathCell(pPath, i);
        Vector vecTo = BoardPositionToWorld(pCell->m_Position);
        NDebugOverlay::Line(vecFrom + Vector(0.0f, 0.0f, LINE_HEIGHT), vecTo + Vector(0.0f, 0.0f, LINE_HEIGHT), 255, 0, 0, true, gpGlobals->m_flTickInterval);
        vecFrom = BoardPositionToWorld(pCell->m_Position);
    }
}
