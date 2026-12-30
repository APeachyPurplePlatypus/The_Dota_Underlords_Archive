// src: str "SeasonProgressPage", "rounds_won", "HasGlobalItems" (client.dll:0x1d5990)
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/client_ui_postgame_stats_overview.h"
#include "source2/client_net_stats.h"
#include "source2/dac_client_simulation.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/tier1/fmtstr.h"
#include "include/p9_dac_ui_inventoryitem.h"

static void SetRoundTotals(panorama::CPanel2D& panel, const CMsgIndividualPostMatchStats& stats) {
    constexpr int roundWon = 1;
    constexpr int roundLost = 2;
    int wins = 0;
    int losses = 0;
    int goldEarned = 0;
    int unitDamage = 0;
    int playerDamage = 0;
    for (int i = 0; i < stats.rounds_size(); ++i) {
        const auto& round = stats.rounds(i);
        if (round.victory() == roundWon)
            ++wins;
        else if (round.victory() == roundLost)
            ++losses;
        goldEarned += round.gold_earned();
        unitDamage += round.damage_dealt_to_units();
        playerDamage += round.damage_dealt_to_player();
    }
    panel.SetDialogVariable("rounds_won", wins);
    panel.SetDialogVariable("rounds_lost", losses);
    panel.SetDialogVariable("gold_earned", goldEarned);
    panel.SetDialogVariable("damage_dealt", unitDamage);
    panel.SetDialogVariable("damage_dealt_players", playerDamage);
}

static void SetMatchResult(panorama::CPanel2D& panel, const CMsgIndividualPostMatchStats& stats) {
    panel.SetDialogVariableLocString("finalPlaceStr", CFmtStr("DAC_Place_%d", stats.position()));
    panel.SetDialogVariableLocString("result_quote", CFmtStr("DAC_EndGame_%d", stats.position()));
    panel.SetDialogVariable("place_value", static_cast<int>(stats.position()));
    panel.SetDialogVariableLocString("game_mode", CFmtStr("DAC_MatchTypeName%d", stats.game_mode()));

    panorama::CPanoramaSymbol hasBots;
    hasBots.m_nId = stats.has_bot_difficulty();
    panel.m_pPanel->SwitchClass("HasBots", hasBots);
    if (stats.has_bot_difficulty())
        panel.SetDialogVariableLocString("bot_difficulty", CFmtStr("#DAC_BotDifficultyName%d", stats.bot_difficulty()));

    const bool isRanked = stats.match_mode() == k_EDACMatchMode_Ranked;
    panel.SwitchClass("WasRanked", isRanked ? "RankedMatch" : "CasualMatch");
    panel.SetDialogVariableLocString("rank_mode", isRanked ? "DAC_MatchTypeNameRanked" : "DAC_MatchTypeName0");
}

static void ShowGlobalItems(CDAC_UI_PostGame_Stats_Overview& overview) {
    auto* items = overview.m_pGlobalItems;
    items->m_pPanel->RemoveAndDeleteChildren();
    if (overview.m_Stats.rounds_size() < 1)
        return;

    const auto round = overview.m_Stats.rounds(overview.m_Stats.rounds_size() - 1);
    for (int i = 0; i < round.items_size(); ++i) {
        const auto& slot = round.items(i);
        const auto* definition = g_pDACGameManager->FindItemDefinition(slot.item_id());
        if (!definition || (definition->m_eType != EDACItemType_Global && definition->m_eType != EDACItemType_Placeable))
            continue;

        constexpr int noPlayer = -1;
        auto* item = ::new CDAC_UI_InventoryItem(overview.m_pGlobalItems, nullptr);
        item->SetItem(slot.item_id(), false, noPlayer);
    }
    const bool hasGlobalItems = overview.m_pGlobalItems->GetChildCount() > 0;
    overview.m_pPanel->SetHasClass("HasGlobalItems", hasGlobalItems);
}

int CDAC_UI_PostGame_Stats_Overview::UpdateStats() {
    m_Stats = g_DACClientSimulation.m_IndividualPostMatchStats;
    SwitchClass("Page", "SeasonProgressPage");
    AddClass("HideProgressInfo");
    SetRoundTotals(*this, m_Stats);
    SetMatchResult(*this, m_Stats);
    UpdateHeroes();
    UpdateSynergies();
    ShowGlobalItems(*this);
    UpdateTalents();
    const auto* net = GetDACClientNetStats();
    m_pPanel->SetHasClass("ConnectedToGame", net->m_nConnectionState == k_nConnectionStateInGame);
    m_pPanel->ApplyStyles(true);
    constexpr int statsUpdated = 2;
    return statsUpdated;
}
