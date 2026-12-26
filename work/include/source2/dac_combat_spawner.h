#pragma once
// CCombatSpawner: the units of both sides wait here, one function per board cell, until the combat creates them.
// src: mac552 __PRETTY_FUNCTION__ "void CCombatSpawner::QueueSpawn(DACBoardPosition_t, CCombatSpawner::FnSpawn_t &&)";
//      assert sites server.dll:0xccc840, 0xccc808 (dac_gamerules.cpp lines 6796 and 6800: member name, function name, constant);
//      the member function is expanded in server.dll:0x331240 and 0x1bdf00.
#include <stddef.h>
#include <stdint.h>

#include <functional>

#include "dac_unit_state.h"
#include "tier0/dbg.h"

#define DAC_GAMERULES_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\dac\\dac_gamerules.cpp"

enum {
    DAC_BOARD_ROW_LENGTH = 8, // guess: name
    DAC_BOARD_CELL_TOTAL_COUNT = 64,
};

class CCombatSpawner {
public:
    typedef std::function<void()> FnSpawn_t;

    void QueueSpawn(DACBoardPosition_t position, FnSpawn_t&& fnSpawn)
    {
        int i = position.x + position.y * DAC_BOARD_ROW_LENGTH;
        AssertAt(i >= 0 && i < DAC_BOARD_CELL_TOTAL_COUNT, DAC_GAMERULES_FILE, 6796);
        if (i < 0 || i >= DAC_BOARD_CELL_TOTAL_COUNT)
            return;

        AssertAt(!m_vecQueuedSpawns[i], DAC_GAMERULES_FILE, 6800);
        m_vecQueuedSpawns[i] = new FnSpawn_t(fnSpawn);
    }

    uint64_t m_Unreferenced00;                                // not read by the code here
    FnSpawn_t* m_vecQueuedSpawns[DAC_BOARD_CELL_TOTAL_COUNT]; // +0x08
};
static_assert(offsetof(CCombatSpawner, m_vecQueuedSpawns) == 0x08, "CCombatSpawner::m_vecQueuedSpawns");
