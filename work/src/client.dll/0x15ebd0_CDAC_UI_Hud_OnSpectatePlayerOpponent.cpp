// src: event "DACSpectatePlayerOpponent" (0x10a8d04), registered by the constructor of CDAC_UI_Hud (client.dll:0x150720): from the own
//      board to the opponent's, from any other board back to the own one
#define CLIENT_DLL
#include "source2/dac_client_opponent_slot.h"
#include "source2/dac_client_player_states.h"
#include "source2/client_panorama_social_hud_handlers.h"

extern PlayerSlot_t g_LocalPlayerSlot; // src: client.dll:0x115a7d9

// client.dll:0x15ebd0 (450 B)
// forms compiled: 3 (two match: the helper returning a PlayerSlot_t or a byte; the byte also gives 0x608ac0)
bool CDAC_UI_Hud::OnSpectatePlayerOpponent() {
    switch (g_DACClientSimulation.m_nGameMode) {
    case k_EDACGameMode_Sandbox:
    case k_EDACGameMode_Puzzle:
    case k_EDACGameMode_Tutorial:
        return true;
    }

    if (!(g_DACClientSimulation.GetLocalPlayerSlot() == g_LocalPlayerSlot)) {
        SpectatePlayer(g_DACClientSimulation.GetLocalPlayerSlot());
        return true;
    }

    PlayerSlot_t opponentSlot;
    opponentSlot.m_nSlot = GetOpponentPlayerSlot();
    if (opponentSlot.m_nSlot != 0)
        SpectatePlayer(opponentSlot);
    return true;
}
