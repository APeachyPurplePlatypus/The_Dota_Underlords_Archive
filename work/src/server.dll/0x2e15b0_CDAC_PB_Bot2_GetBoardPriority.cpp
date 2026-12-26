// src: disasm; schema CDAC_PB_Bot2 (m_vecBoardPriority_Melee, _Ranged, _Assassin); DACUnitDef keys "keywords", "aiIsMelee"
#include "include/dac_bot_board_scores.h"
#include "source2/dac_definitions.h"
#include "source2/server_dac_pb_bot2.h"

static const int32_t kUnitKeywordAssassin = 15; // guess: name; the units with this keyword use m_vecBoardPriority_Assassin

// server.dll:0x2e15b0 (770 B)
const CUtlVector<DACBoardPosition_t>& CDAC_PB_Bot2::GetBoardPriority(const DACUnitDef* pUnitDef) {
    if (m_vecBoardPriority_Melee.Count() == 0) {
        BoardScores_t scores = { {
            { 3, 3, 2, 1, 1, 2, 3, 3 },
            { 4, 5, 6, 6, 6, 6, 5, 4 },
            { 4, 5, 5, 5, 5, 5, 5, 4 },
            { 6, 6, 6, 6, 6, 6, 6, 6 },
        } };
        AddBoardNoise(scores);
        m_vecBoardPriority_Melee.AddVectorToTail(SortBoardPositionsByScore(scores));
    }
    if (m_vecBoardPriority_Ranged.Count() == 0) {
        BoardScores_t scores = { {
            { 5, 5, 5, 5, 5, 5, 5, 5 },
            { 5, 4, 3, 1, 1, 3, 4, 5 },
            { 4, 3, 4, 2, 2, 4, 3, 4 },
            { 4, 4, 3, 3, 3, 3, 4, 4 },
        } };
        AddBoardNoise(scores);
        m_vecBoardPriority_Ranged.AddVectorToTail(SortBoardPositionsByScore(scores));
    }
    if (m_vecBoardPriority_Assassin.Count() == 0) {
        BoardScores_t scores = { {
            { 3, 4, 4, 4, 4, 4, 4, 3 },
            { 3, 3, 3, 3, 3, 3, 3, 3 },
            { 2, 2, 2, 2, 2, 2, 2, 2 },
            { 1, 1, 1, 2, 2, 1, 1, 1 },
        } };
        AddBoardNoise(scores);
        m_vecBoardPriority_Assassin.AddVectorToTail(SortBoardPositionsByScore(scores));
    }

    if (pUnitDef->m_vecKeywords.HasElement(kUnitKeywordAssassin))
        return m_vecBoardPriority_Assassin;
    if (pUnitDef->m_bAIIsMelee)
        return m_vecBoardPriority_Melee;
    return m_vecBoardPriority_Ranged;
}
