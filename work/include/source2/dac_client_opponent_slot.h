#pragma once
// The player the client fights in this round. The game modes with one opponent keep it in the details of their state.
// src: expanded in client.dll:0x155a90, 0x15ebd0, 0x608ac0 and 0x6c8f00. guess: name; the slot is returned as a byte (0x608bb1)
// The includer adds the generated dac_gamemessages.pb.h to its include path (/I work/protos/gen).
#include "dac_gamemessages.pb.h"
#include "source2/dac_client_simulation.h"

inline uint8_t GetOpponentPlayerSlot() {
    const CMsgGameModeState& state = g_DACClientSimulation.m_GameModeState;
    if (g_DACClientSimulation.m_nGameMode == k_EDACGameMode_Sandbox)
        return state.details_sandbox().opponent_player_slot();
    if (g_DACClientSimulation.m_nGameMode == k_EDACGameMode_Puzzle)
        return state.details_puzzle().opponent_player_slot();
    if (g_DACClientSimulation.m_nGameMode == k_EDACGameMode_Tutorial)
        return state.details_tutorial().opponent_player_slot();
    return g_DACClientSimulation.m_unOpponentPlayerSlot;
}
