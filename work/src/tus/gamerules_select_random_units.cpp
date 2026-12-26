// src: disasm; callers server.dll:0x1c0027, 0x1c0083, 0x1c00c7
#include "source2/server_dac_gamerules_w20.h"

extern "C" __declspec(dllimport) int32_t RandomInt(int32_t iLow, int32_t iHigh); // vstdlib.dll

// guess: name
inline bool HasAnyKeyword(CDAC_NPC* pUnit, const CUtlVector<EUnitKeyword>& vecKeywords) {
    for (int i = 0; i < vecKeywords.Count(); ++i) {
        EUnitKeyword eKeyword = vecKeywords[i];
        bool bHasKeyword = pUnit->GetKeywords().HasElement(eKeyword);
        if (bHasKeyword)
            return true;
    }
    return false;
}

// server.dll:0x1c0120 (1,088 B)
// Link-time build: the object build drops the last two stores of the vecCandidates destructor, the shipped code has them.
void CDACGameRules::SelectRandomUnits(CUtlVector<int32_t>& vecEntIndexes, int nCount, int nTeam, const CUtlVector<EUnitKeyword>& vecKeywords) {
    vecEntIndexes.RemoveAll();

    CUtlVector<CDAC_NPC*> vecCandidates;
    for (CDAC_NPC* pUnit : m_vecTeamUnits[nTeam == 2 ? 0 : 1]) {
        if (pUnit->m_bIsPlaceableItem)
            continue;
        if (vecKeywords.Count() == 0 || HasAnyKeyword(pUnit, vecKeywords))
            vecCandidates.AddToTail(pUnit);
    }

    for (int i = 0; i < nCount; ++i) {
        if (vecCandidates.Count() == 0)
            break;
        int nCandidate = RandomInt(0, vecCandidates.Count() - 1);
        int32_t nEntIndex = vecCandidates[nCandidate]->m_nEntIndex;
        vecEntIndexes.AddToTail(nEntIndex);
        vecCandidates.Remove(nCandidate);
    }
}
