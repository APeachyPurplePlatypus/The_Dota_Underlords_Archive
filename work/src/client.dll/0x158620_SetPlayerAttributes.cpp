// src: called by client.dll:0x176a10; str "final_place", "health", "player_slot", "rank_tier", "event_tier", "max_units", "lobby_team",
//      "team_slot"
#define CLIENT_DLL
#include "source2/dac_client_player_states.h"
#include "source2/panorama_panel2d.h"
#include "source2/tier1/utlvector_fixedgrowable_compat.h"

// client.dll:0x158620 (520 B). guess: name
void SetPlayerAttributes(const CMsgPublicPlayerState* pPlayerState, panorama::CPanel2D* pPanel) {
    pPanel->m_pPanel->SetAttribute("final_place", pPlayerState->final_place());
    pPanel->m_pPanel->SetAttribute("health", pPlayerState->health());
    pPanel->m_pPanel->SetAttribute("player_slot", pPlayerState->player_slot());
    pPanel->m_pPanel->SetAttribute("rank_tier", pPlayerState->rank_tier());
    pPanel->m_pPanel->SetAttribute("event_tier", pPlayerState->event_tier());
    pPanel->m_pPanel->SetAttribute("max_units", pPlayerState->board_unit_limit());
    pPanel->m_pPanel->SetAttribute("lobby_team", static_cast<int>(pPlayerState->lobby_team()));
    if (g_DACClientSimulation.m_nGameMode != k_EDACGameMode_Duos)
        return;

    int nTeamSlot = 0;
    CUtlVectorFixedGrowableCompat<const CMsgPublicPlayerState*, 32> vecPlayerStates;
    for (const CMsgPublicPlayerState* pOther : g_DACClientSimulation.GetPublicPlayerStates(vecPlayerStates)) {
        if (pOther->player_slot() == pPlayerState->player_slot())
            break;
        if (pOther->lobby_team() == pPlayerState->lobby_team())
            ++nTeamSlot;
    }
    pPanel->m_pPanel->SetAttribute("team_slot", nTeamSlot);
}
