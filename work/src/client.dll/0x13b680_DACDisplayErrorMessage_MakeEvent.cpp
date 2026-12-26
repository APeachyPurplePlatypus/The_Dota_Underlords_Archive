// src: str "DACDisplayErrorMessage" (event type client.dll:0x10a8d94); RTTI .?AV?$CUIEvent1@PEBD@panorama@@
// DACDisplayErrorMessage(const char*) event: the out-of-line event factory (client.dll:0x13b680, 267 B) that the
// event's CreateEventFromString (client.dll:0x13b790) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACDisplayErrorMessage {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8d94

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0);
};

// client.dll:0x13b680 (267 B)
panorama::IUIEvent* DACDisplayErrorMessage::MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0)
{
    return new panorama::CUIEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
