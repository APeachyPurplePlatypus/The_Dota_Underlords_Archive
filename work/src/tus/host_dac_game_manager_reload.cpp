// src: str "CDACGameManager::HandleReload", "HandleReload", "Failed to merge reload data for %s (%s)\n",
//      "Merged Reload Data for %s (%s)\n", file "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\host\\dac\\dac_gamemanager.cpp" line 1259
//      (host.dll:0x1c49e0, 1,519 B).
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/dac_balance_collection.h"
#include "source2/dac_definition_ids.h"
#include "source2/host_game_ops.h"
#include "source2/resource_strong_handle.h"
#include "source2/tier0/dbg.h"

#define DAC_RELOAD_TABLE_LOG_AND_REACTIVATE(bMerged, pszTableName, pCol) \
    do { \
        if (!(bMerged)) { \
            if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(2))) { \
                LoggingSystem_Log(g_nLogChannel_DAC, 2, "Failed to merge reload data for %s (%s)\n", pszTableName, (pCol)->m_strName.Get()); \
            } \
            return; \
        } \
        if (LoggingSystem_IsChannelEnabled(g_nLogChannel_DAC, static_cast<LoggingSeverity_t>(1))) { \
            LoggingSystem_Log(g_nLogChannel_DAC, 1, "Merged Reload Data for %s (%s)\n", pszTableName, (pCol)->m_strName.Get()); \
        } \
        if (m_bHasActiveDefinitionSet) { \
            m_bHasActiveDefinitionSet = false; \
            ActivateDefinitionSet(&m_nServerDefinitionSet, "HandleReload"); \
        } \
        return; \
    } while (0)

// src: host.dll:0x1c49e0 (1,519 B)
void CDACGameManager::HandleReload(const CWeakHandle<void>& hResource, void* pNewData) {
    const ResourceBindingBase_t* pBinding = hResource.m_pBinding;
    void* pExisting = pBinding ? pBinding->m_pData : nullptr;

    if (static_cast<const void*>(m_hAbilities) == pBinding) {
        auto* pCol = static_cast<CDACBalanceCollection<DAC_AbilityData_t, DACAbilityID_t>*>(pExisting);
        pCol->m_activeSet.m_pSet = nullptr;
        bool bMerged = pCol->MergeFrom(static_cast<CDACBalanceCollection<DAC_AbilityData_t, DACAbilityID_t>*>(pNewData), DACAbilityID_t());
        DAC_RELOAD_TABLE_LOG_AND_REACTIVATE(bMerged, "Abilities", pCol);
    }
    if (static_cast<const void*>(m_hItems) == pBinding) {
        auto* pCol = static_cast<CDACBalanceCollection<DACItemDef, DACAbilityID_t>*>(pExisting);
        pCol->m_activeSet.m_pSet = nullptr;
        bool bMerged = pCol->MergeFrom(static_cast<CDACBalanceCollection<DACItemDef, DACAbilityID_t>*>(pNewData), DACAbilityID_t());
        DAC_RELOAD_TABLE_LOG_AND_REACTIVATE(bMerged, "Items", pCol);
    }
    if (static_cast<const void*>(m_hModifiers) == pBinding) {
        auto* pCol = static_cast<CDACBalanceCollection<DAC_ModifierData_t, DACNoID_t>*>(pExisting);
        pCol->m_activeSet.m_pSet = nullptr;
        bool bMerged = pCol->MergeFrom(static_cast<CDACBalanceCollection<DAC_ModifierData_t, DACNoID_t>*>(pNewData), DACNoID_t());
        DAC_RELOAD_TABLE_LOG_AND_REACTIVATE(bMerged, "Modifiers", pCol);
    }
    if (static_cast<const void*>(m_hPuzzles) == pBinding) {
        auto* pCol = static_cast<CDACBalanceCollection<DACPuzzleDef, DACPuzzleID_t>*>(pExisting);
        pCol->m_activeSet.m_pSet = nullptr;
        bool bMerged = pCol->MergeFrom(static_cast<CDACBalanceCollection<DACPuzzleDef, DACPuzzleID_t>*>(pNewData), DACPuzzleID_t());
        DAC_RELOAD_TABLE_LOG_AND_REACTIVATE(bMerged, "Puzzles", pCol);
    }
    if (static_cast<const void*>(m_hSynergies) == pBinding) {
        auto* pCol = static_cast<CDACBalanceCollection<DAC_SynergyData_t, DACSynergyID_t>*>(pExisting);
        pCol->m_activeSet.m_pSet = nullptr;
        bool bMerged = pCol->MergeFrom(static_cast<CDACBalanceCollection<DAC_SynergyData_t, DACSynergyID_t>*>(pNewData));
        DAC_RELOAD_TABLE_LOG_AND_REACTIVATE(bMerged, "Synergies", pCol);
    }
    if (static_cast<const void*>(m_hTutorialStates) == pBinding) {
        auto* pCol = static_cast<CDACBalanceCollection<DACTutorialDef_State, DACNoID_t>*>(pExisting);
        pCol->m_activeSet.m_pSet = nullptr;
        bool bMerged = pCol->MergeFrom(static_cast<CDACBalanceCollection<DACTutorialDef_State, DACNoID_t>*>(pNewData), DACNoID_t());
        DAC_RELOAD_TABLE_LOG_AND_REACTIVATE(bMerged, "TutorialStates", pCol);
    }
    if (static_cast<const void*>(m_hWaves) == pBinding) {
        auto* pCol = static_cast<CDACBalanceCollection<DAC_WaveData_t, DACWaveID_t>*>(pExisting);
        pCol->m_activeSet.m_pSet = nullptr;
        bool bMerged = pCol->MergeFrom(static_cast<CDACBalanceCollection<DAC_WaveData_t, DACWaveID_t>*>(pNewData));
        DAC_RELOAD_TABLE_LOG_AND_REACTIVATE(bMerged, "Waves", pCol);
    }
    if (static_cast<const void*>(m_hUnits) == pBinding) {
        auto* pCol = static_cast<CDACBalanceCollection<DACUnitDef, DACUnitID_t>*>(pExisting);
        pCol->m_activeSet.m_pSet = nullptr;
        bool bMerged = pCol->MergeFrom(static_cast<CDACBalanceCollection<DACUnitDef, DACUnitID_t>*>(pNewData));
        DAC_RELOAD_TABLE_LOG_AND_REACTIVATE(bMerged, "Units", pCol);
    }
    if (static_cast<const void*>(m_hStreetfights) == pBinding) {
        auto* pCol = static_cast<CDACBalanceCollection<CDACStreetfightDef, DACStreetfightID_t>*>(pExisting);
        pCol->m_activeSet.m_pSet = nullptr;
        bool bMerged = pCol->MergeFrom(static_cast<CDACBalanceCollection<CDACStreetfightDef, DACStreetfightID_t>*>(pNewData), DACStreetfightID_t());
        DAC_RELOAD_TABLE_LOG_AND_REACTIVATE(bMerged, "Streetfights", pCol);
    }
    if (static_cast<const void*>(m_hUnderlordBuilds) == pBinding) {
        auto* pCol = static_cast<CDACBalanceCollection<UnderlordBuild_t, DACUnderlordBuildID_t>*>(pExisting);
        pCol->m_activeSet.m_pSet = nullptr;
        bool bMerged = pCol->MergeFrom(static_cast<CDACBalanceCollection<UnderlordBuild_t, DACUnderlordBuildID_t>*>(pNewData), DACUnderlordBuildID_t());
        DAC_RELOAD_TABLE_LOG_AND_REACTIVATE(bMerged, "UnderlordBuilds", pCol);
    }
    if (static_cast<const void*>(m_hBots) == pBinding) {
        auto* pCol = static_cast<CDACBalanceCollection<DAC_BotData_t, DACBotID_t>*>(pExisting);
        pCol->m_activeSet.m_pSet = nullptr;
        bool bMerged = pCol->MergeFrom(static_cast<CDACBalanceCollection<DAC_BotData_t, DACBotID_t>*>(pNewData));
        DAC_RELOAD_TABLE_LOG_AND_REACTIVATE(bMerged, "Bots", pCol);
    }
    if (static_cast<const void*>(m_hBotDifficulties) == pBinding) {
        auto* pCol = static_cast<CDACBalanceCollection<DAC_BotDifficulty_t, DACBotDifficultyID_t>*>(pExisting);
        pCol->m_activeSet.m_pSet = nullptr;
        bool bMerged = pCol->MergeFrom(static_cast<CDACBalanceCollection<DAC_BotDifficulty_t, DACBotDifficultyID_t>*>(pNewData));
        DAC_RELOAD_TABLE_LOG_AND_REACTIVATE(bMerged, "BotDifficulties", pCol);
    }
    if (static_cast<const void*>(m_hBotPersonalities) == pBinding) {
        auto* pCol = static_cast<CDACBalanceCollection<DAC_BotPersonality_t, DACBotPersonalityID_t>*>(pExisting);
        pCol->m_activeSet.m_pSet = nullptr;
        bool bMerged = pCol->MergeFrom(static_cast<CDACBalanceCollection<DAC_BotPersonality_t, DACBotPersonalityID_t>*>(pNewData));
        DAC_RELOAD_TABLE_LOG_AND_REACTIVATE(bMerged, "BotPersonalities", pCol);
    }
    AssertAt(false, "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\host\\dac\\dac_gamemanager.cpp", 1259);
}
