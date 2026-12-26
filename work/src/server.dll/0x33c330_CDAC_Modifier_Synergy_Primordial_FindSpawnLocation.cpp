// src: RTTI .?AVCDAC_Modifier_Synergy_Primordial@@ (vtable server.dll:0xdcaa78, caller 0x33c5f0/0x33c819), server.dll:0x33c330
#include "include/dac_unit_search.h"

struct DACCellSearchOptions_t {
    Vector m_vecSortOrigin;
    CDAC_NPC* m_pIgnoreUnit;
    int m_nFlags;
    int m_nExcludeRow;
    int m_nExcludeColumn;

    DACCellSearchOptions_t()
        : m_vecSortOrigin(vec3_invalid), m_pIgnoreUnit(nullptr), m_nFlags(1)
    {
    }
};
static_assert(sizeof(DACCellSearchOptions_t) == 40, "Board search options");

class CDAC_BoardGrid {
public:
    const DACBoardCell_t* FindOpenCell(Vector origin, int range, DACCellSearchOptions_t options);
};
extern CDAC_BoardGrid g_DACBoardGrid; // src: guess - server.dll 0x12751d0

class CDAC_Modifier_Synergy_Primordial : public CDAC_Modifier {
public:
    // src: guess - find an open board cell within 2 cells of the caster, excluding the caster's cell.
    Vector FindEidolonSpawnPosition();
};

Vector CDAC_Modifier_Synergy_Primordial::FindEidolonSpawnPosition()
{
    DACCellSearchOptions_t options;
    options.m_nFlags = 4;

    DACBoardCell_t casterCell = WorldToBoardCell(GetModifierCaster(this)->m_pGameSceneNode->GetAbsOrigin());
    options.m_nExcludeRow = casterCell.m_nRow;
    options.m_nExcludeColumn = casterCell.m_nColumn;

    const DACBoardCell_t* cell = g_DACBoardGrid.FindOpenCell(
        GetModifierCaster(this)->m_pGameSceneNode->GetAbsOrigin(), 2, options);
    if (cell) {
        const DACBoardCell_t target = *cell;
        return Vector(float(target.m_nColumn * 128 - 448), float(target.m_nRow * 128 - 448), 0.0f);
    }

    return vec3_invalid;
}
