#pragma once
#include "dac_unit_search.h"

// src: guess - board search at 0x2d19b0 uses an optional distance origin,
// an occupant exception and an excluded cell (coordinates read only with flag 4).
struct DACCellSearchOptions_t {
    Vector m_vecSortOrigin;
    CDAC_NPC* m_pIgnoreUnit;
    int m_nFlags;
    int m_nExcludeRow;
    int m_nExcludeColumn;

    DACCellSearchOptions_t()
    {
        m_vecSortOrigin = vec3_invalid;
        m_pIgnoreUnit = nullptr;
        m_nFlags = 1;
    }

    explicit DACCellSearchOptions_t(const Vector& vecSortOrigin)
    {
        m_vecSortOrigin = vecSortOrigin;
        m_pIgnoreUnit = nullptr;
        m_nFlags = 1;
    }
};
static_assert(sizeof(DACCellSearchOptions_t) == 40, "Board search options");

class CDAC_BoardGrid {
public:
    // src: guess - 0x2cf260 tests whether the unit can reach its target.
    bool CanReachTarget(CDAC_NPC* unit, CDAC_NPC* target, bool ignoreRange, int* distance);
    // src: guess - 0x2d19b0 scans cells in range of a world position.
    const DACBoardCell_t* FindOpenCell(Vector origin, int range, DACCellSearchOptions_t options);
};
extern CDAC_BoardGrid g_DACBoardGrid; // src: guess - server.dll 0x12751d0
