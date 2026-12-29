// src: str "set_base", "set_balance" (host.dll:0x1c5a70..0x1c74b9); CDACGameManager::HandleReload (host.dll:0x1c49e0)
//      calls CDACBalanceCollection<T, TKey>::MergeFrom across all 13 scripts/*.vdacdefs tables in CDACGameManager (+0x70..+0xd0).
//      Definition types: host.dll RTTI (dac_game_manager.h, dac_balance_collection.h).
// guess: template and method names CDACBalanceCollection, CDACDataSet, MergeFrom, MergeSet, LoadSet.
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/dac_balance_collection.h"

struct DACPuzzleDef; // RTTI .?AUDACPuzzleDef@@ (host.dll); dac_puzzle_def.h

template <class T, class TKey>
bool CDACBalanceCollection<T, TKey>::MergeSet(
    CDACDataSet<T>** ppDstSet, CDACBalanceCollection<T, TKey>* pSource, CDACDataSet<T>** ppSrcSet, int nSetIndex)
{
    (void)nSetIndex;
    CDACDataSet<T>* pDst = *ppDstSet;
    CDACDataSet<T>* pSrc = *ppSrcSet;

    if (!pDst) {
        if (!pSrc)
            return true;

        pSource->m_vecOwnedSets.FindAndFastRemove(pSrc);
        *ppDstSet = *ppSrcSet;
        *ppSrcSet = nullptr;
        m_vecOwnedSets.AddToTail(*ppDstSet);
        return true;
    }

    if (!pSrc) {
        m_vecOwnedSets.FindAndFastRemove(pDst);
        *ppSrcSet = *ppDstSet;
        *ppDstSet = new CDACDataSet<T>;
        m_vecOwnedSets.AddToTail(*ppDstSet);
        pSource->m_vecOwnedSets.AddToTail(*ppSrcSet);
        return true;
    }

    CUtlVector<MoveEntry_t> vecMoves;
    CUtlVector<UpdatePair_t> vecUpdates;

    for (int i = 0; i < pDst->m_mapByName.MaxElement(); ++i) {
        if (!pDst->m_mapByName.IsValidIndex(i))
            continue;
        const char* pszName = pDst->m_mapByName.Key(i);
        T* pDstElem = pDst->m_mapByName.Element(i);
        int iSrc = pSrc->m_mapByName.Find(pszName);
        if (iSrc == pSrc->m_mapByName.InvalidIndex()) {
            MoveEntry_t move;
            move.m_pEntry = pDstElem;
            move.m_pFromSet = *ppDstSet;
            move.m_pToSet = nullptr;
            vecMoves.AddToTail(move);
        } else {
            UpdatePair_t upd;
            upd.m_pDstEntry = pDstElem;
            upd.m_pSrcEntry = pSrc->m_mapByName.Element(iSrc);
            vecUpdates.AddToTail(upd);
        }
    }

    for (int i = 0; i < pSrc->m_mapByName.MaxElement(); ++i) {
        if (!pSrc->m_mapByName.IsValidIndex(i))
            continue;
        const char* pszName = pSrc->m_mapByName.Key(i);
        T* pSrcElem = pSrc->m_mapByName.Element(i);
        int iDst = pDst->m_mapByName.Find(pszName);
        if (iDst == pDst->m_mapByName.InvalidIndex()) {
            MoveEntry_t move;
            move.m_pEntry = pSrcElem;
            move.m_pFromSet = *ppSrcSet;
            move.m_pToSet = *ppDstSet;
            vecMoves.AddToTail(move);
        }
    }

    CUtlVector<ReindexEntry_t> vecReindex;
    for (const MoveEntry_t& move : vecMoves) {
        CDACDataSet<T>* pFrom = move.m_pFromSet;
        T* pElem = move.m_pEntry;

        int iName = -1;
        for (int i = 0; i < pFrom->m_mapByName.MaxElement(); ++i) {
            if (pFrom->m_mapByName.IsValidIndex(i) && pFrom->m_mapByName.Element(i) == pElem) {
                iName = i;
                break;
            }
        }
        if (iName == -1)
            return false;

        int iId = -1;
        for (int i = 0; i < pFrom->m_mapById.MaxElement(); ++i) {
            if (pFrom->m_mapById.IsValidIndex(i) && pFrom->m_mapById.Element(i) == pElem) {
                iId = i;
                break;
            }
        }
        if (iId == -1)
            return false;

        pFrom->m_vecEntries.FindAndFastRemove(pElem);
        const char* pszName = pFrom->m_mapByName.Key(iName);
        pFrom->m_mapByName.RemoveAt(iName);
        uint64_t nId = pFrom->m_mapById.Key(iId);
        pFrom->m_mapById.RemoveAt(iId);

        if (!move.m_pToSet) {
            move.m_pFromSet->m_vecRemovedEntries.AddToTail(pElem);
        } else {
            move.m_pToSet->m_vecEntries.AddToTail(pElem);
            move.m_pToSet->m_mapByName.Insert(pszName, pElem);
            ReindexEntry_t re;
            re.m_pEntry = pElem;
            re.m_nKey = nId;
            re.m_pSet = move.m_pToSet;
            vecReindex.AddToTail(re);
        }
    }

    for (const UpdatePair_t& upd : vecUpdates) {
        AssignDACDefEntry(upd.m_pDstEntry, upd.m_pSrcEntry);

        int iDstId = -1;
        for (int i = 0; i < pDst->m_mapById.MaxElement(); ++i) {
            if (pDst->m_mapById.IsValidIndex(i) && pDst->m_mapById.Element(i) == upd.m_pDstEntry) {
                iDstId = i;
                break;
            }
        }

        int iSrcId = -1;
        for (int i = 0; i < pSrc->m_mapById.MaxElement(); ++i) {
            if (pSrc->m_mapById.IsValidIndex(i) && pSrc->m_mapById.Element(i) == upd.m_pSrcEntry) {
                iSrcId = i;
                break;
            }
        }

        uint64_t nNewId = pSrc->m_mapById.Key(iSrcId);
        if (pDst->m_mapById.Key(iDstId) != nNewId) {
            pDst->m_mapById.RemoveAt(iDstId);
            ReindexEntry_t re;
            re.m_pEntry = upd.m_pDstEntry;
            re.m_nKey = nNewId;
            re.m_pSet = *ppDstSet;
            vecReindex.AddToTail(re);
        }
    }

    for (const ReindexEntry_t& re : vecReindex) {
        (*ppDstSet)->m_mapById.Insert(re.m_nKey, re.m_pEntry);
    }

    return true;
}

template <class T, class TKey>
bool CDACBalanceCollection<T, TKey>::MergeFrom(CDACBalanceCollection<T, TKey>* pSource) {
    m_vecSources.AddToTail(pSource);
    pSource->LoadSet(0, "set_base");
    pSource->LoadSet(1, "set_balance");
    for (int i = 0; i < 3; ++i) {
        CDACDataSet<T>*& pDst = m_pSets[i];
        if (!MergeSet(&pDst, pSource, &pSource->m_pSets[i], i))
            return false;
        if (i != 0 && pDst && pDst->m_vecEntries.Count() == 0) {
            m_vecOwnedSets.FindAndFastRemove(pDst);
            delete pDst;
            pDst = nullptr;
        }
    }
    return true;
}

template <class T, class TKey>
bool CDACBalanceCollection<T, TKey>::MergeFrom(CDACBalanceCollection<T, TKey>* pSource, TKey nInvalidID) {
    m_vecSources.AddToTail(pSource);
    pSource->LoadSet(0, "set_base", nInvalidID);
    pSource->LoadSet(1, "set_balance", nInvalidID);
    for (int i = 0; i < 3; ++i) {
        CDACDataSet<T>*& pDst = m_pSets[i];
        if (!MergeSet(&pDst, pSource, &pSource->m_pSets[i], i))
            return false;
        if (i != 0 && pDst && pDst->m_vecEntries.Count() == 0) {
            m_vecOwnedSets.FindAndFastRemove(pDst);
            delete pDst;
            pDst = nullptr;
        }
    }
    return true;
}

// Explicit instantiations matching all 13 CDACGameManager::HandleReload tables (+0x70..+0xd0)
template bool CDACBalanceCollection<DAC_AbilityData_t, DACAbilityID_t>::MergeFrom(CDACBalanceCollection<DAC_AbilityData_t, DACAbilityID_t>*, DACAbilityID_t);          // host.dll:0x1c5a70
template bool CDACBalanceCollection<DACItemDef, DACAbilityID_t>::MergeFrom(CDACBalanceCollection<DACItemDef, DACAbilityID_t>*, DACAbilityID_t);                        // host.dll:0x1c5c80
template bool CDACBalanceCollection<DAC_ModifierData_t, DACNoID_t>::MergeFrom(CDACBalanceCollection<DAC_ModifierData_t, DACNoID_t>*);                                  // host.dll:0x1c5e90
template bool CDACBalanceCollection<DACPuzzleDef, DACPuzzleID_t>::MergeFrom(CDACBalanceCollection<DACPuzzleDef, DACPuzzleID_t>*, DACPuzzleID_t);                       // host.dll:0x1c6090
template bool CDACBalanceCollection<DAC_SynergyData_t, DACSynergyID_t>::MergeFrom(CDACBalanceCollection<DAC_SynergyData_t, DACSynergyID_t>*);                          // host.dll:0x1c62a0
template bool CDACBalanceCollection<DACTutorialDef_State, DACNoID_t>::MergeFrom(CDACBalanceCollection<DACTutorialDef_State, DACNoID_t>*);                              // host.dll:0x1c64a0
template bool CDACBalanceCollection<DAC_WaveData_t, DACWaveID_t>::MergeFrom(CDACBalanceCollection<DAC_WaveData_t, DACWaveID_t>*);                                      // host.dll:0x1c66a0
template bool CDACBalanceCollection<DACUnitDef, DACUnitID_t>::MergeFrom(CDACBalanceCollection<DACUnitDef, DACUnitID_t>*);                                              // host.dll:0x1c68a0
template bool CDACBalanceCollection<CDACStreetfightDef, DACStreetfightID_t>::MergeFrom(CDACBalanceCollection<CDACStreetfightDef, DACStreetfightID_t>*, DACStreetfightID_t); // host.dll:0x1c6aa0
template bool CDACBalanceCollection<UnderlordBuild_t, DACUnderlordBuildID_t>::MergeFrom(CDACBalanceCollection<UnderlordBuild_t, DACUnderlordBuildID_t>*, DACUnderlordBuildID_t); // host.dll:0x1c6cb0
template bool CDACBalanceCollection<DAC_BotData_t, DACBotID_t>::MergeFrom(CDACBalanceCollection<DAC_BotData_t, DACBotID_t>*);                                          // host.dll:0x1c6ec0
template bool CDACBalanceCollection<DAC_BotDifficulty_t, DACBotDifficultyID_t>::MergeFrom(CDACBalanceCollection<DAC_BotDifficulty_t, DACBotDifficultyID_t>*);          // host.dll:0x1c70c0
template bool CDACBalanceCollection<DAC_BotPersonality_t, DACBotPersonalityID_t>::MergeFrom(CDACBalanceCollection<DAC_BotPersonality_t, DACBotPersonalityID_t>*);      // host.dll:0x1c72c0
