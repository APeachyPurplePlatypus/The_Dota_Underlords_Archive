// src: str "DACStartTickupSequence" (event type client.dll:0x10a9370; the event registration at client.dll:0x1af79 passes this parser);
//      RTTI .?AV?$CUIEvent2@HM@panorama@@ (built by MakeEvent)
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACStartTickupSequence {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, float a1); // src: client.dll:0x1eaf90
};

// client.dll:0x1eb090 (264 B)
panorama::IUIEvent* DACStartTickupSequence::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent2FromString<DACStartTickupSequence, int, float>(pPanel, pchEvent, ppchEventEnd);
}
