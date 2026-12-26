// src: str "DACPopupFriendCodeChecked" (event type client.dll:0x10a90bc; the event registration at client.dll:0x16f89 passes this parser);
//      RTTI .?AV?$CUIEvent2@_KI@panorama@@ (built by MakeEvent)
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPopupFriendCodeChecked {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0, unsigned int a1); // src: client.dll:0xeedc0
};

// client.dll:0x19ef80 (264 B)
panorama::IUIEvent* DACPopupFriendCodeChecked::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent2FromString<DACPopupFriendCodeChecked, uint64_t, unsigned int>(pPanel, pchEvent, ppchEventEnd);
}
