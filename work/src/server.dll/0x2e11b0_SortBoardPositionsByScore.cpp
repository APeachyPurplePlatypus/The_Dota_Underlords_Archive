// src: disasm; the caller 0x2e15b0 fills one float for each cell of the 8 x 4 board and tries the cells in the order returned here
#define GAME_DLL
#include <algorithm>
#include "include/dac_bot_board_scores.h"

// guess: names
struct ScoredBoardPosition_t {
    int32_t m_nColumn; // +0x00
    int32_t m_nRow;    // +0x04
    float m_flScore;   // +0x08
};

struct LowerScoreFirst {
    bool operator()(const ScoredBoardPosition_t& a, const ScoredBoardPosition_t& b) const { return a.m_flScore < b.m_flScore; }
};

// server.dll:0x2e11b0 (747 B)
CUtlVector<DACBoardPosition_t> SortBoardPositionsByScore(const BoardScores_t& scores)
{
    CUtlVector<DACBoardPosition_t> vecPositions;
    CUtlVector<ScoredBoardPosition_t> vecScored;
    for (int nRow = 0; nRow < kBoardRows; ++nRow) {
        for (int nColumn = 0; nColumn < kBoardColumns; ++nColumn) {
            ScoredBoardPosition_t scored;
            scored.m_nColumn = nColumn;
            scored.m_nRow = kBoardRows - 1 - nRow;
            scored.m_flScore = scores.m_flScores[nRow][nColumn];
            vecScored.AddToTail(scored);
        }
    }
    std::sort(vecScored.begin(), vecScored.end(), LowerScoreFirst());
    for (const ScoredBoardPosition_t& scored : vecScored) {
        DACBoardPosition_t position;
        position.x = scored.m_nColumn;
        position.y = scored.m_nRow;
        vecPositions.AddToTail(position);
    }
    return vecPositions;
}
