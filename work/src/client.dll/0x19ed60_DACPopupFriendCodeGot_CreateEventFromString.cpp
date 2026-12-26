// src: str "DACPopupFriendCodeGot" (event type client.dll:0x10a90b4; the event registration at client.dll:0x16eb9 passes this parser);
//      RTTI .?AV?$CUIEvent3@_KII@panorama@@ (built by MakeEvent)
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPopupFriendCodeGot {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0, unsigned int a1, unsigned int a2); // src: client.dll:0xeebb0
};

// client.dll:0x19ed60 (288 B)
panorama::IUIEvent* DACPopupFriendCodeGot::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent3FromString<DACPopupFriendCodeGot, uint64_t, unsigned int, unsigned int>(pPanel, pchEvent, ppchEventEnd);
}
