// src: str "Missing required '%s' in compiled '%s'\n", "set_base", "set_balance"
//      CDACBalanceCollection<T, TKey>::LoadSet and ParseSet instantiations in host.dll:
//        0x1c7ea0 (747 B)  CDACBalanceCollection<DAC_AbilityData_t, DACAbilityID_t>::LoadSet
//        0x1c8190 (747 B)  CDACBalanceCollection<DACItemDef, DACAbilityID_t>::LoadSet
//        0x1dc7b0 (379 B)  CDACBalanceCollection<DAC_AbilityData_t, DACAbilityID_t>::ParseSet
//        0x1dc930 (459 B)  CDACBalanceCollection<DACItemDef, DACAbilityID_t>::ParseSet
//        0x1dcb00 (496 B)  CDACBalanceCollection<DAC_ModifierData_t, DACNoID_t>::ParseSet
//        0x1dd0a0 (431 B)  CDACBalanceCollection<DAC_BotPersonality_t, DACBotPersonalityID_t>::ParseSet
// guess: template and method names CDACBalanceCollection, CDACDataSet, LoadSet, ParseSet, ParseEntry.
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

#include "source2/dac_ability_data.h"
#include "source2/dac_bot_personality.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/dac_modifier_data.h"
#include "source2/dac_shareddefs.h"
#include "source2/host_game_ops.h"
#include "source2/tier0_memalloc.h"
#include "source2/tier1/kv3_context.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

extern "C" {
__declspec(dllimport) void __cdecl LoggingSystem_Log(int nChannel, int nSeverity, const char* pszMsg, ...);
}

extern int g_nLogChannel_DAC; // src: host.dll:0x3b5b48

bool IsEntryDisabledByContentGroup(const void* pCollection, const char* pszName, KeyValues3* pSubKV); // src: host.dll:0x1c1c30

bool LoadDACDef(DAC_AbilityData_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils);    // src: host.dll:0x1b3920
bool LoadDACDef(DACItemDef* pDef, KeyValues3* pKV, CInitializeUtils* pUtils);           // src: host.dll:0x1b5d60
bool LoadDACDef(DAC_ModifierData_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils);   // src: host.dll:0x1b6fa0
bool LoadDACDef(DAC_BotPersonality_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils); // src: host.dll:0x1ba470

// guess: key tag for modifier balance collection (no integer ID) and strong ID wrapper for bot personalities (invalid -1).
class DACNoID_t {
public:
    DACNoID_t() : m_Value(false) {}
    bool m_Value;
};

class DACBotPersonalityID_t {
public:
    DACBotPersonalityID_t() : m_Value(-1) {}
    int32_t m_Value;
};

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
struct CDACDataSet {
    CUtlVector<T*> m_vecEntries;                                                  // +0x00
    CUtlHashMapLarge<uint64_t, T*> m_mapById;                                     // +0x18
    CUtlHashMapLarge<const char*, T*, DACNameEqual_t, DACNameHash_t> m_mapByName; // +0x70
    CUtlVector<T*> m_vecRemovedEntries;                                           // +0xc8
    ~CDACDataSet();
};
static_assert(sizeof(CDACDataSet<DAC_AbilityData_t>) == 0xe0, "CDACDataSet size");

template <class T, class TKey, bool bHasID = true>
class CDACBalanceCollection {
public:
    CUtlString m_strName;                                            // +0x000
    CKeyValues3Context m_kv3Context;                                 // +0x008..+0x637
    CDACDataSet<T>* m_pSets[3];                                      // +0x638..+0x64f
    CDACDataSet<T>* m_pActiveSet;                                    // +0x650
    CUtlVector<CDACDataSet<T>*> m_vecOwnedSets;                      // +0x658..+0x66f
    CUtlVector<CDACBalanceCollection<T, TKey, bHasID>*> m_vecSources;// +0x670..+0x687

    bool ParseEntry(const char* pszName, KeyValues3* pSubKV, T* pEntry, CDACDataSet<T>* pSet, void* pUnused, uint64_t nInvalidID);
    bool ParseSet(KeyValues3* pKV, CDACDataSet<T>* pSet, void* pUnused, uint64_t nInvalidID);
    bool LoadSet(int nSetIndex, const char* pszSetName, TKey nInvalidID);
    bool LoadBaseSets(TKey nInvalidID);
    bool LoadBaseSetsDefault();
};
static_assert(sizeof(CDACBalanceCollection<DAC_AbilityData_t, DACAbilityID_t>) == 0x688, "CDACBalanceCollection size");

template <class T, class TKey, bool bHasID>
bool CDACBalanceCollection<T, TKey, bHasID>::ParseEntry(
    const char* pszName, KeyValues3* pSubKV, T* pEntry, CDACDataSet<T>* pSet, void* pUnused, uint64_t nInvalidID)
{
    (void)pUnused;
    bool bRet;
    if (IsEntryDisabledByContentGroup(this, pszName, pSubKV)) {
        bRet = true;
    } else {
        CInitializeUtils utils(pszName, pSubKV, nInvalidID);
        if (!LoadDACDef(pEntry, pSubKV, &utils)) {
            if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(2))) {
                LoggingSystem_Log(g_nLogChannel_DAC, 2, "Failed to initialize game definition for '%s': KV3 Table Name '%s'\n", m_strName.Get(), pszName);
            }
        } else {
            const char* pszDefName = static_cast<const char*>(utils.m_pResolvedMember);
            if (!pszDefName || !pszDefName[0]) {
                if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(2))) {
                    LoggingSystem_Log(g_nLogChannel_DAC, 2, "Found uninitialized or empty name when loading game definitions for '%s': KV3 Table Name '%s'\n", m_strName.Get(), pszName);
                }
            } else {
                uint64_t nID = utils.m_nID;
                if (bHasID && nID == nInvalidID) {
                    if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(2))) {
                        LoggingSystem_Log(g_nLogChannel_DAC, 2, "Found Invalid ID when loading game definitions for '%s': Name '%s'\n", m_strName.Get(), pszDefName);
                    }
                } else if (bHasID && pSet->m_mapById.Find(nID) != pSet->m_mapById.InvalidIndex()) {
                    if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(2))) {
                        LoggingSystem_Log(g_nLogChannel_DAC, 2, "Found ID collision when loading game definitions for '%s': Name '%s', ID %lld\n", m_strName.Get(), pszDefName, nID);
                    }
                } else if (pSet->m_mapByName.Find(pszDefName) != pSet->m_mapByName.InvalidIndex()) {
                    if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(2))) {
                        LoggingSystem_Log(g_nLogChannel_DAC, 2, "Found name collision when loading game definitions for '%s': Name '%s'\n", m_strName.Get(), pszDefName);
                    }
                } else {
                    T* pNew = pEntry;
                    pSet->m_vecEntries.AddToTail(pNew);
                    if (bHasID)
                        pSet->m_mapById.Insert(nID, pNew);
                    pSet->m_mapByName.Insert(pszDefName, pNew);
                    return true;
                }
            }
        }
        bRet = false;
    }
    delete pEntry;
    return bRet;
}

template <class T, class TKey, bool bHasID>
bool CDACBalanceCollection<T, TKey, bHasID>::ParseSet(KeyValues3* pKV, CDACDataSet<T>* pSet, void* pUnused, uint64_t nInvalidID)
{
    (void)pUnused;
    struct Iter {
        KeyValues3* m_pKV;
        int32_t m_i;
        int32_t m_n;
        explicit Iter(KeyValues3* p) : m_pKV(p), m_i(0), m_n(p->GetMemberCount()) {}
        bool GetCurrent(KeyValues3*& pVal, const char*& pszName) const {
            if (m_i == m_n)
                return false;
            pVal = m_pKV->GetMemberByIndex(m_i);
            pszName = m_pKV->GetMemberNameEx(m_i).m_pszName;
            return true;
        }
        void Next() { ++m_i; }
    };
    bool bSuccess = true;
    KeyValues3* pSubKV;
    const char* pszName;
    for (Iter it(pKV); it.GetCurrent(pSubKV, pszName); it.Next()) {
        void* pMem = g_pMemAlloc->Alloc(sizeof(T));
        T* pEntry = pMem ? new (pMem) T : nullptr;
        bSuccess &= ParseEntry(pszName, pSubKV, pEntry, pSet, nullptr, nInvalidID);
    }
    return bSuccess;
}

template <class T, class TKey, bool bHasID>
bool CDACBalanceCollection<T, TKey, bHasID>::LoadSet(int nSetIndex, const char* pszSetName, TKey nInvalidID)
{
    CKV3MemberNameChecked checked(pszSetName);
    KeyValues3* pRoot = m_kv3Context.Root();
    int nHint = -1;
    KeyValues3* pKV = pRoot->FindMember(CKV3MemberName(checked.m_nHash, checked.m_pszName), &nHint);
    if (!pKV) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(2))) {
            LoggingSystem_Log(g_nLogChannel_DAC, 2, "Missing required '%s' in compiled '%s'\n", pszSetName, m_strName.Get());
        }
        return false;
    }
    void* pMem = g_pMemAlloc->Alloc(sizeof(CDACDataSet<T>));
    CDACDataSet<T>* pSet = pMem ? new (pMem) CDACDataSet<T> : nullptr;
    m_vecOwnedSets.AddToTail(pSet);
    if (!ParseSet(pKV, pSet, nullptr, static_cast<uint64_t>(static_cast<int64_t>(nInvalidID.m_Value)))) {
        return false;
    }
    m_pSets[nSetIndex] = pSet;
    return true;
}

template <class T, class TKey, bool bHasID>
bool CDACBalanceCollection<T, TKey, bHasID>::LoadBaseSets(TKey nInvalidID) {
    LoadSet(0, "set_base", nInvalidID);
    LoadSet(1, "set_balance", nInvalidID);
    return true;
}

template <class T, class TKey, bool bHasID>
bool CDACBalanceCollection<T, TKey, bHasID>::LoadBaseSetsDefault() {
    LoadSet(0, "set_base", TKey());
    LoadSet(1, "set_balance", TKey());
    return true;
}

template class CDACBalanceCollection<DAC_AbilityData_t, DACAbilityID_t, true>;
template class CDACBalanceCollection<DACItemDef, DACAbilityID_t, true>;
template class CDACBalanceCollection<DAC_ModifierData_t, DACNoID_t, false>;
template class CDACBalanceCollection<DAC_BotPersonality_t, DACBotPersonalityID_t, true>;
