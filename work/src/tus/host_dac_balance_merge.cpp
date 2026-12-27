// src: str "set_base", "set_balance" (host.dll:0x1c5760..0x1c74b9); CDACGameManager::HandleReload (host.dll:0x1c4a00..0x1c4f54)
//      works on all 13 scripts/*.vdacdefs tables in CDACGameManager (+0x70..+0xd0); CDACGameManager::Init (host.dll:0x1c2f6d..0x1c30d0) calls LoadBaseSets.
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

// The callers in CDACGameManager::Init (host.dll:0x1c2f6d..0x1c30d0) have no matching source yet: each line below only emits its
// own function. MergeFrom (host.dll:0x1c5a70..0x1c74b9) does not match yet: work/nearmiss/host.dll/0x1c5a70_CDACBalanceCollection_MergeFrom.cpp.
template bool CDACBalanceCollection<DAC_AbilityData_t>::LoadBaseSetsWithContext4(DACLoadContext4_t);        // host.dll:0x1c5760
template bool CDACBalanceCollection<DACItemDef>::LoadBaseSetsWithContext4(DACLoadContext4_t);               // host.dll:0x1c57b0
template bool CDACBalanceCollection<DACPuzzleDef>::LoadBaseSetsWithContext4(DACLoadContext4_t);             // host.dll:0x1c5800
template bool CDACBalanceCollection<CDACStreetfightDef>::LoadBaseSetsWithContext4(DACLoadContext4_t);       // host.dll:0x1c5910
