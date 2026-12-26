// src: str "ScrollPanelIntoView" (event type client.dll:0x104c104; registered in client.dll:0x068da0);
//      RTTI .?AV?$CUIPanelEvent2@W4ScrollBehavior_t@panorama@@_N@panorama@@.
// panorama.lib: ScrollPanelIntoView(ScrollBehavior_t, bool) panel event, CreateEventFromString (client.dll:0xb27aa0, 424 B chained).
#define SOURCE2_NO_GLOBAL_NEW
// Work around stale `enum ScrollBehavior_t : int;` forward-decl in shared panorama_types.h (shipped binary uses 1-byte underlying type).
#define ScrollBehavior_t _PanoramaHeaderScrollBehavior_t
#include "../../include/source2/panorama_event_parse.h"
#undef ScrollBehavior_t

namespace panorama {

enum ScrollBehavior_t : uint8_t; // src: client.dll:0xb27aa0 / RTTI .?AV?$CUIPanelEvent2@W4ScrollBehavior_t@panorama@@_N@panorama@@

bool ParseEventArg(ScrollBehavior_t* pOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd); // src: client.dll:0xaf4a20

// src: event registration "ScrollPanelIntoView" (client.dll:0x068da0)
class ScrollPanelIntoView {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c104

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, ScrollBehavior_t eBehavior, bool bImmediate) {
        return new CUIPanelEvent2<ScrollBehavior_t, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, eBehavior, bImmediate);
    }
};

// client.dll:0xb27aa0 (chained: 0xb27aa0..0xb27b38 + 0xb27b38..0xb27c28 + 0xb27c28..0xb27c48)
IUIEvent* ScrollPanelIntoView::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreatePanelEvent2FromString<ScrollPanelIntoView, ScrollBehavior_t, bool>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
