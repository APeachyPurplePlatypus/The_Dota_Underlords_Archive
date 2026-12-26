// src: str "DACDebugEventGainLevel" (event type client.dll:0x10a9064; the event registration stub client.dll:0x0165a0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@M@panorama@@
// DACDebugEventGainLevel(float) event, CreateEventFromString (client.dll:0x1b0430, 480 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACDebugEventGainLevel {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9064

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, float a0) {
        return new panorama::CUIEvent1<float>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0x1b0430 (480 B)
panorama::IUIEvent* DACDebugEventGainLevel::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACDebugEventGainLevel, float>(pPanel, pchEvent, ppchEventEnd);
}
