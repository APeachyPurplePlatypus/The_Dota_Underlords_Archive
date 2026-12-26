// src: str "DACPlayerAcquiredItem" (event type client.dll:0x10a8c90; the event registration at client.dll:0xeb80 passes this parser)
#include "source2/client_panorama_uievent_factories.h"
#include "source2/dac_event_arg_types.h"
#include "source2/panorama_event_parse.h"

// guess: class shape (event descriptor with MakeEvent); name from the registered event string.
class DACPlayerAcquiredItem {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int nNotificationID, PlayerSlot_t nSlot, unsigned int nItemID) {
        return CreateUIEvent_DACPlayerAcquiredItem(pTarget, nNotificationID, nSlot, nItemID);
    }
};

// client.dll:0x134890
panorama::IUIEvent* DACPlayerAcquiredItem::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    return panorama::CreateEvent3FromString<DACPlayerAcquiredItem, unsigned int, PlayerSlot_t, unsigned int>(pPanel, pchEvent, ppchEventEnd);
}
