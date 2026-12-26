#pragma once
// Unit searches over the active-unit list (server.dll 0xcb2d0 FindUnitsInCellRange and its neighbours): shared
// declarations. The definitions are in work/src/tus/dac_unit_search.cpp. Callers only come out byte-identical when the
// definitions of the search, of its filter (server.dll:0x1f5360) and of its sort (server.dll:0xcaba0) are in the same
// link (the caller's inline ~CUtlVector then drops its dead stores, work/notes/server.dll-0xcb2d0.md).
// Game recipe: 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include <math.h>
#include "dac_modifier_events.h"
#include "../../../include/source2/server_gamemodes.h"

// src: Source SDK public/mathlib/mathlib.h clamp (template form; `test; jns; xor` / `cmp; cmovg` in server.dll 0xcb391)
#ifndef DAC_SDK_CLAMP_DEFINED
#define DAC_SDK_CLAMP_DEFINED
template <class T>
inline T clamp(const T& val, const T& minVal, const T& maxVal)
{
    if (maxVal < minVal)
        return maxVal;
    else if (val < minVal)
        return minVal;
    else if (val > maxVal)
        return maxVal;
    else
        return val;
}
#endif

// src: str "nCellRange <= DAC_BOARD_CELL_NUM" (server.dll:0xd20ed0); the compare is against 8
#ifndef DAC_BOARD_CELL_NUM
#define DAC_BOARD_CELL_NUM 8
#endif

#ifndef DAC_BOARD_CELL_DEFINED
#define DAC_BOARD_CELL_DEFINED
// A board cell. The constructor clamps both coordinates a second time, upper bound first
// (`cmp esi,7; jle; mov esi,7` / `test esi,esi; cmovs` at server.dll 0xcb3d9, 0x1f5494, 0x2a4bc0).
// guess: type and member names. The first member is derived from the world y coordinate, the second from x
//        (server.dll 0xcb499 stores them at +0x10 / +0x14 of the search parameters; 0x1f54b4 compares them).
struct DACBoardCell_t {
    int m_nRow;
    int m_nColumn;
    DACBoardCell_t(int nRow, int nColumn)
        : m_nRow(nRow > DAC_BOARD_CELL_NUM - 1 ? DAC_BOARD_CELL_NUM - 1 : (nRow < 0 ? 0 : nRow)),
          m_nColumn(nColumn > DAC_BOARD_CELL_NUM - 1 ? DAC_BOARD_CELL_NUM - 1 : (nColumn < 0 ? 0 : nColumn)) {}
};

// World position -> board cell: cells are 128 units wide, the board is centred on the origin
// (constants 0.0078125 and 4.0 at server.dll 0xfb5f78 / 0xfb632c; floorf is expanded inline under /fp:fast).
// The position is taken BY VALUE: shipped copies it to a stack slot and reads x / y out of the copy's register
// (`movsd xmm2,[r15]; shufps xmm3,xmm3,0x55`, server.dll 0xcb31f).
// guess: function name
inline DACBoardCell_t WorldToBoardCell(Vector vecWorld)
{
    float flRow = vecWorld.y / 128.0f + 4.0f;
    float flColumn = vecWorld.x / 128.0f + 4.0f;
    int nRow = clamp((int)floorf(flRow), 0, DAC_BOARD_CELL_NUM - 1);
    int nColumn = clamp((int)floorf(flColumn), 0, DAC_BOARD_CELL_NUM - 1);
    return DACBoardCell_t(nRow, nColumn);
}
#endif

// Argument block of the cell-range filter FUN_1f5360 (7 ints built at rsp+0x30 in server.dll 0xcb46b..0xcb4a1).
// guess: type and member names (the first three are passed on to the per-unit target test FUN_0ca640 together with
//        the searching team; callers of FindUnitsInCellRange pass 2, 0x37, 0x4000010)
struct DACCellRangeFilter_t {
    int m_nTeamFilter;      // +0x00
    int m_nTypeFilter;      // +0x04
    int m_nFlagFilter;      // +0x08
    int m_nTeam;            // +0x0c
    DACBoardCell_t m_Cell;  // +0x10
    int m_nCellRange;       // +0x18
    DACCellRangeFilter_t(int nTeamFilter, int nTypeFilter, int nFlagFilter, int nTeam, const DACBoardCell_t& cell,
                         int nCellRange)
        : m_nTeamFilter(nTeamFilter), m_nTypeFilter(nTypeFilter), m_nFlagFilter(nFlagFilter), m_nTeam(nTeam),
          m_Cell(cell), m_nCellRange(nCellRange) {}
};
static_assert(sizeof(DACCellRangeFilter_t) == 0x1c, "DACCellRangeFilter_t");

// Order of a unit search result.
// src: type name from the function signatures of the macOS build of the same source
//      (`FindUnitsInCellRange(int, const Vector &, int, int, int, int, EUnitFindOrder)`,
//      `SortUnitsVectorByFindRules(CUtlVector<CDAC_NPC *> *, EUnitFindOrder, Vector)`: work/notes/cross-platform-views-g6.md 4.3)
// guess: enumerator names (public Dota API find-order names); 0 shuffles the list and then moves summoned units
//        behind the others, any other value sorts by distance from the given position (server.dll:0xcaba0)
enum EUnitFindOrder {
    FIND_ANY_ORDER = 0,
    FIND_CLOSEST = 1,
    FIND_FARTHEST = 2,
};

// src: imp vstdlib.dll!RandomInt (server.dll IAT 0xc4cb58; C linkage: `_RandomInt` in the macOS build)
extern "C" __declspec(dllimport) int RandomInt(int iMinVal, int iMaxVal);
// src: public SDK mathlib/vector.h vec3_invalid; server.dll:0x1134bf0 (str "vecSortRelativePosition != vec3_invalid")
extern const Vector vec3_invalid;
// src: server.dll:0x0a3960 (out-of-line Vector equality, 43 B leaf; same declaration as tier1/kv3.h for host.dll:0x297970)
bool operator==(const Vector& a, const Vector& b);

// server.dll:0x1f5360 (503 B): removes from the list every unit that fails the target test or is outside the cell range
void FUN_1f5360(CUtlVector<CDAC_NPC*>& vecUnits, const DACCellRangeFilter_t& filter);
// src: str "SortUnitsVectorByFindRules" (server.dll:0xd20e68); server.dll:0x0caba0 (605 B). The position is by value.
void SortUnitsVectorByFindRules(CUtlVector<CDAC_NPC*>* pvecUnits, EUnitFindOrder nOrder, Vector vecSortRelativePosition);
// server.dll:0x0ca640 (1,161 B): per-unit target test, 0 = acceptable. The third parameter is never read; shipped
// callers do not pass it (removed at link time), the macOS callers pass 0x37 (cross-platform-views-g6.md 4.2).
int FUN_0ca640(CDAC_NPC* pUnit, int nTeamFilter, int nTypeFilter, int nFlagFilter, int nTeam);

// src: server.dll:0x1274078 (list of all active units; atexit destructor server.dll:0xc3bb70).
// work/include/source2/server_engine_dac_concommands.h declares the same object as CUtlVectorMemAlloc<void*>
// (do not include both in one translation unit); the element type is CDAC_NPC* (every reader calls CDAC_NPC code).
extern CUtlVector<CDAC_NPC*> g_DACActiveNPCs;


// src: str "FindUnitsInCellRange" (server.dll:0xd20eb8); signature from the macOS build (free function, origin by
//      const reference, result by value); server.dll:0xcb2d0 (542 B, 3 chunks)
// guess: parameter names (team, origin, cell range, team filter, type filter, flag filter, order)
CUtlVector<CDAC_NPC*> FindUnitsInCellRange(int nTeam, const Vector& vecOrigin, int nCellRange, int nTeamFilter,
                                           int nTypeFilter, int nFlagFilter, EUnitFindOrder nOrder);
// server.dll:0xcb4f0 (533 B, 3 chunks): all active units that pass the target test and lie within nRadius.
// guess: function name
CUtlVector<CDAC_NPC*> FindUnitsInRadius(int nTeam, const Vector& vecOrigin, int nRadius);
