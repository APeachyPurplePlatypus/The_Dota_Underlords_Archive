// src: str "DACDismissErrorMessage" (event type client.dll:0x10a8bc4); RTTI .?AV?$CUIEvent1@M@panorama@@
// DACDismissErrorMessage(float) event: the out-of-line event factory (client.dll:0x14aec0, 248 B) that the
// event's CreateEventFromString (client.dll:0x14afc0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACDismissErrorMessage {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8bc4

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, float a0);
};

// client.dll:0x14aec0 (248 B)
panorama::IUIEvent* DACDismissErrorMessage::MakeEvent(panorama::IUIPanelClient* pTarget, float a0)
{
    return new panorama::CUIEvent1<float>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
