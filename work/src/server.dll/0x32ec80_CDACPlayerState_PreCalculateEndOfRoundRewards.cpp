// CDACPlayerState::PreCalculateEndOfRoundRewards (dac_shareddefs.cpp)
// src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerState::PreCalculateEndOfRoundRewards(int)" (mac552 server 0x5e3060);
//      assert site server.dll:0xde6100 (dac_shareddefs.cpp line 3661, "m_pWinsLosses->HasQueuedChange()"); the two
//      CDACPlayerWinsLosses::PeekQueued*Streak methods are expanded in it (their own assert sites)
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/server_dac_talent.h"
#include "../../include/source2/tier0/basetypes.h"
#include "dac_gamemessages.pb.h"

void CDACPlayerState::PreCalculateEndOfRoundRewards(int nRound)
{
    int nGoldFromVictory = 0;

    m_nGoldFromRoundBonus = g_pDACGameRules->m_pGameMode->GetRoundBonusGold(this, nRound);

    // streaks and the victory gold only count against another player
    if (!m_pOpponentNeutralWave && m_eCombatResult != ERoundCombatResult_Draw) {
        AssertAt(m_pWinsLosses->HasQueuedChange(), DAC_SHAREDDEFS_FILE, 3661);

        int nLossStreak = m_pWinsLosses->PeekQueuedLossStreak();
        if (nLossStreak >= 3 && g_pDACGameRules->m_pGameMode->GrantsStreakGold()) {
            m_nGoldFromStreak = Max(0, Min((nLossStreak + 3) / 2 - 2, 2));
        }

        int nWinStreak = m_pWinsLosses->PeekQueuedWinStreak();
        if (nWinStreak >= 3 && m_eCombatResult == ERoundCombatResult_HomeWin && g_pDACGameRules->m_pGameMode->GrantsStreakGold()) {
            m_nGoldFromStreak = nWinStreak < 8 ? Max(0, Min((nWinStreak + 3) / 2 - 2, 3)) : 4;
        }

        if (m_eCombatResult == ERoundCombatResult_HomeWin && g_pDACGameRules->m_pGameMode->GrantsVictoryGold())
            nGoldFromVictory = 1;
    }

    int nTalentGold = 0;
    if (g_pDACGameRules->m_pGameMode->GrantsInterestGold()) {
        for (CDAC_Talent* pTalent : m_vecTalents)
            nTalentGold += pTalent->GetBonusInterestGold(m_nGold + nGoldFromVictory);

        int nMaxInterest = g_pDACGameRules->m_pGameMode->GetMaxInterestGoldAmount();
        int nInterest = Min((m_nGold + nGoldFromVictory) / g_pDACGameRules->m_pGameMode->GetInterestGoldDivisor(), nMaxInterest);
        m_nGoldFromInterest = Max(0, nInterest + nTalentGold);
    }

    m_unGoldQueued = m_nGoldFromItems + m_nGoldFromStreak + m_nGoldFromInterest + nGoldFromVictory + m_nGoldFromRoundBonus;
}
