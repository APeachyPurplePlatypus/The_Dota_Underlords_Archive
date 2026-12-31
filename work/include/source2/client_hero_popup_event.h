#pragma once

#include "panorama_event.h"
#include "panorama/panel2d.h"

class DACShowHeroPopup {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a91c4

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int unitID) {
        return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, unitID);
    }
};
