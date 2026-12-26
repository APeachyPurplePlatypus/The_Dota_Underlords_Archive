// src: str "DACSendPlayerCustomChatLine" (event type client.dll:0x10a8bac; the event registration stub client.dll:0x00d060 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@PEBD@panorama@@
// DACSendPlayerCustomChatLine(const char*) event, CreateEventFromString (client.dll:0x130be0, 240 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACSendPlayerCustomChatLine {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8bac

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0); // src: client.dll:0x130ad0 (out of line)
};

// client.dll:0x130be0 (240 B)
panorama::IUIEvent* DACSendPlayerCustomChatLine::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACSendPlayerCustomChatLine, const char*>(pPanel, pchEvent, ppchEventEnd);
}
