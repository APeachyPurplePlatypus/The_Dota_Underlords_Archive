// src: str "Failed to initialize game definition for '%s': KV3 Table Name '%s'\n",
//          "Found uninitialized or empty name when loading game definitions for '%s': KV3 Table Name '%s'\n",
//          "Found Invalid ID when loading game definitions for '%s': Name '%s'\n",
//          "Found ID collision when loading game definitions for '%s': Name '%s', ID %lld\n",
//          "Found name collision when loading game definitions for '%s': Name '%s'\n"
//      CDACBalanceCollection<T, TKey, bHasID>::ParseEntry instantiations in host.dll (11 functions, 10,418 B):
//        0x1c53a0 (955 B)  UnderlordBuild_t
//        0x1e06d0 (955 B)  DAC_AbilityData_t
//        0x1e0a90 (955 B)  DACItemDef
//        0x1e0e50 (868 B)  DAC_ModifierData_t (bHasID = false)
//        0x1e1590 (955 B)  DAC_SynergyData_t
//        0x1e1c90 (955 B)  DAC_WaveData_t
//        0x1e2050 (955 B)  DACUnitDef
//        0x1e2410 (955 B)  CDACStreetfightDef
//        0x1e27d0 (955 B)  DAC_BotData_t
//        0x1e2b90 (955 B)  DAC_BotDifficulty_t
//        0x1e2f50 (955 B)  DAC_BotPersonality_t
// guess: template and method names CDACBalanceCollection, CDACDataSet, ParseEntry, ParseSet, LoadSet, LoadDACDef.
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
#include "source2/dac_streetfight_def.h"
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

// src: Source SDK 2013 tier1/utlstring.h CUtlStringList (host.dll:0x1c1c30 / atexit dtor 0x2cb860)
class CUtlStringList : public CUtlVector<char*> {
public:
    ~CUtlStringList() {
        for (int i = 0; i < m_Size; ++i) {
            g_pMemAlloc->Free(m_Memory.m_pMemory[i]);
        }
    }

    int Find(const char* psz) const {
        for (int i = 0; i < m_Size; ++i) {
            const char* p = m_Memory.m_pMemory[i];
            if (V_stricmp_fast(p, psz) == 0)
                return i;
        }
        return -1;
    }
};

// src: str "content_enable_group" (host.dll:0x1c1c30, 289 B); linked in-TU so /GL IPRA sees register preservation.
bool IsEntryDisabledByContentGroup(const void* pCollection, const char* pszName, KeyValues3* pSubKV) {
    (void)pCollection;
    (void)pszName;
    const char* pszGroup = pSubKV->GetMemberStringRaw(CKV3MemberName(0x15e46538u, "content_enable_group"), nullptr);
    if (!pszGroup || !pszGroup[0])
        return false;

    static CUtlStringList s_vecEnabledGroups;
    if (s_vecEnabledGroups.Find(pszGroup) != -1)
        return false;

    return true;
}

// src: RTTI .?AUDAC_BotData_t@@ and .?AUDAC_BotDifficulty_t@@ (host.dll, forward-declared in dac_game_manager.h).
struct DAC_BotData_t : public IDACGameDefinition {
    int32_t m_nID; // +0x08
};

struct DAC_BotDifficulty_t : public IDACGameDefinition {
    int32_t m_nID;                     // +0x08
    const char* m_pszName;             // +0x10
    CUtlVector<int32_t> m_vecBots;     // +0x18
    CUtlVector<int32_t> m_vecBotsPB;   // +0x30
    KeyValues3* m_pKeyValues;          // +0x48
};
static_assert(sizeof(DAC_BotDifficulty_t) == 0x50, "DAC_BotDifficulty_t size");

bool LoadDACDef(DAC_AbilityData_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils);    // src: host.dll:0x1b3920
bool LoadDACDef(DACItemDef* pDef, KeyValues3* pKV, CInitializeUtils* pUtils);           // src: host.dll:0x1b5d60
bool LoadDACDef(DAC_ModifierData_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils);   // src: host.dll:0x1b6fa0
bool LoadDACDef(DAC_SynergyData_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils);    // src: host.dll:0x1b78f0
bool LoadDACDef(DAC_WaveData_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils);       // src: host.dll:0x1b8d30
bool LoadDACDef(DACUnitDef* pDef, KeyValues3* pKV, CInitializeUtils* pUtils);           // src: host.dll:0x1b1470
bool LoadDACDef(CDACStreetfightDef* pDef, KeyValues3* pKV, CInitializeUtils* pUtils);   // src: host.dll:0x1b92c0
bool LoadDACDef(UnderlordBuild_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils);     // src: host.dll:0x1b9830
bool LoadDACDef(DAC_BotData_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils);        // src: host.dll:0x1b9a10
bool LoadDACDef(DAC_BotDifficulty_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils);  // src: host.dll:0x1ba0f0
bool LoadDACDef(DAC_BotPersonality_t* pDef, KeyValues3* pKV, CInitializeUtils* pUtils); // src: host.dll:0x1ba470

// guess: strong key wrappers for each DAC balance collection's invalid-ID sentinel.
class DACNoID_t {
public:
    DACNoID_t() : m_Value(false) {}
    bool m_Value;
};

class DACSynergyID_t {
public:
    DACSynergyID_t() : m_Value(-1) {}
    int32_t m_Value;
};

class DACWaveID_t {
public:
    DACWaveID_t() : m_Value(-1) {}
    int32_t m_Value;
};

class DACUnitID_t {
public:
    DACUnitID_t() : m_Value(-1) {}
    int32_t m_Value;
};

class DACStreetfightID_t {
public:
    DACStreetfightID_t() : m_Value(0) {}
    uint32_t m_Value;
};

class DACUnderlordBuildID_t {
public:
    DACUnderlordBuildID_t() : m_Value(0) {}
    uint64_t m_Value;
};

class DACBotID_t {
public:
    DACBotID_t() : m_Value(-1) {}
    int32_t m_Value;
};

class DACBotDifficultyID_t {
public:
    DACBotDifficultyID_t() : m_Value(-1) {}
    int32_t m_Value;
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

    bool ParseEntry(const char* pszName, KeyValues3* pSubKV, T* pEntry, CDACDataSet<T>* pSet, bool bUnused, uint64_t nInvalidID);
    bool ParseSet(KeyValues3* pKV, CDACDataSet<T>* pSet, bool bUnused, uint64_t nInvalidID);
    bool LoadSet(int nSetIndex, const char* pszSetName, TKey nInvalidID);
    bool LoadBaseSets(TKey nInvalidID);
    bool LoadBaseSetsDefault();

    // Real lookup method (also matched via CDACGameManager::Find*ByName in host.dll:0x1bedb0..0x1c1317);
    // gives m_mapByName.Find its second in-TU caller so /GL keeps Find out-of-line with IPRA mod-ref.
    T* FindByName(const char* pszName) const {
        if (!m_pActiveSet)
            return nullptr;
        int idx = m_pActiveSet->m_mapByName.Find(pszName);
        if (idx == m_pActiveSet->m_mapByName.InvalidIndex())
            return nullptr;
        return m_pActiveSet->m_mapByName.Element(idx);
    }
};
static_assert(sizeof(CDACBalanceCollection<DAC_AbilityData_t, DACAbilityID_t>) == 0x688, "CDACBalanceCollection size");

template <class T, class TKey, bool bHasID>
bool CDACBalanceCollection<T, TKey, bHasID>::ParseEntry(
    const char* pszName, KeyValues3* pSubKV, T* pEntry, CDACDataSet<T>* pSet, bool bUnused, uint64_t nInvalidID)
{
    (void)bUnused;
    T* pDef = pEntry;
    bool bRet;
    if (IsEntryDisabledByContentGroup(this, pszName, pSubKV)) {
        bRet = true;
    } else {
        CInitializeUtils utils(pszName, pSubKV, nInvalidID);
        if (!LoadDACDef(pDef, pSubKV, &utils)) {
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
                } else if (pSet->m_mapById.Find(nID) != pSet->m_mapById.InvalidIndex()) {
                    if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(2))) {
                        LoggingSystem_Log(g_nLogChannel_DAC, 2, "Found ID collision when loading game definitions for '%s': Name '%s', ID %lld\n", m_strName.Get(), pszDefName, nID);
                    }
                } else if (pSet->m_mapByName.Find(pszDefName) != pSet->m_mapByName.InvalidIndex()) {
                    if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(2))) {
                        LoggingSystem_Log(g_nLogChannel_DAC, 2, "Found name collision when loading game definitions for '%s': Name '%s'\n", m_strName.Get(), pszDefName);
                    }
                } else {
                    T* pNew = pDef;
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
    delete pDef;
    return bRet;
}

template <class T, class TKey, bool bHasID>
bool CDACBalanceCollection<T, TKey, bHasID>::ParseSet(KeyValues3* pKV, CDACDataSet<T>* pSet, bool bUnused, uint64_t nInvalidID)
{
    (void)bUnused;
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
        bSuccess &= ParseEntry(pszName, pSubKV, pEntry, pSet, false, nInvalidID);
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
    if (!ParseSet(pKV, pSet, false, static_cast<uint64_t>(static_cast<int64_t>(nInvalidID.m_Value)))) {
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
template class CDACBalanceCollection<DAC_SynergyData_t, DACSynergyID_t, true>;
template class CDACBalanceCollection<DAC_WaveData_t, DACWaveID_t, true>;
template class CDACBalanceCollection<DACUnitDef, DACUnitID_t, true>;
template class CDACBalanceCollection<CDACStreetfightDef, DACStreetfightID_t, true>;
template class CDACBalanceCollection<UnderlordBuild_t, DACUnderlordBuildID_t, true>;
template class CDACBalanceCollection<DAC_BotData_t, DACBotID_t, true>;
template class CDACBalanceCollection<DAC_BotDifficulty_t, DACBotDifficultyID_t, true>;
template class CDACBalanceCollection<DAC_BotPersonality_t, DACBotPersonalityID_t, true>;
