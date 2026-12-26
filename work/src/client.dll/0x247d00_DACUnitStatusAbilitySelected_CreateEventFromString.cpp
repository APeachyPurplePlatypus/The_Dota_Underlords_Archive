// src: str "DACUnitStatusAbilitySelected" (event type client.dll:0x10a9664; the event registration stub client.dll:0x01f6e0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@_NH@panorama@@
// DACUnitStatusAbilitySelected(bool, int) event, CreateEventFromString (client.dll:0x247d00, 488 B).
// One parser per TU (a second caller keeps ParseEventEnd out of line).

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACUnitStatusAbilitySelected {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9664

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0, int a1) {
        return new panorama::CUIEvent2<bool, int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (client.dll:0x247d00, 488 B): the header template, instantiated for this event.
template panorama::IUIEvent* panorama::CreateEvent2FromString<DACUnitStatusAbilitySelected, bool, int>(panorama::IUIPanel*, const char*, const char**);
