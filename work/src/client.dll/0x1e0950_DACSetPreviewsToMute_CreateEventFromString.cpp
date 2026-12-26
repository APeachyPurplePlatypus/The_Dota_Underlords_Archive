// src: str "DACSetPreviewsToMute" (event type client.dll:0x10a9444; the event registration stub client.dll:0x01a500 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@_N@panorama@@
// DACSetPreviewsToMute(bool) event, CreateEventFromString (client.dll:0x1e0950, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACSetPreviewsToMute {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9444

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0); // src: client.dll:0xcb5a0 (out of line)
};

// client.dll:0x1e0950 (224 B)
panorama::IUIEvent* DACSetPreviewsToMute::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACSetPreviewsToMute, bool>(pPanel, pchEvent, ppchEventEnd);
}
