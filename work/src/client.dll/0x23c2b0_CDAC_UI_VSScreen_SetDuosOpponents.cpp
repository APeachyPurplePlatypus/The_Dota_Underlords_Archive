#define CLIENT_DLL
#include "source2/dac_client_player_lookup.h"
#include "source2/client_ui_panel_layouts.h"
#include "source2/client_ui_vs_screen.h"
#include "source2/tier1/fmtstr.h"
#include "source2/tier1/utlvector_fixedgrowable_compat.h"

extern PlayerSlot_t g_LocalPlayerSlot; // src: client.dll:0x115a7d9
// src: guess - client.dll:0x1582e0 uses "#dac_team_name_%d" and "CustomTeamName".
void SetTeamName(panorama::CLabel* label, EDACLobbyTeam team);

static const CMsgPublicPlayerState* FindTeammate(
    const CUtlVector<const CMsgPublicPlayerState*>& players, const CMsgPublicPlayerState& player)
{
    for (const auto* other : players) {
        if (other->lobby_team() == player.lobby_team() && other->player_slot() != player.player_slot())
            return other;
    }
    return nullptr;
}

// src: guess - client.dll:0x23c2b0 populates both teams for "DuosOpponent".
void CDAC_UI_VSScreen::SetDuosOpponents()
{
    constexpr int kPlayerCapacity = 32;
    constexpr uint8_t kFirstPlayerSlot = 1;
    PlayerSlot_t selected = g_LocalPlayerSlot;
    if (!selected.m_nSlot) {
        selected = GetLocalPlayerSlot();
        if (!selected.m_nSlot)
            selected.m_nSlot = kFirstPlayerSlot;
    }

    const auto* home = FindPublicPlayerState(selected);
    if (!home || home->health() <= 0)
        return;

    m_nPlayerSlot.m_nSlot = static_cast<uint8_t>(home->player_slot());
    SetDialogVariableInt("home_combatant0_player_slot", m_nPlayerSlot.m_nSlot);
    auto* homeProfile = static_cast<CDAC_UI_MiniProfile*>(FindChildInLayoutFile("HomeCombatantProfile0"));
    const PlayerSlot_t homePlayerSlot = m_nPlayerSlot;
    homeProfile->SwitchClass("neutral_round", "");
    if (const auto* player = FindPublicPlayerState(homePlayerSlot))
        homeProfile->UpdatePlayerState(*player);
    auto* homeName = static_cast<panorama::CLabel*>(FindChildInLayoutFile("HomeTeamName"));
    SetTeamName(homeName, home->lobby_team());
    homeName->GetParentClient()->SwitchClass("TeamName", CFmtStr("TeamName%d", home->lobby_team() + 1));
    SetDialogVariableInt("home_health", home->health());

    PlayerSlot_t opponent;
    opponent.m_nSlot = static_cast<uint8_t>(home->opponent_player_slot());
    m_nOpponentSlot = opponent;
    SetDialogVariableInt("away_combatant0_player_slot", home->opponent_player_slot());
    auto* awayProfile = static_cast<CDAC_UI_MiniProfile*>(FindChildInLayoutFile("AwayCombatantProfile0"));
    awayProfile->SwitchClass("neutral_round", "");
    if (const auto* player = FindPublicPlayerState(opponent))
        awayProfile->UpdatePlayerState(*player);

    const auto* away = FindPublicPlayerState(opponent);
    if (!away || away->health() <= 0)
        return;

    auto* awayName = static_cast<panorama::CLabel*>(FindChildInLayoutFile("AwayTeamName"));
    SetTeamName(awayName, away->lobby_team());
    awayName->GetParentClient()->SwitchClass("TeamName", CFmtStr("TeamName%d", away->lobby_team() + 1));
    SetDialogVariableInt("away_health", away->health());

    const CMsgPublicPlayerState* homePartner;
    {
        CUtlVectorFixedGrowableCompat<const CMsgPublicPlayerState*, kPlayerCapacity> players;
        g_DACClientSimulation.GetPublicPlayerStates(players);
        homePartner = FindTeammate(players, *home);
        if (!homePartner)
            return;
    }
    if (homePartner->health() <= 0)
        return;

    SetDialogVariableInt("home_combatant1_player_slot", homePartner->player_slot());
    auto* homePartnerProfile = static_cast<CDAC_UI_MiniProfile*>(FindChildInLayoutFile("HomeCombatantProfile1"));
    PlayerSlot_t homeSlot;
    homeSlot.m_nSlot = static_cast<uint8_t>(homePartner->player_slot());
    homePartnerProfile->SwitchClass("neutral_round", "");
    const int homeIndex = g_mapDACPublicPlayerStates.Find(PlayerSlot_t(homeSlot));
    if (homeIndex != g_mapDACPublicPlayerStates.InvalidIndex()) {
        if (const auto* player = g_mapDACPublicPlayerStates[homeIndex])
            homePartnerProfile->UpdatePlayerState(*player);
    }

    const CMsgPublicPlayerState* awayPartner;
    {
        CUtlVectorFixedGrowableCompat<const CMsgPublicPlayerState*, kPlayerCapacity> players;
        g_DACClientSimulation.GetPublicPlayerStates(players);
        awayPartner = FindTeammate(players, *away);
        if (!awayPartner)
            return;
    }
    if (awayPartner->health() <= 0)
        return;

    SetDialogVariableInt("away_combatant1_player_slot", awayPartner->player_slot());
    auto* awayPartnerProfile = static_cast<CDAC_UI_MiniProfile*>(FindChildInLayoutFile("AwayCombatantProfile1"));
    PlayerSlot_t awaySlot;
    awaySlot.m_nSlot = static_cast<uint8_t>(awayPartner->player_slot());
    awayPartnerProfile->SwitchClass("neutral_round", "");
    const int awayIndex = g_mapDACPublicPlayerStates.Find(PlayerSlot_t(awaySlot));
    if (awayIndex != g_mapDACPublicPlayerStates.InvalidIndex()) {
        if (const auto* player = g_mapDACPublicPlayerStates[awayIndex])
            awayPartnerProfile->UpdatePlayerState(*player);
    }
}
