// src: str "DACTutorialFireTrigger" (event type client.dll:0x10a8dc0; the event registration stub client.dll:0x0113b0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@PEBDPEBD@panorama@@
// DACTutorialFireTrigger(const char*, const char*) event, CreateEventFromString (client.dll:0x18e6c0, 500 B).
// One parser per TU (a second caller keeps ParseEventEnd out of line).

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACTutorialFireTrigger {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8dc0

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1) {
        return new panorama::CUIEvent2<const char*, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (client.dll:0x18e6c0, 500 B): the header template, instantiated for this event.
template panorama::IUIEvent* panorama::CreateEvent2FromString<DACTutorialFireTrigger, const char*, const char*>(panorama::IUIPanel*, const char*, const char**);
