#pragma once
// Board cell of a world position (server.dll, build 552). Worker h4, 2026-11-29.
// Same text as the cell part of worker h2's staged, not landed work/cal/h2/held/dac_unit_search.h (source form proven
// byte-identical there on FindUnitsInCellRange server.dll:0xcb2d0, see work/notes/server.dll-0xcb2d0.md); when that header
// lands, this file should become an include of it.
#include <math.h>
#include "../../../include/source2/server_entities.h"

// src: str "nCellRange <= DAC_BOARD_CELL_NUM" (server.dll:0xd20ed0); the compare is against 8
#ifndef DAC_BOARD_CELL_NUM
#define DAC_BOARD_CELL_NUM 8
#endif

// src: Source SDK public/mathlib/mathlib.h clamp (template form; same guard as the staged dac_unit_search.h)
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
// guess: function name
// forceinline: expanded at every call site in shipped code (server.dll has 117 expansions and no copy out of line;
// 0x14b950, 0x25d2a0 and 0x394cb0 expand it twice)
__forceinline DACBoardCell_t WorldToBoardCell(Vector vecWorld)
{
    float flRow = vecWorld.y / 128.0f + 4.0f;
    float flColumn = vecWorld.x / 128.0f + 4.0f;
    int nRow = clamp((int)floorf(flRow), 0, DAC_BOARD_CELL_NUM - 1);
    int nColumn = clamp((int)floorf(flColumn), 0, DAC_BOARD_CELL_NUM - 1);
    return DACBoardCell_t(nRow, nColumn);
}
#endif
