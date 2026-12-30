#pragma once
#include "panorama_event_parse.h"

// src: str "DACNotificationUpVoted", event factory client.dll:0x198630
class DACNotificationUpVoted {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8fc0

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0);
};
