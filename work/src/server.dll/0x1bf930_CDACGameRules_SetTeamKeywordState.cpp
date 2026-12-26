// src: guess - CDACGameRules::SetTeamKeywordState (server.dll:0x1bf930, 566 B);
//      updates or appends a team synergy entry in CDACGameRules::m_vecTeamKeywords[0..1] (+0xbf0 / +0xc08)
//      and appends its unit id list via CUtlVector::AddVectorToTail.

#include "source2/server_dac_gamerules_w20.h"

// Shipped DACTeamKeywordState_t default-initialises m_nUnitCount and m_nLevel to 0 before m_vecUnk
// (server_gamemodes.h omits those two member initialisers).
template <>
inline DACTeamKeywordState_t* Construct<DACTeamKeywordState_t>(DACTeamKeywordState_t* pMemory)
{
    pMemory->m_nUnitCount = 0;
    pMemory->m_nLevel = 0;
    ::new (&pMemory->m_vecUnk) CUtlVector<int32_t>();
    return pMemory;
}

// src: guess - updates or adds a team keyword state for nTeam (team 2 -> index 0, other -> index 1)
void SetTeamKeywordState(CDACGameRules* pRules, int nTeam, const DACTeamKeywordState_t& state)
{
    CUtlVector<DACTeamKeywordState_t>& vecKeywords = pRules->m_vecTeamKeywords[nTeam == 2 ? 0 : 1];

    DACTeamKeywordState_t* pEntry = nullptr;
    for (int i = 0; i < vecKeywords.Count(); ++i) {
        if (vecKeywords[i].m_eKeyword == state.m_eKeyword) {
            pEntry = &vecKeywords[i];
            break;
        }
    }

    if (!pEntry) {
        pEntry = vecKeywords.AddToTailGetPtr();
    }

    pEntry->m_eKeyword = state.m_eKeyword;
    pEntry->m_nUnitCount = state.m_nUnitCount;
    pEntry->m_nLevel = state.m_nLevel;
    pEntry->m_vecUnk.AddVectorToTail(state.m_vecUnk);
}
