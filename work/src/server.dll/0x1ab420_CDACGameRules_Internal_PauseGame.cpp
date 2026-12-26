// src: mac552 __PRETTY_FUNCTION__ "void CDACGameRules::Internal_PauseGame()"; str "CDACGameRules::Internal_PauseGame",
//      "!m_bPaused", "m_eGameState == EGameState_Playing"; ConVar "dac_autorun_bot_game" (server.dll:0x1273e40).
// server.dll:0x1ab420 (247 B, 3 chunks). Area game.
#include "../../include/source2/server_dac_gamerules_w20.h"

extern ConVar dac_autorun_bot_game; // src: server.dll:0x1273e40 "Set to 1 to continuously run fast all-bot games."

enum EGameState { EGameState_Playing = 1 }; // src: assert text; value from the compare at server.dll:0x1ab477

// Freezes the state timer: the time left in the current state is kept until the game is resumed.
void CDACGameRules::Internal_PauseGame()
{
    DAC_GM_ASSERT(!m_bPaused, "CDACGameRules::Internal_PauseGame");
    if (m_bPaused)
        return;
    if (dac_autorun_bot_game.GetInt())
        return;
    DAC_GM_ASSERT(m_eGameState == EGameState_Playing, "CDACGameRules::Internal_PauseGame");
    if (m_eGameState != EGameState_Playing)
        return;

    float flCurTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
    m_flPausedTimeRemaining = m_flStateEndTime - flCurTime;
    m_flStateEndTime = 0.0f;
    m_bPaused = true;
}
