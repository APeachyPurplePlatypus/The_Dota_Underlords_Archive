// src: str "DACStartTickupSequence" (event type client.dll:0x10a9370; the event registration stub client.dll:0x01af30 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@HM@panorama@@
// DACStartTickupSequence(int, float) event: the out-of-line event factory (client.dll:0x1eaf90, 247 B) that the event's
// CreateEventFromString (client.dll:0x1eb090) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACStartTickupSequence {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9370

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, float a1); // src: client.dll:0x1eaf90 (out of line)
};

// client.dll:0x1eaf90 (247 B)
panorama::IUIEvent* DACStartTickupSequence::MakeEvent(panorama::IUIPanelClient* pTarget, int a0, float a1)
{
    return new panorama::CUIEvent2<int, float>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
