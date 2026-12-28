#pragma once
// The player whose units a unit fights for in the running combat.
// src: expanded in server.dll:0x2bfec0, 0x2f2eb0 and 0x33d0a0; CMsgRoundCombat player_player_slot and the oneof opponent
#include "../../../include/source2/server_dac_gamerules_w20.h"
#include "dac_gamemessages.pb.h"

static const int k_nPlayerTeam = 2;   // guess: name; the units of the combat's own player are on team 2
static const int k_nOpponentTeam = 3; // guess: name

// guess: name. A neutral wave has no player.
inline CDACPlayerState* GetPlayerStateOfUnit(const CDAC_NPC* pUnit)
{
    CMsgRoundCombat* pCombat = g_pDACGameRules->m_pRoundCombat;
    if (!pCombat || !pUnit)
        return nullptr;

    PlayerSlot_t unSlot;
    if (pUnit->m_iTeamNum == k_nPlayerTeam)
        unSlot.m_Data = static_cast<uint8_t>(pCombat->player_player_slot());
    else if (pUnit->m_iTeamNum == k_nOpponentTeam && pCombat->opponent_case() != CMsgRoundCombat::kOpponentNeutralWave)
        unSlot.m_Data = static_cast<uint8_t>(pCombat->opponent_player_slot());
    else
        return nullptr;
    if (!unSlot.m_Data)
        return nullptr;
    return g_pDACGameRules->GetPlayerState(unSlot);
}
