// src: RTTI .?AVCDAC_UI_Hud@@ (handler of the event "DACTogglePauseGame", registered by its constructor client.dll:0x14e700)
#define CLIENT_DLL
#include "source2/client_dac_input.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/dac_client_player_states.h"

// client.dll:0x15b420 (64 B)
bool CDAC_UI_Hud::OnTogglePauseGame() {
    // The time is part of the match state only while the game is paused.
    if (g_DACClientSimulation.m_pMatchState && g_DACClientSimulation.m_pMatchState->has_paused_state_time_remaining())
        g_DACInput.ResumeGame();
    else
        g_DACInput.PauseGame();
    return true;
}
