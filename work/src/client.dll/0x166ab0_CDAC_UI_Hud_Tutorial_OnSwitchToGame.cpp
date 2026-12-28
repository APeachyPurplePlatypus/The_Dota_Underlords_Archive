// src: RTTI .?AVCDAC_UI_Hud_Tutorial@@, str "DACSwitchToGame" (0x10a8f84 at 0x165db8), "Loaded".
// src: guess - handler name. The callback at 0x430520 assigns dac_gcmessages_common.proto
// descriptors. Enum slot 7 (0x1138598) names the game mode at 0x115a360.
#include "dac_gcmessages_common.pb.cc"
#include "include/cdac_ui_hud_tutorial.h"
#include "source2/dac_client_simulation.h"

bool CDAC_UI_Hud_Tutorial::OnSwitchToGame()
{
    const auto mode = static_cast<EDACGameMode>(g_DACClientSimulation.m_nGameMode);
    constexpr const char* loadedTrigger = "Loaded";
    OnTutorialTrigger(loadedTrigger, EDACGameMode_Name(mode).c_str());
    return true;
}
