// src: str "CDAC_UI_Hud::UpdatePuzzleUI" (client.dll:0xd2e5a8) with the file name and line of its assert
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/dac_client_player_lookup.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/tier0/dbg.h"
#include "source2/tier1/fmtstr.h"

#define DAC_UI_HUD_CPP "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\dac\\panorama\\dac_ui_hud.cpp"

// guess: name. Copies the constraints of a rule to the given variables; a missing one is 0.
template <typename... Args>
static inline void ReadRuleConstraints(const CMsgGameModeState_Puzzle_ActiveRule& rule, Args&... args) {
    int* pValues[] = {&args...};
    int i = 0;
    for (int* pValue : pValues) {
        *pValue = i < rule.constraints_size() ? rule.constraints(i) : 0;
        ++i;
    }
}

// guess: name
static inline panorama::CPanel2D* FindRequiredChild(panorama::CPanel2D* pPanel, const char* pszID) {
    panorama::IUIPanel* pChild = pPanel->m_pPanel->FindChildInLayoutFileRequired(pszID);
    return pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
}

// client.dll:0x161a80
void CDAC_UI_Hud::UpdatePuzzleUI() {
    if (g_DACClientSimulation.m_nGameMode != k_EDACGameMode_Puzzle)
        return;

    const CMsgGameModeState& msgGameModeState = g_DACClientSimulation.m_GameModeState;
    AssertAt(msgGameModeState.has_details_puzzle(), DAC_UI_HUD_CPP, 4644);

    for (const CMsgGameModeState_Puzzle_ActiveRule& rule : msgGameModeState.details_puzzle().active_rules()) {
        if (rule.rule() == k_EDACPuzzleRule_BoardCostLimit) {
            int nMinimumCost, nMaximumCost; // guess: names
            ReadRuleConstraints(rule, nMinimumCost, nMaximumCost);
            int nCurrentCost = rule.has_current_value() ? rule.current_value() : 0;
            SetDialogVariable("gameStatePuzzleBoardCostMaximum", nMaximumCost);
            SetDialogVariable("gameStateCurrentPuzzleBoardCost", nCurrentCost);
            m_pPanel->SetHasClass("PuzzleBoardCostExceeded", nCurrentCost > nMaximumCost);
        }
    }

    const CMsgPublicPlayerState* pPlayerState = GetLocalPlayerState();
    if (!pPlayerState)
        return;

    panorama::CPanel2D* pBestGoldSpend = FindRequiredChild(this, "StatBestGoldSpend");
    if (pPlayerState->stat_best_victory_net_worth() != 0)
        pBestGoldSpend->m_pPanel->AddClass("IsNonZero");
    panorama::CPanel2D* pBestDuration = FindRequiredChild(this, "StatBestDuration");
    if (pPlayerState->stat_best_victory_duration() != 0)
        pBestDuration->m_pPanel->AddClass("IsNonZero");
    panorama::CPanel2D* pBestUnits = FindRequiredChild(this, "StatBestUnits");
    if (pPlayerState->stat_best_victory_units() != 0)
        pBestUnits->m_pPanel->AddClass("IsNonZero");

    // guess: names
    auto SetBestStats = [this](uint32_t unDuration, uint32_t unNetWorth, uint32_t unSurvival, uint32_t unUnits) {
        SetDialogVariable("stat_best_duration", CFmtStr("%is", unDuration));
        SetDialogVariable("stat_best_net_worth", static_cast<int>(unNetWorth));
        SetDialogVariable("stat_best_survival", CFmtStr("%i%%", unSurvival));
        SetDialogVariable("stat_best_units", static_cast<int>(unUnits));
    };
    auto SetPreviousStats = [this](uint32_t unDuration, uint32_t unNetWorth, uint32_t unSurvival, uint32_t unUnits) {
        SetDialogVariable("stat_prev_duration", CFmtStr("%is", unDuration));
        SetDialogVariable("stat_prev_net_worth", static_cast<int>(unNetWorth));
        SetDialogVariable("stat_prev_survival", CFmtStr("%i%%", unSurvival));
        SetDialogVariable("stat_prev_units", static_cast<int>(unUnits));
    };
    SetBestStats(pPlayerState->stat_best_victory_duration(), pPlayerState->stat_best_victory_net_worth(),
                 pPlayerState->stat_best_victory_remaining_health_percent(), pPlayerState->stat_best_victory_units());
    SetPreviousStats(pPlayerState->stat_prev_victory_duration(), pPlayerState->stat_prev_victory_net_worth(),
                     pPlayerState->stat_prev_victory_remaining_health_percent(), pPlayerState->stat_prev_victory_units());
}
