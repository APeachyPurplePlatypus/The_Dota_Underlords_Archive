// src: str "DACSelectPuzzleUnit" (event type client.dll:0x10a930c; the event registration stub client.dll:0x019f10 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACSelectPuzzleUnit(int) event, CreateEventFromString (client.dll:0x1dbd10, 472 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACSelectPuzzleUnit {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a930c

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0) {
        return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0x1dbd10 (472 B)
panorama::IUIEvent* DACSelectPuzzleUnit::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACSelectPuzzleUnit, int>(pPanel, pchEvent, ppchEventEnd);
}
