// The condition of the event challenges that compares a unit keyword (synergy).
// src: registered by server.dll:0x3183e0 under the key "has_synergy"; EUnitKeyword name parser server.dll:0x230640.
// guess: function name, after the key
#include "include/dac_challenge_conditions.h"

EUnitKeyword LookupUnitKeywordByName(const char* pszKeyword); // src: server.dll:0x230640

// server.dll:0x319f90 (607 B): the unit of the event, its definition, or any unit of the player has the keyword
bool ChallengeCondition_HasSynergy(ChallengeConditionMap_t*, const ChallengeCondition_t* pCondition, const ChallengeEvent_t* pEvent)
{
    if (pCondition->m_eOperator != k_EChallengeOperator_Equal && pCondition->m_eOperator != k_EChallengeOperator_NotEqual)
        return false;
    const EUnitKeyword eKeyword = LookupUnitKeywordByName(pCondition->m_strValue.Get());
    const bool bExpectKeyword = pCondition->m_eOperator == k_EChallengeOperator_Equal;
    if (pEvent->m_pUnitState) {
        const CDACUnitState* pUnitState = pEvent->m_pUnitState;
        const bool bHasKeyword =
            pUnitState->m_pPlayerState->GetUnitKeywords(pUnitState->m_nEntIndex, pUnitState->m_pUnitDef->m_vecKeywords).HasElement(eKeyword);
        return bHasKeyword == bExpectKeyword;
    }
    if (pEvent->m_pUnitDef)
        return pEvent->m_pUnitDef->m_vecKeywords.HasElement(eKeyword) == bExpectKeyword;
    if (!pEvent->m_pPlayer)
        return false;
    for (CDACUnitState* pUnitState : pEvent->m_pPlayer->m_vecUnits) {
        const bool bHasKeyword =
            pUnitState->m_pPlayerState->GetUnitKeywords(pUnitState->m_nEntIndex, pUnitState->m_pUnitDef->m_vecKeywords).HasElement(eKeyword);
        if (bHasKeyword)
            return bExpectKeyword;
    }
    return !bExpectKeyword;
}
