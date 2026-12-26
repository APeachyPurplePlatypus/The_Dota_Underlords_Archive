// src: disasm; called at the start of a round (server.dll:0x1b806b)
#include "source2/server_dac_gamerules_w20.h"
#include "source2/dac_definitions.h"

static const int kItemTiers = 5; // guess: name

extern "C" __declspec(dllimport) int RandomInt(int nMin, int nMax); // src: imp:vstdlib.dll!RandomInt

inline const CUtlVectorFixed<int32_t, 5>& GetItemTierOddsForRound(CDACGameRules* pRules, CDACPlayerState* pPlayer)
{
    const DAC_WaveData_t* pWave = pPlayer->m_pOpponentNeutralWave;
    int32_t nRoundConfig = g_pDACGameRules->m_pGameMode->GetRoundConfig(pWave != nullptr, pWave ? pWave->m_nRound : -1, pRules->m_nRoundNumber);
    return pRules->GetItemTierOdds(nRoundConfig, pPlayer);
}

// server.dll:0x1b5d30 (769 B): every item goes to a random player among those who can get its tier
void CDACGameRules::AssignItemsToPlayers()
{
    CUtlVector<PlayerSlot_t> vecSlotsByTier[kItemTiers];
    for (CDACPlayerState* pPlayer : m_vecPlayerStates) {
        const CUtlVectorFixed<int32_t, 5>& vecOdds = GetItemTierOddsForRound(this, pPlayer);
        if (vecOdds.Count() <= 0)
            continue;
        for (int i = 0; i < kItemTiers; ++i) {
            if (vecOdds[i] > 0)
                vecSlotsByTier[i].AddToTail(pPlayer->m_unPlayerSlot);
        }
    }
    for (DACItemAssignment_t& assignment : m_vecItemAssignments) {
        const int nTier = assignment.m_pItemDef->m_nTier - 1;
        if (vecSlotsByTier[nTier].Count() == 0)
            assignment.m_unPlayerSlot = PlayerSlot_t();
        else
            assignment.m_unPlayerSlot = vecSlotsByTier[nTier][RandomInt(0, vecSlotsByTier[nTier].Count() - 1)];
    }
}
