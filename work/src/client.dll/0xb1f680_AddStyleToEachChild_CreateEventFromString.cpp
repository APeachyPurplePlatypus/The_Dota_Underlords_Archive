// src: str "AddStyleToEachChild" (client.dll:0x065d10 registers the event type 0x104c0f4 with this parser);
//      RTTI .?AV?$CUIPanelEvent1@PEBD@panorama@@
// panorama.lib: AddStyleToEachChild(string) panel event, CreateEventFromString (client.dll:0xb1f680).
// The registered parser is a function of the event class that forwards to the header template: the cursor
// parameter is then a by-value copy (`mov [rsp+0x48],rdx` after the prologue, failure return duplicated), the
// shape of every panorama.lib one-string parser; the explicit template instantiation the game-range parsers use
// is 8 bytes longer here. One parser per TU (a second caller keeps ParseEventEnd out of line).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class AddStyleToEachChild {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c0f4

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0) {
        return new CUIPanelEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0xb1f680 (420 B, 3 chunks)
IUIEvent* AddStyleToEachChild::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreateEvent1FromString<AddStyleToEachChild, const char*>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
