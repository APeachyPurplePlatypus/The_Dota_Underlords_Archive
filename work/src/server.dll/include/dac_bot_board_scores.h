#pragma once
// src: disasm server.dll:0x2e11b0, 0x2e14a0, 0x2e15b0: one score for each cell of a player's half of the board. guess: names
#include "source2/dac_unit_state.h"
#include "source2/tier1/utlvector.h"

static const int kBoardColumns = 8;
static const int kBoardRows = 4;

struct BoardScores_t {
    float m_flScores[kBoardRows][kBoardColumns]; // the first row is the front row (y = 3)
};
static_assert(sizeof(BoardScores_t) == 0x80, "BoardScores_t size");

// The cells ordered by score, the lowest first.
CUtlVector<DACBoardPosition_t> SortBoardPositionsByScore(const BoardScores_t& scores); // server.dll:0x2e11b0
