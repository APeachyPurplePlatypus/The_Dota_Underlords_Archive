// src: str "DACPostGameScoreboardChangedPage" (event type client.dll:0x10a8804; the event registration stub client.dll:0x008a10 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@_N_N@panorama@@
// DACPostGameScoreboardChangedPage(bool, bool) event, CreateEventFromString (client.dll:0xe9a50, 488 B).
// One parser per TU (a second caller keeps ParseEventEnd out of line).

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPostGameScoreboardChangedPage {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8804

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0, bool a1) {
        return new panorama::CUIEvent2<bool, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (client.dll:0xe9a50, 488 B): the header template, instantiated for this event.
template panorama::IUIEvent* panorama::CreateEvent2FromString<DACPostGameScoreboardChangedPage, bool, bool>(panorama::IUIPanel*, const char*, const char**);
