#pragma once
#include "../../../include/source2/panorama_event_parse.h"

// src: str "DACCarouselMoveLeft"
class DACCarouselMoveLeft {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8544

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int nSteps); // src: client.dll:0x92250 (out of line)
};

// src: str "DACCarouselMoveRight"
class DACCarouselMoveRight {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8548

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int nSteps); // src: client.dll:0x92470 (out of line)
};
