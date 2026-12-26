// src: str "set_base", "set_balance" (host.dll:0x1c5760..0x1c74b9); CDACGameManager::HandleReload (host.dll:0x1c4a00..0x1c4f54)
//      calls CDACBalanceCollection<T>::MergeFrom across all 13 scripts/*.vdacdefs tables in CDACGameManager (+0x70..+0xd0),
//      and CDACGameManager::Init (host.dll:0x1c2f6d..0x1c30d0) calls LoadBaseSets.
//      Definition types: host.dll RTTI (dac_game_manager.h).
// guess: template and method names CDACBalanceCollection, CDACDataSet, LoadBaseSets, MergeFrom, MergeSet, LoadSet.
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/dac_game_manager.h"
#include "source2/tier0_memalloc.h"
#include "source2/tier1/kv3_context.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct DACPuzzleDef; // RTTI .?AUDACPuzzleDef@@ (host.dll); dac_puzzle_def.h

// src: host.dll:0x1c30b6..0x1c30d0 (8-byte struct passed by value to UnderlordBuild_t::LoadBaseSets/MergeFrom)
//      and host.dll:0x1c5a70, 0x1c5c80, 0x1c6090, 0x1c6aa0 (4-byte struct passed by value, ODL L0282).
// guess: wrapper struct names DACLoadContext4_t, DACLoadContext8_t.
struct DACLoadContext4_t {
    int32_t m_nValue;
};

struct DACLoadContext8_t {
    uint32_t m_nLow;
    int32_t m_nHigh;
};

struct DACNameHash_t {
    uint32_t operator()(const char* const& key) const {
        return MurmurHash3_32(key, (int)strlen(key), 1047, false);
    }
};

struct DACNameEqual_t {
    bool operator()(const char* const& lhs, const char* const& rhs) const {
        return strcmp(lhs, rhs) == 0;
    }
};

template <class T>
void AssignDACDefEntry(T* pDst, const T* pSrc);

template <class T>
struct CDACDataSet {
    CUtlVector<T*> m_vecEntries;                                                    // +0x00
    CUtlHashMapLarge<uint64_t, T*> m_mapById;                                       // +0x18
    CUtlHashMapLarge<const char*, T*, DACNameEqual_t, DACNameHash_t> m_mapByName;   // +0x70
    CUtlVector<T*> m_vecRemovedEntries;                                             // +0xc8
    ~CDACDataSet();
};
static_assert(sizeof(CDACDataSet<DACUnitDef>) == 0xe0, "CDACDataSet size");

template <class T>
class CDACBalanceCollection {
public:
    struct MoveEntry_t {
        T* m_pEntry;
        CDACDataSet<T>* m_pFromSet;
        CDACDataSet<T>* m_pToSet;
    };

    struct UpdatePair_t {
        T* m_pDstEntry;
        T* m_pSrcEntry;
    };

    struct ReindexEntry_t {
        T* m_pEntry;
        uint64_t m_nKey;
        CDACDataSet<T>* m_pSet;
    };

    CUtlString m_strName;                                // +0x000
    CKeyValues3Context m_kv3Context;                     // +0x008..+0x637
    CDACDataSet<T>* m_pSets[3];                          // +0x638..+0x64f
    CDACDataSet<T>* m_pActiveSet;                        // +0x650
    CUtlVector<CDACDataSet<T>*> m_vecOwnedSets;          // +0x658..+0x66f
    CUtlVector<CDACBalanceCollection<T>*> m_vecSources;  // +0x670..+0x687

    bool LoadSet(int nSetIndex, const char* pszSetName);
    bool LoadSetWithContext4(int nSetIndex, const char* pszSetName, DACLoadContext4_t ctx);
    bool LoadSetWithContext8(int nSetIndex, const char* pszSetName, DACLoadContext8_t ctx);

    bool LoadBaseSetsWithContext4(DACLoadContext4_t ctx);
    bool MergeSet(CDACDataSet<T>** ppDstSet, CDACBalanceCollection<T>* pSource, CDACDataSet<T>** ppSrcSet, int nSetIndex);
    bool MergeFrom(CDACBalanceCollection<T>* pSource);
    bool MergeFromWithContext4(CDACBalanceCollection<T>* pSource, DACLoadContext4_t ctx);
    bool MergeFromWithContext8(CDACBalanceCollection<T>* pSource, DACLoadContext8_t ctx);
};
static_assert(sizeof(CDACBalanceCollection<DACUnitDef>) == 0x688, "CDACBalanceCollection size");

template <class T>
bool CDACBalanceCollection<T>::LoadBaseSetsWithContext4(DACLoadContext4_t ctx) {
    LoadSetWithContext4(0, "set_base", ctx);
    LoadSetWithContext4(1, "set_balance", ctx);
    return true;
}

template <class T>
bool CDACBalanceCollection<T>::MergeSet(CDACDataSet<T>** ppDstSet, CDACBalanceCollection<T>* pSource, CDACDataSet<T>** ppSrcSet, int nSetIndex) {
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

template <class T>
bool CDACBalanceCollection<T>::MergeFrom(CDACBalanceCollection<T>* pSource) {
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

template <class T>
bool CDACBalanceCollection<T>::MergeFromWithContext4(CDACBalanceCollection<T>* pSource, DACLoadContext4_t ctx) {
    m_vecSources.AddToTail(pSource);
    pSource->LoadSetWithContext4(0, "set_base", ctx);
    pSource->LoadSetWithContext4(1, "set_balance", ctx);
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

template <class T>
bool CDACBalanceCollection<T>::MergeFromWithContext8(CDACBalanceCollection<T>* pSource, DACLoadContext8_t ctx) {
    m_vecSources.AddToTail(pSource);
    pSource->LoadSetWithContext8(0, "set_base", ctx);
    pSource->LoadSetWithContext8(1, "set_balance", ctx);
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

// Explicit instantiations matching all 13 CDACGameManager tables (+0x70..+0xd0)
template bool CDACBalanceCollection<DAC_AbilityData_t>::LoadBaseSetsWithContext4(DACLoadContext4_t);        // host.dll:0x1c5760
template bool CDACBalanceCollection<DACItemDef>::LoadBaseSetsWithContext4(DACLoadContext4_t);               // host.dll:0x1c57b0
template bool CDACBalanceCollection<DACPuzzleDef>::LoadBaseSetsWithContext4(DACLoadContext4_t);             // host.dll:0x1c5800
template bool CDACBalanceCollection<CDACStreetfightDef>::LoadBaseSetsWithContext4(DACLoadContext4_t);       // host.dll:0x1c5910

template bool CDACBalanceCollection<DAC_AbilityData_t>::MergeFromWithContext4(CDACBalanceCollection<DAC_AbilityData_t>*, DACLoadContext4_t);      // host.dll:0x1c5a70
template bool CDACBalanceCollection<DACItemDef>::MergeFromWithContext4(CDACBalanceCollection<DACItemDef>*, DACLoadContext4_t);                    // host.dll:0x1c5c80
template bool CDACBalanceCollection<DAC_ModifierData_t>::MergeFrom(CDACBalanceCollection<DAC_ModifierData_t>*);                                   // host.dll:0x1c5e90
template bool CDACBalanceCollection<DACPuzzleDef>::MergeFromWithContext4(CDACBalanceCollection<DACPuzzleDef>*, DACLoadContext4_t);                // host.dll:0x1c6090
template bool CDACBalanceCollection<DAC_SynergyData_t>::MergeFrom(CDACBalanceCollection<DAC_SynergyData_t>*);                                     // host.dll:0x1c62a0
template bool CDACBalanceCollection<DACTutorialDef_State>::MergeFrom(CDACBalanceCollection<DACTutorialDef_State>*);                               // host.dll:0x1c64a0
template bool CDACBalanceCollection<DAC_WaveData_t>::MergeFrom(CDACBalanceCollection<DAC_WaveData_t>*);                                           // host.dll:0x1c66a0
template bool CDACBalanceCollection<DACUnitDef>::MergeFrom(CDACBalanceCollection<DACUnitDef>*);                                                   // host.dll:0x1c68a0
template bool CDACBalanceCollection<CDACStreetfightDef>::MergeFromWithContext4(CDACBalanceCollection<CDACStreetfightDef>*, DACLoadContext4_t);    // host.dll:0x1c6aa0
template bool CDACBalanceCollection<UnderlordBuild_t>::MergeFromWithContext8(CDACBalanceCollection<UnderlordBuild_t>*, DACLoadContext8_t);        // host.dll:0x1c6cb0
template bool CDACBalanceCollection<DAC_BotData_t>::MergeFrom(CDACBalanceCollection<DAC_BotData_t>*);                                             // host.dll:0x1c6ec0
template bool CDACBalanceCollection<DAC_BotDifficulty_t>::MergeFrom(CDACBalanceCollection<DAC_BotDifficulty_t>*);                                 // host.dll:0x1c70c0
template bool CDACBalanceCollection<DAC_BotPersonality_t>::MergeFrom(CDACBalanceCollection<DAC_BotPersonality_t>*);                               // host.dll:0x1c72c0
