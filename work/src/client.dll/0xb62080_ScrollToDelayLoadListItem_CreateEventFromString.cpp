// src: str "ScrollToDelayLoadListItem" (event type client.dll:0x104ce20; registered in client.dll:0x06f610);
//      RTTI .?AV?$CUIPanelEvent3@HW4ScrollBehavior_t@panorama@@_N@panorama@@; calls out-of-line MakeEvent client.dll:0x0f29e0.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

// Note: panorama_types.h forward-declares panorama::ScrollBehavior_t as `: int`, whereas client.dll:0xb62080
// and client.dll:0x0f29e0 pass it as a 1-byte enum (movzx r8d, byte ptr [rsp+0x58]).
enum EScrollBehavior : uint8_t; // src: client.dll:0xb62080 / client.dll:0x0f29e0 (1-byte ScrollBehavior_t)

namespace panorama {
bool ParseEventArg(EScrollBehavior* pOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd); // src: client.dll:0xaf4a20
}

// src: event registration "ScrollToDelayLoadListItem" (client.dll:0x06f610)
class ScrollToDelayLoadListItem {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104ce20

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int nIndex, EScrollBehavior eBehavior, bool bInstant); // src: client.dll:0x0f29e0
};

// client.dll:0xb62080 (288 B)
panorama::IUIEvent* ScrollToDelayLoadListItem::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreatePanelEvent3FromString<ScrollToDelayLoadListItem, int, EScrollBehavior, bool>(pPanel, pchEvent, ppchEventEnd);
}
