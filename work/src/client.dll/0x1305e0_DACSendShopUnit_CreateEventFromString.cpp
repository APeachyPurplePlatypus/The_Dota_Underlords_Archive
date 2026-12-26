// src: str "DACSendShopUnit" (event type client.dll:0x10a8ba0; the event registration at client.dll:0xcf19 passes this parser);
//      RTTI .?AV?$CUIEvent2@HH@panorama@@ (built by MakeEvent)
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACSendShopUnit {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, int a1); // src: client.dll:0x1304e0
};

// client.dll:0x1305e0 (260 B)
panorama::IUIEvent* DACSendShopUnit::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent2FromString<DACSendShopUnit, int, int>(pPanel, pchEvent, ppchEventEnd);
}
