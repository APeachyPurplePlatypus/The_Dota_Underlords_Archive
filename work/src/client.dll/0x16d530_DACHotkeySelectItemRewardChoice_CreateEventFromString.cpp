// src: str "DACHotkeySelectItemRewardChoice" (event type client.dll:0x10a8e30; the event registration stub client.dll:0x011fd0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACHotkeySelectItemRewardChoice(int) event, CreateEventFromString (client.dll:0x16d530, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACHotkeySelectItemRewardChoice {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8e30

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x16d430 (out of line)
};

// client.dll:0x16d530 (224 B)
panorama::IUIEvent* DACHotkeySelectItemRewardChoice::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACHotkeySelectItemRewardChoice, int>(pPanel, pchEvent, ppchEventEnd);
}
