// src: str "ContextMenuEventDirect" (client.dll:0x06f730 registers the event type 0x104ce64 with this parser);
//      RTTI .?AV?$CUIPanelEvent1@PEAVIUIEvent@panorama@@@panorama@@
// panorama.lib: ContextMenuEventDirect(event) panel event, CreateEventFromString (client.dll:0xb64f80).
// The registered parser is a function of the event class that forwards to the header template: the cursor
// parameter is then a by-value copy (`mov [rsp+0x48],rdx` after the prologue, failure return duplicated), the
// shape of every panorama.lib one-argument parser; the explicit template instantiation the game-range parsers use
// is 8 bytes longer here. One parser per TU (a second caller keeps ParseEventEnd out of line).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class ContextMenuEventDirect {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104ce64

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, IUIEvent* a0) {
        return new CUIPanelEvent1<IUIEvent*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0xb64f80 (420 B, 3 chunks)
IUIEvent* ContextMenuEventDirect::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreateEvent1FromString<ContextMenuEventDirect, IUIEvent*>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
