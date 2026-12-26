// src: str "DACTutorialSetHUDClassEnabled" (event type client.dll:0x10a8db0; the event registration stub client.dll:0x011200 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent3@PEBDPEBD_N@panorama@@
// DACTutorialSetHUDClassEnabled(const char*, const char*, bool) event, CreateEventFromString (client.dll:0x18ead0, 580 B).
// One parser per TU (a second caller keeps ParseEventEnd out of line).
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACTutorialSetHUDClassEnabled {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8db0

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1, bool a2) {
        return new panorama::CUIEvent3<const char*, const char*, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);
    }
};

// CreateEventFromString of the event (client.dll:0x18ead0, 580 B): the header template, instantiated for this event.
template panorama::IUIEvent* panorama::CreateEvent3FromString<DACTutorialSetHUDClassEnabled, const char*, const char*, bool>(panorama::IUIPanel*, const char*, const char**);
