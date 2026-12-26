// src: str "TLK_DAC_MATCHOVER", "placeNumber", "roundNumber", "playerLevel", "targetclassname", "randomnum"
#include "dac_gamemessages.pb.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/dac_speech.h"

extern "C" __declspec(dllimport) int32_t RandomInt(int32_t iLow, int32_t iHigh); // src: imp:vstdlib.dll!RandomInt

// guess: name. Underlords are the units from this id on.
inline int GetUnderlordUnitID(UnderlordID_t underlordID) {
    return 1000 + underlordID.m_Value;
}

// client.dll:0x6cc7a0
void CDAC_Speech::SpeakMatchOver(const CMsgIndividualPostMatchStats& stats) {
    UnderlordID_t underlordID;
    underlordID.m_Value = stats.underlord_id();
    if (underlordID.m_Value == 0)
        return;

    CResponseCriteriaSet criteria;
    criteria.AppendCriteria("Concept", g_ppszDACResponseConcepts[k_EDACResponseConcept_MatchOver]);
    criteria.AppendCriteria("placeNumber", stats.position());
    criteria.AppendCriteria("roundNumber", stats.rounds_size());
    if (stats.rounds_size() > 0) {
        const CMsgIndividualPostMatchStats_Round& lastRound = stats.rounds(stats.rounds_size() - 1);
        criteria.AppendCriteria("playerLevel", lastRound.level());
        if (lastRound.enemy_underlord() != 0) {
            UnderlordID_t enemyUnderlordID;
            enemyUnderlordID.m_Value = lastRound.enemy_underlord();
            const DACUnitDef* pEnemyDef = g_pDACGameManager->FindUnitDefinition(GetUnderlordUnitID(enemyUnderlordID));
            criteria.AppendCriteria("targetclassname", pEnemyDef ? pEnemyDef->m_strName.Get() : nullptr);
        }
    }
    criteria.AppendCriteria("randomnum", RandomInt(0, 99));
    SpeakResponse(criteria, 2, 99, k_EDACResponseConcept_MatchOver, underlordID);
}
