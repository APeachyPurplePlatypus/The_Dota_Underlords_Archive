// src: RTTI .?AVCDAC_UI_Hud_Tutorial@@; str "Usage:  dac_tutorial_force_state_by_name <statename>\n",
//      "Couldn't find a tutorial state named '%s'\n" (command callback stored by the factory client.dll:0x165870)
#include "include/cdac_ui_hud_tutorial.h"
#include "source2/client_dac_input.h"
#include "source2/dac_game_manager.h"

extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
extern int g_nLogChannelGameRules; // src: client.dll:0x115ac8c (as in client_game_rules.h)

// The shipped severity is 1, which tier1/utlmemory.h names LS_WARNING.
// client.dll:0x165a00
void CDAC_UI_Hud_Tutorial::ForceStateByName(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() < 2) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannelGameRules, LS_WARNING))
            LoggingSystem_Log(g_nLogChannelGameRules, LS_WARNING, "Usage:  dac_tutorial_force_state_by_name <statename>\n");
        return;
    }

    const DACTutorialDef_State* pState = g_pDACGameManager->FindTutorialStateByName(args[1]);
    if (!pState) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannelGameRules, LS_WARNING))
            LoggingSystem_Log(g_nLogChannelGameRules, LS_WARNING, "Couldn't find a tutorial state named '%s'\n", args[1]);
        return;
    }

    m_pCurrentState = nullptr;
    g_DACInput.RequestTutorialState(pState);
}
