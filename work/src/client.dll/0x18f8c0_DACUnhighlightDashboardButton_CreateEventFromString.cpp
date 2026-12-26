// src: str "DACUnhighlightDashboardButton" (event type client.dll:0x10a8e94; the event registration stub passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@PEBD@panorama@@
// DACUnhighlightDashboardButton(string) event: CreateEventFromString (client.dll:0x18f8c0).
// One parser per TU (a second caller keeps ParseEventEnd out of line).
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACUnhighlightDashboardButton {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8e94

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0)
    {
        return new panorama::CUIEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// CreateEventFromString of the event.
template panorama::IUIEvent* panorama::CreateEvent1FromString<DACUnhighlightDashboardButton, const char*>(panorama::IUIPanel*, const char*, const char**);
