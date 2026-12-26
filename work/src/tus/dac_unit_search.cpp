// Unit searches over the active-unit list (game code, server.dll 0xcb2d0..) together with the schema collection
// manipulator of the list's vector type, which the same module instantiates.
// Recipe: game area, toolset 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
//
// Why the two are one translation unit: CUtlVector<CDAC_NPC*>::InsertMultipleBefore (server.dll:0xc3650, 290 B) stays
// out of line in the shipped module because the vector type has TWO users of it: the unit searches (through
// operator= -> SetCountNonDestructively -> AddMultipleToTail) and slot 3 / slot 5 of
// CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*> (vtable server.dll:0xc99920). With the search alone
// the compiler expands it (678 B instead of 542 B), with both present every function below is byte-identical
// (work/notes/link-count-holders-lt3.md, work/notes/utlmemory-grow-assume-lt5.md).
#include "../../include/source2/server_entities.h"
#include "../../include/source2/schemasystem/schema_utlvector_manipulator.h"
#include "../server.dll/include/dac_unit_search.h"

// src: RTTI .?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@PEAVCDAC_NPC@@V?$CUtlMemory@PEAVCDAC_NPC@@H@@@@PEAVCDAC_NPC@@@@
//      vtable server.dll:0xc99920 = 0xa1280 GetCount, 0xa1270 GetElement, 0xc2570 Swap, 0xc2560 InsertBefore,
//      0xa11d0 RemoveMultiple (84 B, the only slot with unwind data), 0xc2540 SetCount; the code is shared with every
//      other pointer-element instantiation. In the shipped build the instantiation comes from the schema class
//      description that registers a CUtlVector<CDAC_NPC*> field (it passes &s_Manipulator to slot 9 of the type
//      scope); the explicit instantiation emits the same six functions.
template class CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>;

// src: str "FindUnitsInCellRange" (server.dll:0xd20eb8), str "nCellRange <= DAC_BOARD_CELL_NUM" (server.dll:0xd20ed0);
//      signature from the macOS build of the same source (work/notes/cross-platform-views-g6.md 4.3).
// server.dll:0xcb2d0 (542 B, 3 chunks). Returns the list by value (rcx = hidden result).
// guess: parameter names
CUtlVector<CDAC_NPC*> FindUnitsInCellRange(int nTeam, const Vector& vecOrigin, int nCellRange, int nTeamFilter,
                                           int nTypeFilter, int nFlagFilter, EUnitFindOrder nOrder)
{
    DAC_GM_ASSERT(nCellRange <= DAC_BOARD_CELL_NUM, "FindUnitsInCellRange");
    DACBoardCell_t cell = WorldToBoardCell(vecOrigin);
    CUtlVector<CDAC_NPC*> vecUnits;
    vecUnits = g_DACActiveNPCs;
    FUN_1f5360(vecUnits, DACCellRangeFilter_t(nTeamFilter, nTypeFilter, nFlagFilter, nTeam, cell, nCellRange));
    SortUnitsVectorByFindRules(&vecUnits, nOrder, vecOrigin);
    return vecUnits;
}
