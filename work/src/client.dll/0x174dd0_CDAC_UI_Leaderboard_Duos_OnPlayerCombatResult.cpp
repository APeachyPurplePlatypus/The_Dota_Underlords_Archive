// src: RTTI .?AVCDAC_UI_Leaderboard_Duos@@ (handler of the event "DACPlayerCombatResult", registered by the constructor
//      client.dll:0x171d40); str "IsDraw", "IsVictory", "IsLoss", "IsFinished"
#define CLIENT_DLL
#include "source2/client_ui_leaderboard_duos.h"
#include "source2/dac_client_player_lookup.h"

// client.dll:0x174dd0 (231 B)
// forms compiled: 2 (the first used CUtlHashMapLarge::FindElement)
bool CDAC_UI_Leaderboard_Duos::OnPlayerCombatResult(PlayerSlot_t playerSlot, const CMsgPlayerCombatResult& result) {
    if (g_DACClientSimulation.m_nGameMode != k_EDACGameMode_Duos)
        return true;

    const CMsgPublicPlayerState* pPlayerState = FindPublicPlayerState(playerSlot);
    const ERoundCombatResult eResult = result.result();
    panorama::CPanel2D* pCombat = GetTeamCombatPanel(pPlayerState->lobby_team(), false, true);
    pCombat->m_pPanel->SetHasClass("IsDraw", eResult == ERoundCombatResult_Draw);
    pCombat->m_pPanel->SetHasClass("IsVictory", eResult == ERoundCombatResult_HomeWin);
    pCombat->m_pPanel->SetHasClass("IsLoss", eResult != ERoundCombatResult_HomeWin);
    pCombat->m_pPanel->SetHasClass("IsFinished", true);
    return true;
}
