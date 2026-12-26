// src: RTTI .?AVCDAC_UI_Popup_Map_Challenge@@ (handler registered by the constructor client.dll:0x1c5e40)
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_ui_popup_map_challenge.h"
#include "source2/panorama_event5.h"

// guess: value name (a game started from the city crawl map)
enum EDACLastGameLaunchOrigin : int32_t {
    k_EDACLastGameLaunchOrigin_Challenge = 2,
};

class DACLaunchStreetfight {
public:
    typedef panorama::CUIEvent5<DACStreetfightID_t, UnderlordID_t, uint32_t, bool, EDACLastGameLaunchOrigin> Event_t;
    static CUIEventType s_EventType; // src: client.dll:0x10a8f98
    // guess: names of the last three parameters
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, DACStreetfightID_t nStreetfightID,
                                         UnderlordID_t nUnderlordID, uint32_t nBuildIndex, bool bRestart,
                                         EDACLastGameLaunchOrigin eOrigin) {
        return new Event_t(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nStreetfightID, nUnderlordID, nBuildIndex,
                           bRestart, eOrigin);
    }
};

// client.dll:0x1c8740
bool CDAC_UI_Popup_Map_Challenge::OnLaunchSelectedStreetfight() {
    if (m_nStreetfightID.m_Value != 0)
        panorama::UIEngine()->DispatchEvent(DACLaunchStreetfight::MakeEvent(nullptr, m_nStreetfightID, m_nUnderlordID, 0, false,
                                                                            k_EDACLastGameLaunchOrigin_Challenge));
    return true;
}
