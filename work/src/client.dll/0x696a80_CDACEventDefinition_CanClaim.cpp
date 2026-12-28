// src: disasm; client.dll:0x696a80 (CDACEventDefinition::CanClaim, 416 B).

#include "source2/async_data_cache.h"
#include "source2/client_dac_ui.h"
#include "source2/dac_event_challenges.h"
#include "source2/dac_item_event_definition.h"
#include "source2/tier0/basetypes.h"

bool CDACEventDefinition::CanClaim(EventClaimID_t nClaimID, uint32_t nTimesClaimed, IDACEventProgress* pProgress) const {
    uint32_t unEndTime = m_unEndTime;
    uint32_t unStartTime = m_unStartTime;
    uint32_t unCur = g_nRTimeCurrent;
    uint32_t unNow;
    if (g_pDACUISubSystem) {
        static uint32_t s_unLastRTime = 0;
        static uint32_t s_unCachedTime = 0;
        if (s_unLastRTime != unCur) {
            s_unCachedTime = g_pDACUISubSystem->GetCurrentTime();
            s_unLastRTime = unCur;
        }
        unNow = s_unCachedTime;
    } else {
        unNow = unCur;
    }

    if (unStartTime == 0 || unNow < unStartTime || (unEndTime != 0 && unNow > unEndTime)) {
        return false;
    }

    int iClaim = m_mapClaims.FindKey(nClaimID);
    const EventClaim_t* pClaim = iClaim != m_mapClaims.InvalidIndex() ? &m_mapClaims[iClaim] : nullptr;
    if (!pClaim) {
        return false;
    }
    if (nTimesClaimed >= pClaim->m_unMaxClaims) {
        return false;
    }

    const EventCriteriaSet_t& criteria = pClaim->m_criteria;
    if (criteria.m_vecMustComplete.Count() == 0) {
        return true;
    }
    uint32_t nMustComplete = criteria.m_vecMustComplete[Min<uint32_t>(nTimesClaimed, criteria.m_vecMustComplete.Count() - 1)];
    if (nMustComplete == 0) {
        return true;
    }

    uint32_t nCompleted = 0;
    for (const EventCriteria_t& criterion : criteria.m_vecCriteria) {
        if (IsCriterionMet(criterion, nTimesClaimed, pProgress) && ++nCompleted >= nMustComplete) {
            return true;
        }
    }
    for (const EventCriteriaSet_t& childSet : criteria.m_vecChildSets) {
        if (AreCriteriaMet(childSet, nTimesClaimed, pProgress) && ++nCompleted >= nMustComplete) {
            return true;
        }
    }
    return false;
}
