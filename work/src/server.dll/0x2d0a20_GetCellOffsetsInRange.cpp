// The cells around a cell, the closest first: every step (rows, columns) of up to `nRange` cells in both directions.
// src: disasm; called by 0x2d0c80 (0x2d0f35), which adds the steps to a cell of the board. One list for each range from 1 to 8.
#include <algorithm>
#include <stdlib.h>
#include "source2/dac_pathfinder.h"
#include "source2/tier1/utlvector.h"

static const int MAX_CELL_RANGE = CDAC_Pathfinder::GridSize;

// guess: name
struct FewerStepsFirst {
    bool operator()(const DACBoardPosition_t& a, const DACBoardPosition_t& b) const { return abs(a.x) + abs(a.y) < abs(b.x) + abs(b.y); }
};

// server.dll:0x2d0a20 (599 B). guess: name
const CUtlVector<DACBoardPosition_t>& GetCellOffsetsInRange(int nRange)
{
    nRange = nRange > MAX_CELL_RANGE ? MAX_CELL_RANGE : nRange < 1 ? 1 : nRange;

    static CUtlVector<DACBoardPosition_t> s_vecOffsetsByRange[MAX_CELL_RANGE];
    CUtlVector<DACBoardPosition_t>& vecOffsets = s_vecOffsetsByRange[nRange - 1];
    if (vecOffsets.Count() == 0) {
        const int nSideLength = 2 * nRange + 1;
        vecOffsets.EnsureCapacity(nSideLength * nSideLength);
        for (int x = -nRange; x <= nRange; ++x) {
            for (int y = -nRange; y <= nRange; ++y)
                vecOffsets.AddToTail(DACBoardPosition_t(x, y));
        }
        std::sort(vecOffsets.begin(), vecOffsets.end(), FewerStepsFirst());
    }
    return vecOffsets;
}
