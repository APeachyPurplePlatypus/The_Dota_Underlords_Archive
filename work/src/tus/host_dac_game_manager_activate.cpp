// src: game/host/dac/dac_gamemanager.cpp (`host.dll:0x1c39c0`, CDACGameManager::ActivateDefinitionSet, 4,035 B, 5 chunks)
// Link-time (/GL) group: whole-program alias analysis hoists g_nLogChannel_DAC load above member stores.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, flags=["/GL", "/Ob3", "/d2OptimizeMagicStatics-", "/fp:fast", "/volatileMetadata-", "/Iwork/include", "/Iwork/protos/gen", "/Iwork/vendor/protobuf-3.5.1/src"]).

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/dac_ability_data.h"
#include "source2/dac_balance_collection.h"
#include "source2/dac_bot_data.h"
#include "source2/dac_bot_personality.h"
#include "source2/dac_definition_ids.h"
#include "source2/dac_definitions.h"
#include "source2/dac_modifier_data.h"
#include "source2/dac_puzzle_def.h"
#include "source2/dac_streetfight_def.h"
#include "source2/host_game_ops.h"
#include "source2/tier0/dbg.h"
#include "source2/tier1/kv3.h"

extern IDACGameManager* g_pDACGameManager; // src: host.dll:0x3a7b90

void operator delete(void* p, size_t n) noexcept; // src: host.dll:0x2a8218

// src: str "DACItemDef::RebindReferences", assert dac_gamedefinitions.cpp:956 (inlined in host.dll:0x1c39c0)
inline void DACItemDef::RebindReferences() {
    m_pUnitDef = nullptr;
    m_nUnitCount = 0;
    m_nSupportUnitCount = 0;
    if (m_pszUnitName && m_pszUnitName[0]) {
        m_pUnitDef = g_pDACGameManager->FindUnitDefinitionByName(m_pszUnitName);
        if (!m_pUnitDef) {
            static AssertSiteState_t s_st;
            static const AssertSiteInfo_t s_info = {
                &s_st, nullptr,
                "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\host\\dac\\dac_gamedefinitions.cpp",
                "DACItemDef::RebindReferences", "m_pUnitDef", "956", 0x14
            };
            if (AssertMsg_ConditionFailed(&s_info, "Assertion Failed in function %s():\n%s", "DACItemDef::RebindReferences", "m_pUnitDef"))
                __debugbreak();
        }
        m_nUnitCount = m_pKVData->GetMemberInt(CKV3MemberName(0x4a039650u, "unitCount"), 1);
        m_nSupportUnitCount = m_pKVData->GetMemberInt(CKV3MemberName(0x625834c5u, "supportUnitCount"), 0);
    }
}

// src: str "DAC_WaveData_t::RebindReferences", assert dac_gamedefinitions.cpp:1235 (inlined in host.dll:0x1c39c0)
inline void DAC_WaveData_t::RebindReferences() {
    for (DAC_WaveUnit_t& waveUnit : m_vecUnits) {
        waveUnit.pUnitDef = g_pDACGameManager->FindUnitDefinitionByName(waveUnit.m_pszUnitName);
        if (!waveUnit.pUnitDef) {
            static AssertSiteState_t s_st;
            static const AssertSiteInfo_t s_info = {
                &s_st, nullptr,
                "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\host\\dac\\dac_gamedefinitions.cpp",
                "DAC_WaveData_t::RebindReferences", "waveUnit.pUnitDef", "1235", 0x14
            };
            if (AssertMsg_ConditionFailed(&s_info, "Assertion Failed in function %s():\n%s", "DAC_WaveData_t::RebindReferences", "waveUnit.pUnitDef"))
                __debugbreak();
        }
    }
}

#define ACTIVATE_DEF_SET(hMember) \
    do { \
        auto* pGameDefsData = (hMember) ? (hMember)->m_pData : nullptr; \
        pGameDefsData->SelectActiveSet(*pDefSet); \
        if (!pGameDefsData->HasActiveDefinitionSet()) { \
            static AssertSiteState_t s_st; \
            static const AssertSiteInfo_t s_info = { \
                &s_st, nullptr, \
                "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\host\\dac\\dac_gamemanager.cpp", \
                "CDACGameManager::ActivateDefinitionSet", "pGameDefsData->HasActiveDefinitionSet()", "1166", 0x14 \
            }; \
            if (AssertMsg_ConditionFailed(&s_info, "Assertion Failed in function %s():\n%s", "CDACGameManager::ActivateDefinitionSet", "pGameDefsData->HasActiveDefinitionSet()")) \
                __debugbreak(); \
        } \
    } while (0)

#define REBIND_DEF_SET(hMember) \
    do { \
        auto* pGameDefsData = (hMember) ? (hMember)->m_pData : nullptr; \
        auto vecEntries = pGameDefsData->GetActiveEntries(); \
        for (auto* pDef : vecEntries) \
            pDef->RebindReferences(); \
    } while (0)

// src: host.dll:0x1c39c0 (4,035 B, 5 chunks); str "CDACGameManager::ActivateDefinitionSet"
void CDACGameManager::ActivateDefinitionSet(const int32_t* pDefSet, const char* pszReason) {
    if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(1))) {
        LoggingSystem_Log(g_nLogChannel_DAC, 1, "Activating Definition Set (%s): eDefinitionSet = %d\n", pszReason, *pDefSet);
    }
    if (m_bHasActiveDefinitionSet && m_nServerDefinitionSet == *pDefSet) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(1))) {
            LoggingSystem_Log(g_nLogChannel_DAC, 1, "... debounced.\n");
        }
        return;
    }

    m_bHasActiveDefinitionSet = true;
    auto* pOldCache = static_cast<DACGameDefsCache_t*>(m_pCachedLists);
    if (pOldCache) {
        pOldCache->~DACGameDefsCache_t();
        operator delete(pOldCache, sizeof(DACGameDefsCache_t));
    }
    void* pMem = g_pMemAlloc->Alloc(sizeof(DACGameDefsCache_t));
    m_pCachedLists = pMem ? new (pMem) DACGameDefsCache_t() : nullptr;
    m_nServerDefinitionSet = *pDefSet;

    if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(1))) {
        LoggingSystem_Log(g_nLogChannel_DAC, 1, "... activated.\n");
    }

    ACTIVATE_DEF_SET(m_hAbilities);
    ACTIVATE_DEF_SET(m_hItems);
    ACTIVATE_DEF_SET(m_hModifiers);
    ACTIVATE_DEF_SET(m_hPuzzles);
    ACTIVATE_DEF_SET(m_hSynergies);
    ACTIVATE_DEF_SET(m_hTutorialStates);
    ACTIVATE_DEF_SET(m_hWaves);
    ACTIVATE_DEF_SET(m_hUnits);
    ACTIVATE_DEF_SET(m_hStreetfights);
    ACTIVATE_DEF_SET(m_hUnderlordBuilds);
    ACTIVATE_DEF_SET(m_hBots);
    ACTIVATE_DEF_SET(m_hBotDifficulties);
    ACTIVATE_DEF_SET(m_hBotPersonalities);

    REBIND_DEF_SET(m_hAbilities);
    REBIND_DEF_SET(m_hItems);
    REBIND_DEF_SET(m_hModifiers);
    REBIND_DEF_SET(m_hPuzzles);
    REBIND_DEF_SET(m_hSynergies);
    REBIND_DEF_SET(m_hTutorialStates);
    REBIND_DEF_SET(m_hWaves);
    REBIND_DEF_SET(m_hUnits);
    REBIND_DEF_SET(m_hStreetfights);
    REBIND_DEF_SET(m_hUnderlordBuilds);
    REBIND_DEF_SET(m_hBots);
    REBIND_DEF_SET(m_hBotDifficulties);
    REBIND_DEF_SET(m_hBotPersonalities);

    for (uint16_t i = m_BuildTree.FirstInorder(); i != CDACBuildRBTree::InvalidIndex(); i = m_BuildTree.NextInorder(i)) {
        auto* pHandler = static_cast<IDACDefChangeHandler*>(m_BuildTree.Element(i));
        pHandler->OnDefinitionSetActivated(m_nServerDefinitionSet);
    }
}
