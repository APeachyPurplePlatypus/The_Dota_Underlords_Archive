// src: disasm; client.dll:0x695380, 0x695a60, 0x695e00, 0x6968e0, 0x697e40, 0x6985b0 (what the client
//      asks the definition of a DAC event)

#include "source2/dac_event_challenges.h"
#include "source2/dac_item_event_definition.h"
#include "source2/tier0/basetypes.h"

struct EventUnlockItem_t {
    EventCriteriaSet_t m_criteria;    // +0x00
    item_definition_index_t m_nItemDef; // +0x48
};

CUtlVector<EventClaim_t*> CDACEventDefinition::FindClaimsWithItem(item_definition_index_t nItemDef) const {
    CUtlVector<EventClaim_t*> claims;
    FOR_EACH_MAP_FAST(m_mapClaims, i) {
        const EventClaim_t* pClaim = &m_mapClaims[i];
        if (pClaim->m_rewards.m_vecItems38.HasElement(nItemDef)) {
            claims.AddToTail(const_cast<EventClaim_t*>(pClaim));
        }
    }
    return claims;
}

CUtlVector<EventChallengeSlot_t*> CDACEventDefinition::FindChallengeSlotsWithTag(const char* pszTag) const {
    CUtlSymbol tag(pszTag);
    CUtlVector<EventChallengeSlot_t*> slots;
    FOR_EACH_MAP_FAST(m_mapChallengeSlots, i) {
        EventChallengeSlot_t* pSlot = m_mapChallengeSlots[i];
        if (pSlot->m_vecTags.HasElement(tag)) {
            slots.AddToTail(pSlot);
        }
    }
    return slots;
}

// guess: name; the last value stands for all further levels. The same lookup reads the values of a criterion in client.dll:0x695ef0
static uint32_t GetValueForLevel(const CUtlVector<uint32_t>& values, uint32_t nLevel) {
    return values[Min<uint32_t>(nLevel, values.Count() - 1)];
}

bool CDACEventDefinition::AreCriteriaMet(const EventCriteriaSet_t& criteria, uint32_t nLevel, IDACEventProgress* pProgress) const {
    if (criteria.m_vecMustComplete.Count() == 0) {
        return true;
    }
    uint32_t nMustComplete = GetValueForLevel(criteria.m_vecMustComplete, nLevel);
    if (nMustComplete == 0) {
        return true;
    }

    uint32_t nCompleted = 0;
    for (const EventCriteria_t& criterion : criteria.m_vecCriteria) {
        if (IsCriterionMet(criterion, nLevel, pProgress) && ++nCompleted >= nMustComplete) {
            return true;
        }
    }
    for (const EventCriteriaSet_t& childSet : criteria.m_vecChildSets) {
        if (AreCriteriaMet(childSet, nLevel, pProgress) && ++nCompleted >= nMustComplete) {
            return true;
        }
    }
    return false;
}

item_definition_index_t CDACEventDefinition::FindUnlockedItem(IDACEventProgress* pProgress, uint32_t nOwner, uint16_t nSlot) const {
    int iItems = m_mapUnlockItems.Find(nOwner << 16 | nSlot);
    if (iItems != m_mapUnlockItems.InvalidIndex()) {
        for (const EventUnlockItem_t* pItem : m_mapUnlockItems[iItems]) {
            if (AreCriteriaMet(pItem->m_criteria, 0, pProgress)) {
                return pItem->m_nItemDef;
            }
        }
    }
    return item_definition_index_t();
}

void CDACEventDefinition::GetUnderlords(CUtlVector<UnderlordID_t>* pUnderlords) const {
    pUnderlords->RemoveAll();
    pUnderlords->EnsureCapacity(m_mapUnderlords.Count());
    FOR_EACH_MAP_FAST(m_mapUnderlords, i) {
        pUnderlords->AddToTail(m_mapUnderlords.Key(i));
    }
}

CUtlVector<EventID_t> CDACEventDefinitions::GetEventIDs() const {
    CUtlVector<EventID_t> eventIDs;
    eventIDs.EnsureCapacity(m_mapEvents.Count());
    FOR_EACH_MAP_FAST(m_mapEvents, i) {
        eventIDs.AddToTail(m_mapEvents.Key(i));
    }
    return eventIDs;
}
