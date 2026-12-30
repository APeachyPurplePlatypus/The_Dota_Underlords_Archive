#pragma once

#include "panorama_event.h"

// src: str "UIPopupManagerVisibilityChanged", registered by client.dll:0x060b50.
class UIPopupManagerVisibilityChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9c14
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool bVisible); // src: client.dll:0x93f000
};
