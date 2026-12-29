// src: server.dll:0x1cc5d0 (1045 B); called by CDACGameRules::StartNewGameForListenServer (0x1cc9f0 @ 0x1ccd49).
// Builds a randomized list of bot personality IDs for a given bot count and difficulty from DAC_BotDifficulty_t.
#include "source2/dac_game_manager.h"
#include "source2/dac_bot_data.h"
#include "source2/tier1/utlvector.h"

extern "C" {
__declspec(dllimport) int RandomInt(int iLow, int iHigh); // src: imp:vstdlib.dll!RandomInt
}

// guess: function name (called by StartNewGameForListenServer 0x1cc9f0 to populate vecBots)
CUtlVector<int32_t> GenerateBotsForDifficulty(int32_t nCount, int32_t nDifficulty) {
    const DAC_BotDifficulty_t* pDifficulty = g_pDACGameManager->FindBotDifficulty(nDifficulty);
    if (!pDifficulty) {
        return CUtlVector<int32_t>();
    }

    CUtlVector<int32_t> vecResult;
    vecResult = pDifficulty->m_vecBotsPB;

    for (int32_t i = 0; i < pDifficulty->m_vecBots.Count(); ++i) {
        vecResult.InsertBefore(RandomInt(0, vecResult.Count()), pDifficulty->m_vecBots[i]);
    }

    while (vecResult.Count() < nCount) {
        if (pDifficulty->m_vecBots.Count() == 0) {
            vecResult.InsertBefore(RandomInt(0, vecResult.Count()), 1);
        } else {
            vecResult.InsertBefore(
                RandomInt(0, vecResult.Count()),
                pDifficulty->m_vecBots[RandomInt(0, pDifficulty->m_vecBots.Count() - 1)]);
        }
    }

    return vecResult;
}
