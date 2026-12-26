// src: str "Concept", "randomnum"; object client.dll:0x10af378 (RTTI .?AVCDAC_Speech@@)
#include "source2/client_game_rules.h"
#include "source2/dac_speech.h"

extern "C" __declspec(dllimport) int32_t RandomInt(int32_t iLow, int32_t iHigh); // src: imp:vstdlib.dll!RandomInt

// client.dll:0x6cc910
bool CDAC_Speech::SpeakConcept(EDACResponseConcept eConcept, int nHistoryKey, UnderlordID_t underlordID) {
    if (!g_pGameRules)
        return false;

    CResponseCriteriaSet criteria;
    criteria.AppendCriteria("Concept", g_ppszDACResponseConcepts[eConcept]);
    criteria.AppendCriteria("randomnum", RandomInt(0, 99));
    SpeakResponse(criteria, 2, nHistoryKey, eConcept, underlordID);
    return true;
}
