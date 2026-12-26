// src: disasm; server.dll:0x1a13f0, 0x1a17b0 (match rewards and underlord talents of a DAC event)

#include "source2/dac_item_event_definition.h"
#include "source2/econ_item_tools.h"

CUtlVector<EventMatchReward_t*> CDACEventDefinition::FindMatchRewards(uint32_t nMatchMode, uint32_t nGameMode, int nPlace) const {
    CUtlVector<EventMatchReward_t*> rewards;
    for (EventMatchReward_t* pReward : m_vecMatchRewards) {
        if (pReward->m_nMatchMode != 0 && pReward->m_nMatchMode != nMatchMode) {
            continue;
        }
        if (pReward->m_nGameMode != 0 && pReward->m_nGameMode != nGameMode) {
            continue;
        }
        if (nPlace < pReward->m_nMinPlace || nPlace > pReward->m_nMaxPlace) {
            continue;
        }
        rewards.AddToTail(pReward);
    }
    return rewards;
}

// NOT MATCHED itself, and GetTalentLevel below depends on it (server.dll:0x1a1580, client.dll:0x697c10; draft: work/nearmiss/server.dll/0x1a1580_event_underlord_talents.cpp).
// GetTalentLevel only matches with this body in the same file: it has no stores to its local vector after the call.
void CDACEventDefinition::GetUnderlordTalents(UnderlordID_t nUnderlord, uint32_t nLevel, CUtlVector<item_definition_index_t>* pTalents) const {
    pTalents->RemoveAll();
    int iTalents = m_mapUnderlordTalents.Find(static_cast<uint32_t>(nUnderlord.m_Value) << 16 | nLevel);
    const CUtlVector<item_definition_index_t>* pLevelTalents = iTalents != m_mapUnderlordTalents.InvalidIndex() ? &m_mapUnderlordTalents[iTalents] : nullptr;
    if (pLevelTalents) {
        pTalents->AddVectorToTail(*pLevelTalents);
    }
}

int CDACEventDefinition::GetTalentLevel(item_definition_index_t nTalentItemDef) const {
    const int nFirstTalentLevel = 15;
    const int nLastTalentLevel = 45;
    const int nLevelsPerTalent = 5;

    FOR_EACH_MAP_FAST(m_mapUnderlords, iUnderlord) {
        UnderlordID_t nUnderlord = m_mapUnderlords.Key(iUnderlord);
        for (int nLevel = nFirstTalentLevel; nLevel <= nLastTalentLevel; nLevel += nLevelsPerTalent) {
            CUtlVector<item_definition_index_t> talents;
            GetUnderlordTalents(nUnderlord, nLevel, &talents);
            if (talents.HasElement(nTalentItemDef)) {
                return nLevel;
            }
        }
    }
    return -1;
}
