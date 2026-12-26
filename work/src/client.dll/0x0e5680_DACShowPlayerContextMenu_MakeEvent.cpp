// src: str "DACShowPlayerContextMenu" (event type client.dll:0x10a8b04); RTTI .?AV?$CUIPanelEvent1@_K@panorama@@
// DACShowPlayerContextMenu(uint64_t) panel event: the out-of-line event factory (client.dll:0xe5680, 247 B) that the
// event's CreateEventFromString (client.dll:0x119fa0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowPlayerContextMenu {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8b04

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0);
};

// client.dll:0xe5680 (247 B)
panorama::IUIEvent* DACShowPlayerContextMenu::MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0)
{
    return new panorama::CUIPanelEvent1<uint64_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
