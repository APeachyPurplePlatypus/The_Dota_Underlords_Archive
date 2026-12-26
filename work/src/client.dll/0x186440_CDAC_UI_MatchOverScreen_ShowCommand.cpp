// src: RTTI .?AVCDAC_UI_MatchOverScreen@@; str "Usage:  dac_show_match_over_screen <place>\n" (command callback stored by the factory
//      client.dll:0x186220)
#include "source2/client_dac_ui_match_over_screen.h"
#include "source2/client_command_args.h"
#include "source2/panorama_event.h"

extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
extern "C" __declspec(dllimport) int V_atoi(const char* pszValue); // src: imp:tier0.dll!V_atoi
extern int g_nLogChannelGameRules; // src: client.dll:0x115ac8c (as in client_game_rules.h)

extern panorama::IUIEvent* CreateUIEvent_DACHideMatchOverScreen(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14a3d0

// guess: class shape as in 0x14a580_DACShowMatchOverScreen_MakeEvent.cpp
class DACShowMatchOverScreen {
public:
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int nPlace); // src: client.dll:0x14a580
};

// client.dll:0x186440
void CDAC_UI_MatchOverScreen::ShowCommand(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() < 2) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannelGameRules, LS_WARNING))
            LoggingSystem_Log(g_nLogChannelGameRules, LS_WARNING, "Usage:  dac_show_match_over_screen <place>\n");
        return;
    }

    const int nPlace = V_atoi(args[1]);
    panorama::UIEngine()->DispatchEventAsync(0.0f, CreateUIEvent_DACHideMatchOverScreen(this));
    panorama::UIEngine()->DispatchEventAsync(0.1f, DACShowMatchOverScreen::MakeEvent(this, nPlace));
}
