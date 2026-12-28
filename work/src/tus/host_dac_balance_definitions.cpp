// Loads the balance data of eleven definition types: LoadBaseSets -> LoadSet -> ParseSet -> ParseEntry.
// src: the direct calls in host.dll from 0x1c5760 on; what each name rests on stands in dac_balance_collection.h
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/dac_ability_data.h"
#include "source2/dac_balance_collection.h"
#include "source2/dac_bot_data.h"
#include "source2/dac_bot_personality.h"
#include "source2/dac_definition_ids.h"
#include "source2/dac_definitions.h"
#include "source2/dac_modifier_data.h"
#include "source2/dac_streetfight_def.h"
#include "source2/tier1/utlstringlist.h"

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

// guess: name; expanded in host.dll:0x1c1c30
static int FindNameCaseless(const CUtlStringList& vecNames, const char* pszName) {
    for (int i = 0; i < vecNames.Count(); ++i) {
        const char* pszCandidate = vecNames[i];
        if (V_stricmp_fast(pszCandidate, pszName) == 0)
            return i;
    }
    return -1;
}

// host.dll:0x1c1c30 (289 B). src: str "content_enable_group"; called by the thirteen ParseEntry only. The list of enabled groups stays
// empty. Nothing reads the first two parameters. guess: names
bool IsEntryDisabledByContentGroup(const void* pCollection, const char* pszName, KeyValues3* pSubKV) {
    const char* pszGroup = pSubKV->GetMemberStringRaw(CKV3MemberName(0x15e46538u, "content_enable_group"), nullptr);
    if (!pszGroup || !pszGroup[0])
        return false;

    static CUtlStringList s_vecEnabledGroups;
    if (FindNameCaseless(s_vecEnabledGroups, pszGroup) != -1)
        return false;
    return true;
}

template <class T, class TKey>
bool CDACBalanceCollection<T, TKey>::ParseEntry(
    const char* pszName, KeyValues3* pSubKV, T* pEntry, CDACDataSet<T>* pSet, bool bFindByNameOnly, uint64_t nInvalidID)
{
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
                if (nID == nInvalidID && !bFindByNameOnly) {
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
                    if (!bFindByNameOnly)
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

template <class T, class TKey>
bool CDACBalanceCollection<T, TKey>::ParseSet(KeyValues3* pKV, CDACDataSet<T>* pSet, bool bFindByNameOnly, uint64_t nInvalidID)
{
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
        bSuccess &= ParseEntry(pszName, pSubKV, pEntry, pSet, bFindByNameOnly, nInvalidID);
    }
    return bSuccess;
}

template <class T, class TKey>
bool CDACBalanceCollection<T, TKey>::LoadSet(int nSetIndex, const char* pszSetName, TKey nInvalidID)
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
    if (!ParseSet(pKV, pSet, IsFoundByNameOnly<TKey>::value, GetDefinitionID(nInvalidID)))
        return false;
    m_pSets[nSetIndex] = pSet;
    return true;
}

template <class T, class TKey>
bool CDACBalanceCollection<T, TKey>::LoadSet(int nSetIndex, const char* pszSetName) {
    return LoadSet(nSetIndex, pszSetName, TKey());
}

#define IMPLEMENT_DAC_FIND_BY_NAME(ReturnType, MethodName, Handle) \
    ReturnType CDACGameManager::MethodName(const char* pszName) { \
        auto* pCol = Handle ? Handle->m_pData : nullptr; \
        return pCol->m_activeSet.FindByName(pszName); \
    }

IMPLEMENT_DAC_FIND_BY_NAME(const DAC_AbilityData_t*, FindAbilityDefinitionByName, m_hAbilities)
IMPLEMENT_DAC_FIND_BY_NAME(const DACItemDef*, FindItemDefinitionByName, m_hItems)
IMPLEMENT_DAC_FIND_BY_NAME(const DAC_ModifierData_t*, FindModifierDefinitionByName, m_hModifiers)
IMPLEMENT_DAC_FIND_BY_NAME(const DAC_SynergyData_t*, FindSynergyDefinitionByName, m_hSynergies)
IMPLEMENT_DAC_FIND_BY_NAME(const DAC_WaveData_t*, FindWaveDefinitionByName, m_hWaves)
IMPLEMENT_DAC_FIND_BY_NAME(const DACUnitDef*, FindUnitDefinitionByName, m_hUnits)
IMPLEMENT_DAC_FIND_BY_NAME(const CDACStreetfightDef*, FindStreetfightDefinitionByName, m_hStreetfights)
IMPLEMENT_DAC_FIND_BY_NAME(const UnderlordBuild_t*, FindUnderlordBuildByName, m_hUnderlordBuilds)
IMPLEMENT_DAC_FIND_BY_NAME(const DAC_BotData_t*, FindBotDefinitionByName, m_hBots)
IMPLEMENT_DAC_FIND_BY_NAME(const DAC_BotDifficulty_t*, FindBotDifficultyByName, m_hBotDifficulties)
IMPLEMENT_DAC_FIND_BY_NAME(const DAC_BotPersonality_t*, FindBotPersonalityByName, m_hBotPersonalities)

// Emits the loaders of each type from the topmost one that is written here. Their callers have no matching source yet:
// CDACGameManager::Init (host.dll:0x1c2100) calls LoadBaseSets, and the LoadBaseSets of the last seven types call LoadSet.
template bool CDACBalanceCollection<DAC_AbilityData_t, DACAbilityID_t>::LoadBaseSets(DACAbilityID_t nInvalidID);
template bool CDACBalanceCollection<DACItemDef, DACAbilityID_t>::LoadBaseSets(DACAbilityID_t nInvalidID);
template bool CDACBalanceCollection<UnderlordBuild_t, DACUnderlordBuildID_t>::LoadBaseSets(DACUnderlordBuildID_t nInvalidID);
template bool CDACBalanceCollection<CDACStreetfightDef, DACStreetfightID_t>::LoadBaseSets(DACStreetfightID_t nInvalidID);
template bool CDACBalanceCollection<DAC_ModifierData_t, DACNoID_t>::LoadSet(int nSetIndex, const char* pszSetName, DACNoID_t nInvalidID);
template bool CDACBalanceCollection<DAC_BotPersonality_t, DACBotPersonalityID_t>::LoadSet(int nSetIndex, const char* pszSetName);
template bool CDACBalanceCollection<DAC_SynergyData_t, DACSynergyID_t>::LoadSet(int nSetIndex, const char* pszSetName);
template bool CDACBalanceCollection<DAC_WaveData_t, DACWaveID_t>::LoadSet(int nSetIndex, const char* pszSetName);
template bool CDACBalanceCollection<DACUnitDef, DACUnitID_t>::LoadSet(int nSetIndex, const char* pszSetName);
template bool CDACBalanceCollection<DAC_BotData_t, DACBotID_t>::LoadSet(int nSetIndex, const char* pszSetName);
template bool CDACBalanceCollection<DAC_BotDifficulty_t, DACBotDifficultyID_t>::LoadSet(int nSetIndex, const char* pszSetName);
