#pragma once
// The loader of the balance data (scripts/*.vdacdefs): one collection per definition type, its data sets and the way from the
// file to the entries. LoadBaseSets calls LoadSet, LoadSet calls ParseSet, ParseSet calls ParseEntry.
// src: str "set_base", "set_balance", "Missing required '%s' in compiled '%s'\n" and the five "... loading game definitions for ..."
//      texts (host.dll); layout and calls from host.dll:0x1c5760, 0x1c7ea0, 0x1dc7b0, 0x1e06d0.
//      bFindByNameOnly: the mac build passes the constant 1 for the modifiers (mac host 0x20164b). In host.dll the link has moved
//      the constant into ParseEntry, which does not read the argument. guess: its type bool and its name
// guess: template and method names CDACBalanceCollection, CDACDataSet, LoadBaseSets, LoadSet, ParseSet, ParseEntry.
// A source that includes this header defines SOURCE2_NO_GLOBAL_DELETE and declares LoadDACDef for its definition type.
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

#include "dac_definition_ids.h"
#include "dac_definitions.h"
#include "dac_game_manager.h"
#include "dac_shareddefs.h"
#include "host_game_ops.h"
#include "tier0_memalloc.h"
#include "tier1/kv3_context.h"
#include "tier1/utlhashmaplarge.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

extern "C" {
__declspec(dllimport) void __cdecl LoggingSystem_Log(int nChannel, int nSeverity, const char* pszMsg, ...);
}

extern int g_nLogChannel_DAC; // src: host.dll:0x3b5b48

bool IsEntryDisabledByContentGroup(const void* pCollection, const char* pszName, KeyValues3* pSubKV); // src: host.dll:0x1c1c30

struct DACNameHash_t {
    uint32_t operator()(const char* const& key) const {
        return MurmurHash3_32(key, static_cast<int>(strlen(key)), 1047, false);
    }
};

struct DACNameEqual_t {
    bool operator()(const char* const& lhs, const char* const& rhs) const {
        return strcmp(lhs, rhs) == 0;
    }
};

template <class T>
void AssignDACDefEntry(T* pDst, const T* pSrc); // src: host.dll:0x1d9710; host_dac_def_assign.cpp

template <class T>
struct CDACDataSet {
    CUtlVector<T*> m_vecEntries;                                                  // +0x00
    CUtlHashMapLarge<uint64_t, T*> m_mapById;                                     // +0x18
    CUtlHashMapLarge<const char*, T*, DACNameEqual_t, DACNameHash_t> m_mapByName; // +0x70
    CUtlVector<T*> m_vecRemovedEntries;                                           // +0xc8
    ~CDACDataSet();
};
static_assert(sizeof(CDACDataSet<IDACGameDefinition>) == 0xe0, "CDACDataSet size");

// The set in use. src: Linux host 0x2407f0 receives the address of this member of the collection. guess: names
template <class T>
struct CDACActiveDataSet {
    CDACDataSet<T>* m_pSet;

    T* FindByName(const char* pszName) const {
        if (!m_pSet)
            return nullptr;
        int idx = m_pSet->m_mapByName.Find(pszName);
        if (idx == m_pSet->m_mapByName.InvalidIndex())
            return nullptr;
        return m_pSet->m_mapByName.Element(idx);
    }
};

// Definitions without a number, only with a name. src: mac host 0x201270 and 0x2042c0 receive no key and pass 1 and the id 0.
class DACNoID_t {
public:
    DACNoID_t() : m_Value(0) {}
    uint8_t m_Value;
};
inline uint64_t GetDefinitionID(DACNoID_t) { return 0; }
inline uint64_t GetDefinitionID(DACPuzzleID_t id) { return static_cast<uint64_t>(id.m_nValue); }
inline uint64_t GetDefinitionID(DACUnderlordBuildID_t id) {
    return (static_cast<uint64_t>(static_cast<uint32_t>(id.m_nHigh)) << 32) | static_cast<uint64_t>(id.m_nLow);
}
template <class TKey>
uint64_t GetDefinitionID(TKey id) { return static_cast<uint64_t>(static_cast<int64_t>(id.m_Value)); }

template <class TKey> struct IsFoundByNameOnly { static constexpr bool value = false; };
template <> struct IsFoundByNameOnly<DACNoID_t> { static constexpr bool value = true; };

template <class T, class TKey>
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

    CUtlString m_strName;                                            // +0x000
    CKeyValues3Context m_kv3Context;                                 // +0x008..+0x637
    CDACDataSet<T>* m_pSets[3];                                      // +0x638..+0x64f
    CDACActiveDataSet<T> m_activeSet;                                // +0x650
    CUtlVector<CDACDataSet<T>*> m_vecOwnedSets;                      // +0x658..+0x66f
    CUtlVector<CDACBalanceCollection<T, TKey>*> m_vecSources;        // +0x670..+0x687

    bool ParseEntry(const char* pszName, KeyValues3* pSubKV, T* pEntry, CDACDataSet<T>* pSet, bool bFindByNameOnly, uint64_t nInvalidID);
    bool ParseSet(KeyValues3* pKV, CDACDataSet<T>* pSet, bool bFindByNameOnly, uint64_t nInvalidID);
    bool LoadSet(int nSetIndex, const char* pszSetName, TKey nInvalidID);
    // src: host.dll:0x1c8b70 (synergies), 0x1c9270, 0x1c9650, 0x1ca1e0, 0x1ca5e0, 0x1ca9a0. Every caller loads these types with the
    // default key, and the link has put it into the function: the callers set no fourth argument (0x1c5862, 0x1c5876).
    bool LoadSet(int nSetIndex, const char* pszSetName);
    bool LoadBaseSets(TKey nInvalidID);
    bool LoadBaseSets(); // the default key is the invalid id (host.dll:0x1c5a30)
    // src: host.dll:0x1cd100. The frame of MergeFrom has room for a fifth argument (0x30 bytes, host.dll:0x1c5ea4) that MergeSet does
    // not read. guess: that it is the index of the set
    bool MergeSet(CDACDataSet<T>** ppDstSet, CDACBalanceCollection<T, TKey>* pSource, CDACDataSet<T>** ppSrcSet, int nSetIndex);
    bool MergeFrom(CDACBalanceCollection<T, TKey>* pSource, TKey nInvalidID); // src: host.dll:0x1c5a70
    bool MergeFrom(CDACBalanceCollection<T, TKey>* pSource);                  // src: host.dll:0x1c5e90
    CUtlVector<T*> GetActiveEntries() const; // src: host.dll:0x1c5200, one body for all thirteen types; guess: name
    bool HasActiveDefinitionSet() const { return m_activeSet.m_pSet != nullptr; } // src: str "pGameDefsData->HasActiveDefinitionSet()" (host.dll:0x1c39c0)
    void SelectActiveSet(int nDefSet) { // guess: name (inlined in host.dll:0x1c39c0)
        switch (nDefSet) {
        case 2:
            if (m_pSets[2]) {
                m_activeSet.m_pSet = m_pSets[2];
                break;
            }
        case 1:
            if (m_pSets[1]) {
                m_activeSet.m_pSet = m_pSets[1];
                break;
            }
        case 0:
        default:
            m_activeSet.m_pSet = m_pSets[0];
            break;
        }
    }
};
static_assert(sizeof(CDACBalanceCollection<IDACGameDefinition, DACAbilityID_t>) == 0x688, "CDACBalanceCollection size");

template <class T, class TKey>
CUtlVector<T*> CDACBalanceCollection<T, TKey>::GetActiveEntries() const {
    CUtlVector<T*> vecEntries;
    if (!m_activeSet.m_pSet)
        return vecEntries;
    for (T* pEntry : m_activeSet.m_pSet->m_vecEntries)
        vecEntries.AddToTail(pEntry);
    return vecEntries;
}

template <class T, class TKey>
bool CDACBalanceCollection<T, TKey>::LoadBaseSets(TKey nInvalidID) {
    LoadSet(0, "set_base", nInvalidID);
    LoadSet(1, "set_balance", nInvalidID);
    return true;
}

template <class T, class TKey>
bool CDACBalanceCollection<T, TKey>::LoadBaseSets() {
    LoadSet(0, "set_base");
    LoadSet(1, "set_balance");
    return true;
}
