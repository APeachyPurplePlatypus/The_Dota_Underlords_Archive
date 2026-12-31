#pragma once

#include "panorama_event.h"

// src: str "SetPopupBackgroundBlur", registered by client.dll:0x060960.
class SetPopupBackgroundBlur {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9c00
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool bBlur); // src: client.dll:0x93edc0
};
