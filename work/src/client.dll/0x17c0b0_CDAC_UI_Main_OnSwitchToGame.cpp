// src: RTTI .?AVCDAC_UI_Main@@ (handler registered by the constructor client.dll:0x178ed0 for "DACSwitchToGame");
//      str "CDAC_UI_Main::OnSwitchToGame() (hiding main)\n"
#include "source2/client_dac_input.h"
#include "source2/client_game_rules.h"
#include "source2/client_reward_popup_queue.h"
#include "source2/client_ui_main.h"
#include "source2/panorama/iuiwindow.h"

enum { INPUT_MODE_GAME = 2 }; // guess: name

// client.dll:0x17c0b0
bool CDAC_UI_Main::OnSwitchToGame() {
    if (LoggingSystem_IsChannelEnabled(g_nLogChannelGameRules, LS_WARNING))
        LoggingSystem_Log(g_nLogChannelGameRules, LS_WARNING, "CDAC_UI_Main::OnSwitchToGame() (hiding main)\n");
    m_pPanel->GetParentWindow()->Unk_58(false);
    g_DACInput.SetInputMode(INPUT_MODE_GAME, true);
    RewardPopupQueue().AddLock("ingame");
    g_pDacInputService->UnregisterHandler(reinterpret_cast<IInputHandler*>(&m_Refresh.m_pOtherInterface));
    return true;
}
