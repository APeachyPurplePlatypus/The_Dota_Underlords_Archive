// src: disasm; server.dll:0x1bfb70 (1,443 B, 4 chained chunks) ApplyTeamSynergies
//      and server.dll:0x1c0120 (1,088 B, 3 chained chunks) SelectRandomUnits (called at 0x1c0027, 0x1c0083, 0x1c00c7).
#include "dac_gamemessages.pb.h"
#include "source2/dac_definitions.h"
#include "source2/server_dac_gamerules_w20.h"

#include <climits>

extern "C" __declspec(dllimport) int32_t RandomInt(int32_t iLow, int32_t iHigh); // vstdlib.dll

// server.dll:0x1bfb70 (1,443 B, 4 chained chunks)
void CDACGameRules::ApplyTeamSynergies(int nTeam) {
    int nOtherTeam = (nTeam == 2) ? 3 : 2;

    if (nTeam == 2) {
        PlayerSlot_t slot;
        slot.m_Data = static_cast<uint8_t>(m_pRoundCombat->player_player_slot());
        GetPlayerStateForModify(slot)->m_vecRoundValues.Purge();
    } else if (m_pRoundCombat->opponent_player_slot() != 0) {
        PlayerSlot_t slot;
        slot.m_Data = static_cast<uint8_t>(m_pRoundCombat->opponent_player_slot());
        GetPlayerStateForModify(slot)->m_vecRoundValues.Purge();
    }

    bool bSynergiesAffectAllAllies = false;
    int nMaxSynergyLevel = INT_MAX;

    for (int i = 0; i < m_vecTeamKeywords[nTeam == 2 ? 0 : 1].Count(); ++i) {
        const DACTeamKeywordState_t& kw = m_vecTeamKeywords[nTeam == 2 ? 0 : 1][i];
        if (kw.m_nLevel > 0) {
            const DAC_SynergyData_t* pSynergy = g_pDACGameManager->FindSynergyDefinition(kw.m_eKeyword);
            if (pSynergy) {
                if (pSynergy->m_vecSynergiesAffectAllAllies[kw.m_nLevel - 1])
                    bSynergiesAffectAllAllies = true;
                int nClamp = pSynergy->m_vecClampSynergiesToLevel[kw.m_nLevel - 1];
                if (nClamp != -1 && nClamp < nMaxSynergyLevel)
                    nMaxSynergyLevel = nClamp;
            }
        }
    }

    for (int i = 0; i < m_vecTeamKeywords[nTeam == 2 ? 0 : 1].Count(); ++i) {
        DACTeamKeywordState_t& kw = m_vecTeamKeywords[nTeam == 2 ? 0 : 1][i];
        const DAC_SynergyData_t* pSynergy = g_pDACGameManager->FindSynergyDefinition(kw.m_eKeyword);
        if (!pSynergy)
            continue;

        int nLevel = (kw.m_nLevel < nMaxSynergyLevel) ? kw.m_nLevel : nMaxSynergyLevel;
        if (nLevel <= 0)
            continue;

        int nLevelIdx = nLevel - 1;
        uint32_t unSlot = (nTeam == 2) ? m_pRoundCombat->player_player_slot()
                                       : m_pRoundCombat->opponent_player_slot();
        PlayerSlot_t slot;
        slot.m_Data = static_cast<uint8_t>(unSlot);
        if (slot.m_Data != 0) {
            CDACPlayerState* pPlayer = GetPlayerStateForModify(slot);
            pPlayer->m_vecRoundValues.AddToTail(pSynergy->m_vecLevelIDs[nLevelIdx]);
        }

        if (pSynergy->m_vecAffectsRandomAllyWithKeyword[nLevelIdx]) {
            CUtlVector<EUnitKeyword> vecFilter;
            if (!bSynergiesAffectAllAllies) {
                vecFilter[vecFilter.AddToTail()] = static_cast<EUnitKeyword>(kw.m_eKeyword);
                vecFilter.AddToTail(EUnitKeyword_Champion);
            }
            SelectRandomUnits(kw.m_vecUnk, pSynergy->m_vecRandomCount[nLevelIdx], nTeam, vecFilter);
        }

        if (pSynergy->m_vecAffectsRandomAlly[nLevelIdx]) {
            CUtlVector<EUnitKeyword> vecEmpty;
            SelectRandomUnits(kw.m_vecUnk, pSynergy->m_vecRandomCount[nLevelIdx], nTeam, vecEmpty);
        }

        if (pSynergy->m_vecAffectsRandomEnemy[nLevelIdx]) {
            CUtlVector<EUnitKeyword> vecEmpty;
            SelectRandomUnits(kw.m_vecUnk, pSynergy->m_vecRandomCount[nLevelIdx], nOtherTeam, vecEmpty);
        }
    }
}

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
