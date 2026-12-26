// CDAC_GM_Sandbox::ResetPlayers (slot 39 of CDACGameMode; guess: name)
// src: RTTI CDAC_GM_Sandbox (server.dll vtable slot 39). Resets the sandbox's human player and its enemy player through
//      the game mode's ResetPlayer (slot 38); each player state is fetched for modification first.
#include "../../include/source2/server_gamemodes.h"
#include "../../include/source2/server_dac_gamerules_w20.h"

// server.dll:0x217900 (172 B)
void CDAC_GM_Sandbox::ResetPlayers()
{
    ResetPlayer(g_pDACGameRules->GetPlayerStateForModify(PlayerSlot_t{ m_unHumanPlayerSlot }));
    ResetPlayer(g_pDACGameRules->GetPlayerStateForModify(PlayerSlot_t{ m_unEnemyPlayerSlot }));
}
