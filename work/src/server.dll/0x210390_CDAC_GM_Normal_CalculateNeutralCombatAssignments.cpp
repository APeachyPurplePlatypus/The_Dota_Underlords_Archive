// server.dll 0x210390 (432 B)
// src: str "CalculateCombatAssignments: ..." in the two callers (CDAC_GM_Normal slot 35 0x210690, CDAC_GM_Duos slot 35
//      0x1da2c0), which store the result in m_bRoundIsNeutralFight; RTTI .?AVCDAC_GM_Normal@@.
// guess: function name. On a neutral round every player is assigned the round's wave definition.
#include "../../include/source2/server_dac_gamerules_w20.h"

bool CDAC_GM_Normal::CalculateNeutralCombatAssignments(const CUtlVector<CDACPlayerState*>& vecPlayers, CUtlVector<DACCombatAssignment_t>& vecAssignments)
{
    if (!HasNeutralRounds()) {
        return false;
    }
    int nRound = g_pDACGameRules->m_nRoundNumber;
    if (!IsNeutralRound()) {
        return false;
    }
    const DAC_WaveData_t* pWave = g_pDACGameManager->FindWaveDefinition(
        g_pConVar_ForceNeutralWave->m_nValue > 0 ? g_pConVar_ForceNeutralWave->m_nValue : nRound);
    if (!pWave || pWave->m_vecUnits.Count() == 0) {
        return false;
    }
    CDACPlayerState* const* ppCur = vecPlayers.Base();
    CDACPlayerState* const* ppEnd = ppCur + vecPlayers.Count();
    for (; ppCur != ppEnd; ++ppCur) {
        CDACPlayerState* pPlayer = *ppCur;
        DACCombatAssignment_t& assignment = vecAssignments[vecAssignments.AddToTail()];
        assignment.m_unPlayerSlot.m_Data = pPlayer->m_unPlayerSlot.m_Data;
        assignment.m_eOpponentKind = 3;
        assignment.m_pNeutralWave = pWave;
    }
    return true;
}
