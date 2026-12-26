#include "source2/dac_pathfinder.h"

// src: guess - server.dll:0x0c3150, out-of-line insertion for 4-byte elements
template<> int CUtlVector<int>::InsertMultipleBefore(int elem, int num);

// src: guess - the by-value argument copy at 0x2d2508 includes the assignment self-check
template<> CUtlVector<int>::CUtlVector(const CUtlVector& other) : m_Size(0)
{
    if (&other == this)
        return;
    int count = other.Count();
    SetCountNonDestructively(count);
    int* dest = Base();
    for (int i = 0; i < count; ++i)
        dest[i] = other[i];
}

// src: guess - apply the source's effects to every valid cell in a square.
void CDAC_Pathfinder::ApplyInRadius(DACBoardPosition_t cell, int radius, int team, const CUtlVector<int>& effects, CDAC_NPC* source)
{
    int centerY = cell.y;
    for (int dx = -radius; dx <= radius; ++dx) {
        int x = cell.x + dx;
        if (unsigned(x) > 7)
            continue;
        for (int dy = -radius; dy <= radius; ++dy) {
            int y = centerY + dy;
            if (unsigned(y) > 7)
                continue;
            CDAC_PathfindingCell* target = GetCell(ClampPosition(x, y));
            if (target)
                target->ApplyEffects(team, effects, source);
        }
    }
}
