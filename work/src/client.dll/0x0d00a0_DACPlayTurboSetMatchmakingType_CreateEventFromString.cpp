// src: str "DACPlayTurboSetMatchmakingType" (event type client.dll:0x10a8764; the event registration stub client.dll:0x007430 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACPlayTurboSetMatchmakingType(int) event, CreateEventFromString (client.dll:0xd00a0, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPlayTurboSetMatchmakingType {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8764

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0xcffa0 (out of line)
};

// client.dll:0xd00a0 (224 B)
panorama::IUIEvent* DACPlayTurboSetMatchmakingType::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACPlayTurboSetMatchmakingType, int>(pPanel, pchEvent, ppchEventEnd);
}
