// src: str "PageManagerDeletingHistoryEvent" (event type client.dll:0x10c9bd4; the event registration stub passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent1@PEAVIUIEvent@panorama@@@panorama@@
// PageManagerDeletingHistoryEvent(event) panel event: CreateEventFromString (client.dll:0x948380).
// One parser per TU (a second caller keeps ParseEventEnd out of line).
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class PageManagerDeletingHistoryEvent {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9bd4

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, panorama::IUIEvent* a0)
    {
        return new panorama::CUIPanelEvent1<panorama::IUIEvent*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// CreateEventFromString of the event.
template panorama::IUIEvent* panorama::CreateEvent1FromString<PageManagerDeletingHistoryEvent, panorama::IUIEvent*>(panorama::IUIPanel*, const char*, const char**);
