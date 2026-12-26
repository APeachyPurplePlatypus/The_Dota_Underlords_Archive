// src: str "DACSetShopSlotEnabled" (event type client.dll:0x10a94fc; the event registration stub client.dll:0x01d0f0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@H_N@panorama@@
// DACSetShopSlotEnabled(int, bool) event, CreateEventFromString (client.dll:0x224e70, 488 B).
// One parser per TU (a second caller keeps ParseEventEnd out of line).

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACSetShopSlotEnabled {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a94fc

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, bool a1) {
        return new panorama::CUIEvent2<int, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (client.dll:0x224e70, 488 B): the header template, instantiated for this event.
template panorama::IUIEvent* panorama::CreateEvent2FromString<DACSetShopSlotEnabled, int, bool>(panorama::IUIPanel*, const char*, const char**);
