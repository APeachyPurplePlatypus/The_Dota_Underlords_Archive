// src: disasm; server.dll:0x193b90 / client.dll:0x688a50 (EventChallengeSpecifier_t::GetMinLevels, 202 B x2)

#include "source2/dac_event_challenges.h"

uint32_t EventChallengeSpecifier_t::GetMinLevels() const {
    if (m_pConfig) {
        return m_pConfig->m_vecGoals.Count();
    }
    if (m_pChallenge) {
        uint32_t nMinLevels = UINT32_MAX;
        for (const DACChallengeConfig_t* pConfig : m_pChallenge->m_vecConfigs) {
            uint32_t nLevels = pConfig->m_vecGoals.Count();
            nMinLevels = (nLevels < nMinLevels) ? nLevels : nMinLevels;
        }
        return (nMinLevels == UINT32_MAX) ? 0 : nMinLevels;
    }
    if (m_pList) {
        uint32_t nMinLevels = UINT32_MAX;
        for (const EventChallengeListEntry_t& entry : m_pList->m_vecEntries) {
            uint32_t nLevels = entry.m_specifier.GetMinLevels();
            nMinLevels = (nLevels < nMinLevels) ? nLevels : nMinLevels;
        }
        return (nMinLevels == UINT32_MAX) ? 0 : nMinLevels;
    }
    return 0;
}
