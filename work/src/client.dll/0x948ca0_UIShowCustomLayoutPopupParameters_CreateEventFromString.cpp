// src: str "UIShowCustomLayoutPopupParameters" (event type client.dll:0x10c9c10; the event registration stub passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent3@PEBDPEBDPEBD@panorama@@
// UIShowCustomLayoutPopupParameters(string, string, string) panel event: CreateEventFromString (client.dll:0x948ca0).
// One parser per TU (a second caller keeps ParseEventEnd out of line).
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class UIShowCustomLayoutPopupParameters {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9c10

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1, const char* a2)
    {
        return new panorama::CUIPanelEvent3<const char*, const char*, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);
    }
};

// CreateEventFromString of the event.
template panorama::IUIEvent* panorama::CreatePanelEvent3FromString<UIShowCustomLayoutPopupParameters, const char*, const char*, const char*>(panorama::IUIPanel*, const char*, const char**);
