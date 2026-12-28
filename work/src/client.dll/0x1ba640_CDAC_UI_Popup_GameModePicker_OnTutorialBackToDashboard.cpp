// src: event "DACTutorialBackToDashboard" registered by the expanded constructor (client.dll:0x1c4805); str "ingame"
#define PANORAMA_GAME_INLINE_NEW
#include "dac_gcmessages_client.pb.h"
#include "include/client_dac_ui_popups_simple.h"
#include "source2/panorama_event.h"
#include "source2/client_device_info.h"
#include "source2/client_reward_popup_queue.h"

class DACSwitchToDashboard {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8f88
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {
        return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// src: str "CDAC_UI_AchievementPanel::ClaimTutorialBanner" (client.dll:0x1ba810)
class CDAC_UI_AchievementPanel : public panorama::CPanel2D {
public:
    static void ClaimTutorialBanner(); // src: client.dll:0x1ba810
};

// client.dll:0x1ba640
bool CDAC_UI_Popup_GameModePicker::OnTutorialBackToDashboard() {
    CDACClientDeviceInfo& device = ClientDeviceInfo();
    if (device.m_bLoaded && !(device.m_Info.flags() & CMsgWebAPIClientDeviceInfo_EFlags_k_eFlags_FinishedTutorial)) {
        device.m_Info.set_flags(device.m_Info.flags() | CMsgWebAPIClientDeviceInfo_EFlags_k_eFlags_FinishedTutorial);
        device.Save();
        device.Send();
    }
    CDAC_UI_AchievementPanel::ClaimTutorialBanner();
    panorama::UIEngine()->DispatchEvent(DACSwitchToDashboard::MakeEvent(nullptr));
    RewardPopupQueue().RemoveLock("ingame");
    return true;
}
