// src: str "DACPlayDuosSetGCBotDifficulty" (event type client.dll:0x10a879c; the event registration stub client.dll:0x007a50 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACPlayDuosSetGCBotDifficulty(int) event, CreateEventFromString (client.dll:0xd18a0, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPlayDuosSetGCBotDifficulty {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a879c

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0xd17a0 (out of line)
};

// client.dll:0xd18a0 (224 B)
panorama::IUIEvent* DACPlayDuosSetGCBotDifficulty::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACPlayDuosSetGCBotDifficulty, int>(pPanel, pchEvent, ppchEventEnd);
}
