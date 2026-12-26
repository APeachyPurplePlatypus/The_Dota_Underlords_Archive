// src: str "UIShowGenericPopup" (event type client.dll:0x10c9c18; the event registration stub client.dll:0x060bb0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent3@PEBDPEBD_N@panorama@@
// UIShowGenericPopup(const char*, const char*, bool) panel event, CreateEventFromString (client.dll:0x948ee0, 580 B).
// One parser per TU (a second caller keeps ParseEventEnd out of line).
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class UIShowGenericPopup {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9c18

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1, bool a2) {
        return new panorama::CUIPanelEvent3<const char*, const char*, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);
    }
};

// CreateEventFromString of the event (client.dll:0x948ee0, 580 B): the header template, instantiated for this event.
template panorama::IUIEvent* panorama::CreatePanelEvent3FromString<UIShowGenericPopup, const char*, const char*, bool>(panorama::IUIPanel*, const char*, const char**);
