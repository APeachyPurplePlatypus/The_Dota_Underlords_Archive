// src: str "DragScrollEnd", "DragScrollMouseMove" (panorama.lib registered event strings; event types client.dll:0x104c3a0,
//      0x104c39c); RTTI .?AV?$CUIPanelEvent4@HHMM@panorama@@, .?AV?$CUIPanelEvent4@HHHH@panorama@@
// panorama.lib: the two drag-scroll panel events' CreateEventFromString (client.dll:0xb211d0, 438 B; 0xb21390, 422 B).
// Both parsers are functions of their event class that forward to the header template (the form of the panorama.lib
// one-argument parsers): the cursor is then a by-value copy in a local, and with the two parsers in one translation
// unit, as shipped (adjacent functions), the shared ParseEventEnd stays out of line (client.dll:0x8e3e0).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DragScrollEnd {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c3a0

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int a0, int a1, float a2, float a3) {
        return new CUIPanelEvent4<int, int, float, float>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2, a3);
    }
};

// client.dll:0xb211d0 (438 B)
IUIEvent* DragScrollEnd::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreatePanelEvent4FromString<DragScrollEnd, int, int, float, float>(pPanel, pchEvent, ppchEventEnd);
}

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DragScrollMouseMove {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c39c

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int a0, int a1, int a2, int a3) {
        return new CUIPanelEvent4<int, int, int, int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2, a3);
    }
};

// client.dll:0xb21390 (422 B)
IUIEvent* DragScrollMouseMove::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreatePanelEvent4FromString<DragScrollMouseMove, int, int, int, int>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
