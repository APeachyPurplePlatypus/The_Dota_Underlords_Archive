// src: str "#DAC_Popup_QuitPuzzle_Header", "#DAC_Popup_QuitStreetfight_Header", "ingame"
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_ui_main.h"
#include "source2/client_ui_message_popup.h"
#include "source2/client_dac_network_client.h"
#include "source2/client_reward_popup_queue.h"
#include "source2/panorama_event.h"

CDACNetwork_Client* DACNetworkClient(); // src: client.dll:0x6be050

class DACLeaveLobby {
public:
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget); // src: client.dll:0x148700
};
class DACSwitchToDashboard {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8f88

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {
        return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};
const float k_flSwitchToDashboardDelay = 0.1f; // guess: name
const int k_nDisconnectByUser = 0x3e9;         // guess: name

// guess: name and member; the captures of the job that asks the player before a puzzle or street fight is left
struct QuitPuzzlePrompt_t {
    bool m_bPuzzle;
    void operator()() const;
};

// client.dll:0x15d910
void QuitPuzzlePrompt_t::operator()() const {
    if (BYldPromptYesNo(GetActivePopupManager(), m_bPuzzle ? "#DAC_Popup_QuitPuzzle_Header" : "#DAC_Popup_QuitStreetfight_Header",
                        m_bPuzzle ? "#DAC_Popup_QuitPuzzle_Body" : "#DAC_Popup_QuitStreetfight_Body")) {
        RewardPopupQueue().RemoveLock("ingame");
        panorama::UIEngine()->DispatchEvent(DACLeaveLobby::MakeEvent(g_pDACUIMain));
        panorama::UIEngine()->DispatchEventAsync(k_flSwitchToDashboardDelay, DACSwitchToDashboard::MakeEvent(nullptr));
    }
}
