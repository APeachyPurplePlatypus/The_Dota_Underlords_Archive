#pragma once
#include "server_timers.h"
#include "entity_common.h"
#include "dac_unit_state.h"
#include "mathlib/vector.h"

class CDAC_NPC;

// src: guess - cell allocated by CDAC_Pathfinder's constructor at server.dll:0x2cd900
class CDAC_PathfindingCell {
public:
    // src: guess - 0x2cd450, takes ownership of the copied effect list
    void ApplyEffects(int team, CUtlVector<int> effects, CDAC_NPC* source);
    void Draw();   // src: guess - 0x2cd240, draws the cell in its occupancy color
    // src: server.dll:0x2cd7c0; guess: name. An effect of the cell comes from another unit of the same team and applies to
    // one of the keywords of `unit` (or to every unit).
    bool HasEffectFor(CDAC_NPC* unit) const;
    void Update(); // src: guess - 0x2cd0a0, checks occupant and reservation handles
    // src: server.dll:0x2ccf40; guess: name. Keeps the cell for one unit until the time is over; does nothing while
    // another unit has it.
    void Reserve(CDAC_NPC* unit, float seconds);

    // src: constructor inlined in server.dll:0x2cd900 (position, row * 8 + column as a byte, cleared flag, handle -1);
    // guess: names.
    DACBoardPosition_t m_Position; // +0x00
    uint8_t m_nCellIndex;          // +0x08
    bool m_bReserved;              // +0x09
    CHandle<CDAC_NPC> m_hUnit;     // +0x0c
    CountdownTimer m_Timer;        // +0x10 vtable server.dll:0xdbea98; stopped by 0x2d22f0 (timestamp -1)
    CUtlVector<int> m_vecEffects;  // +0x20 the list 0x2cd450 takes over; emptied by 0x2d22f0. Not int: 0x2cd7c0 walks entries of 0x20 B (team +0x10, keyword +0x14, source unit +0x18)
};
static_assert(sizeof(CDAC_PathfindingCell) == 0x38, "CDAC_PathfindingCell size");
static_assert(offsetof(CDAC_PathfindingCell, m_hUnit) == 0x0c, "CDAC_PathfindingCell::m_hUnit offset");

// Result of CDAC_Pathfinder::FindPath. guess: names (server.dll:0x2c42e0 goes on for 0 and stops for 1)
enum EDACPathResult : int32_t {
    k_EDACPathResult_Found = 0,
    k_EDACPathResult_NoMoveNeeded = 1,
};

// src: RTTI .?AVCDAC_Pathfinder@@, vtable server.dll:0xdb8620
class CDAC_Pathfinder : public CAutoGameSystem {
public:
    void v25() override; // src: guess - update all cells, slot 25

    // src: guess - 0x2d2410, visits the square centered on cell
    void ApplyInRadius(DACBoardPosition_t cell, int radius, int team, const CUtlVector<int>& effects, CDAC_NPC* source);

    // src: server.dll:0x2cf260; guess: name and parameter names (0x35eb70 passes false and compares the last result with a
    // largest distance)
    bool CanReachTarget(CDAC_NPC* unit, CDAC_NPC* target, bool flag, int* distance);

    // src: server.dll:0x2d06f0 (812 B); guess: name. The unreserved cell next to `target` that is closest to `from`, or null.
    CDAC_PathfindingCell* FindClosestFreeNeighbor(DACBoardPosition_t from, DACBoardPosition_t target) const;

    // src: server.dll:0x2d22f0 (275 B); guess: name. Gives back every cell that `unit` holds.
    void ReleaseUnitCells(CDAC_NPC* unit);

    static constexpr int GridSize = 8;

    // src: guess - signed board clamping also visible at 0x2ce13b
    static DACBoardPosition_t ClampPosition(int x, int y)
    {
        DACBoardPosition_t pos;
        pos.x = x > 7 ? 7 : x < 0 ? 0 : x;
        pos.y = y > 7 ? 7 : y < 0 ? 0 : y;
        return pos;
    }

    // src: guess - bounds checks and grid lookup at 0x2ce159
    CDAC_PathfindingCell* GetCell(const DACBoardPosition_t& pos) const
    {
        if (unsigned(pos.y) > 7 || unsigned(pos.x) > 7)
            return nullptr;
        return m_Cells[pos.x][pos.y];
    }

    // The cell with the index CDAC_PathfindingCell::m_nCellIndex (row * 8 + column).
    CDAC_PathfindingCell* GetCellByIndex(uint8_t index) const { return m_Cells[0][index]; }

    // src: server.dll:0x2cdf30; guess: names. Fills `path` with the cells from the unit to its target.
    EDACPathResult FindPath(struct DACUnitPath_t* path, CDAC_NPC* unit, CDAC_NPC* target, bool flagA, bool flagB);

    // src: server.dll:0x2d19b0; guess: name. A free cell within `range` cells of a world position (dac_board_grid.h: the options).
    CDAC_PathfindingCell* FindOpenCell(Vector origin, int range, struct DACCellSearchOptions_t options);

    // src: server.dll:0x2cf990 (3,417 B); guess: names. False when there is no way.
    bool FindPathBetween(struct DACUnitPath_t* path, DACBoardPosition_t from, DACBoardPosition_t target);
    // The way to a cell, or to the free cell next to it when it is reserved. Expanded inline in 0x2c3ca0; guess: name
    bool FindPathToCell(struct DACUnitPath_t* path, DACBoardPosition_t from, DACBoardPosition_t target);
    bool FindPathToCell(struct DACUnitPath_t* path, CDAC_NPC* unit, DACBoardPosition_t target);

    // src: server.dll:0x2ceb30 (1,831 B), called for a unit that is afraid (0x2c5060); guess: names.
    EDACPathResult FindFleePath(struct DACUnitPath_t* path, CDAC_NPC* unit, CBaseEntity* scaryEnemy);

    // src: guess - only the space between CAutoGameSystem and the grid is known.
    // The state word at +0x10 has no confirmed type or purpose yet.
    uint64_t m_nPathfinderState;
    // Constructor 0x2cd900 initializes the grid and the distance table for (dx, dy).
    CDAC_PathfindingCell* m_Cells[GridSize][GridSize];
    float m_Distances[GridSize][GridSize];
};
static_assert(offsetof(CDAC_Pathfinder, m_Cells) == 0x18, "pathfinder grid");
static_assert(offsetof(CDAC_Pathfinder, m_Distances) == 0x218, "pathfinder distances");

extern CDAC_Pathfinder g_DACPathfinder; // src: server.dll:0x12751d0 (constructed by 0x2cd900); guess: name

// Centre of a cell in the world: cells are 128 units apart and the board is centred on the origin (448 = 3.5 cells).
// src: expanded in server.dll:0x2d06f0, 0x2d35a0 (`shl r,7; sub r,0x1c0; cvtdq2ps`; position read as one 8-byte value).
// guess: name (BoardCellToWorld of nc1_dac_npc_callees.h is the same for DACBoardCell_t)
inline Vector BoardPositionToWorld(DACBoardPosition_t position)
{
    Vector vecWorld;
    vecWorld.x = (float)(position.y * 128 - 448);
    vecWorld.y = (float)(position.x * 128 - 448);
    vecWorld.z = 0.0f;
    return vecWorld;
}

// Reserves the cell at a position of the world for the unit; does nothing for a unit in the state
// MODIFIER_STATE_NO_PATHFINDING_CELL_RESERVATION. src: server.dll:0x2b0df0 (calls CDAC_PathfindingCell::Reserve). guess: name
void ReserveCellForUnit(CDAC_NPC* unit, Vector position, float seconds);
