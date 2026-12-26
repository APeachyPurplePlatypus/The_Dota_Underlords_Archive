// CDACGameRules, FUN_1c5bd0 (dac_gamerules.cpp)
// src: FUN_1c5bd0 (429 B, 9 chunks); called by the client-command handler of CDACGameRules (server.dll:0x1ca9e9) with
//      the issuing player's slot and a target slot. Both players must be human; the issuer's account id is added once
//      to the target's CDACPlayerState::m_vecAccountIDs (guess: member name).
#include "../../include/source2/server_dac_gamerules_w20.h"

void CDACGameRules::FUN_1c5bd0(PlayerSlot_t unPlayerSlot, PlayerSlot_t unOtherPlayerSlot)
{
    if (unOtherPlayerSlot == unPlayerSlot)
        return;

    CDACPlayerState* pPlayer = GetPlayerState(unPlayerSlot);
    if (!pPlayer || !pPlayer->m_bHumanPlayer)
        return;

    CDACPlayerState* pOtherPlayer = GetPlayerState(unOtherPlayerSlot);
    if (!pOtherPlayer || !pOtherPlayer->m_bHumanPlayer)
        return;

    uint32_t unAccountID = pPlayer->m_unAccountID;
    if (pOtherPlayer->m_vecAccountIDs.Find(unAccountID) == -1)
        pOtherPlayer->m_vecAccountIDs.AddToTail(unAccountID);
}
