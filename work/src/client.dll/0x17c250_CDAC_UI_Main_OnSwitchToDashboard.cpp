// src: RTTI .?AVCDAC_UI_Main@@ (handler registered by the constructor client.dll:0x178ed0 for "DACSwitchToDashboard");
//      str "CDAC_UI_Main::OnSwitchToDashboard() (showing main)\n"
#include "include/p10_dac_party_manager.h"
#include "source2/client_account_sync_storage.h"
#include "source2/client_dac_input.h"
#include "source2/client_game_rules.h"
#include "source2/client_panorama_friends_session_event_parsers.h"
#include "source2/client_panorama_popup_heropedia_event_parsers.h"
#include "source2/client_reward_popup_queue.h"
#include "source2/client_ui_main.h"
#include "source2/dac_client_simulation.h"
#include "source2/panorama/iuiwindow.h"

// guess: every enumerator name
enum { INPUT_MODE_DASHBOARD = 1 };
enum { INPUT_PRIORITY_MAIN = 1400 };
enum { PARTY_RESTART_NEW_GAME = 1 };
enum { DASHBOARD_NEXT_WEEKLY_CHALLENGE = 3 };

static const float DASHBOARD_EVENT_DELAY = 1.0f; // guess: name

// client.dll:0x17c250
bool CDAC_UI_Main::OnSwitchToDashboard() {
    if (LoggingSystem_IsChannelEnabled(g_nLogChannelGameRules, LS_WARNING))
        LoggingSystem_Log(g_nLogChannelGameRules, LS_WARNING, "CDAC_UI_Main::OnSwitchToDashboard() (showing main)\n");
    m_pPanel->GetParentWindow()->Unk_58(true);
    g_DACInput.SetInputMode(INPUT_MODE_DASHBOARD, true);
    if (g_AccountSyncStorage.GetBit(g_unAccountSyncIntroFlags, ACCOUNT_SYNC_INTRO_CLOSED))
        RewardPopupQueue().RemoveLock("init");
    UpdateHudModeDropdown(m_Refresh.m_pHudModeDropdown);
    if (GetDACPartyManager()->m_eRestartState == PARTY_RESTART_NEW_GAME) {
        panorama::UIEngine()->DispatchEventAsync(DASHBOARD_EVENT_DELAY, CreateUIEvent_DACRestartNewGame(this));
    } else if (g_DACClientSimulation.m_nUnk77c == DASHBOARD_NEXT_WEEKLY_CHALLENGE) {
        panorama::UIEngine()->DispatchEventAsync(DASHBOARD_EVENT_DELAY, CreateUIEvent_DACShowWeeklyChallengePopup(GetParentClient()));
        g_DACClientSimulation.m_nUnk77c = 0;
    }
    g_pDacInputService->RegisterHandler("DAC_UI_Main", INPUT_PRIORITY_MAIN, reinterpret_cast<IInputHandler*>(&m_Refresh.m_pOtherInterface));
    return true;
}
