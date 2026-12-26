// src: str "DACItemSlotForceSelectItem" (event type client.dll:0x10a8de4; the event registration stub client.dll:0x0117d0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACItemSlotForceSelectItem(int) event, CreateEventFromString (client.dll:0x162a40, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACItemSlotForceSelectItem {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8de4

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x162940 (out of line)
};

// client.dll:0x162a40 (224 B)
panorama::IUIEvent* DACItemSlotForceSelectItem::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACItemSlotForceSelectItem, int>(pPanel, pchEvent, ppchEventEnd);
}
