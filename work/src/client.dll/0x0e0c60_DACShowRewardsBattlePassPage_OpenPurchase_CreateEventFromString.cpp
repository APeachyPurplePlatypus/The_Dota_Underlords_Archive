// src: str "DACShowRewardsBattlePassPage_OpenPurchase" (event type client.dll:0x10a8860; the event registration stub client.dll:0x008ff0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@_N@panorama@@
// DACShowRewardsBattlePassPage_OpenPurchase(bool) event, CreateEventFromString (client.dll:0xe0c60, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowRewardsBattlePassPage_OpenPurchase {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8860

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0); // src: client.dll:0xa0800 (out of line)
};

// client.dll:0xe0c60 (224 B)
panorama::IUIEvent* DACShowRewardsBattlePassPage_OpenPurchase::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACShowRewardsBattlePassPage_OpenPurchase, bool>(pPanel, pchEvent, ppchEventEnd);
}
