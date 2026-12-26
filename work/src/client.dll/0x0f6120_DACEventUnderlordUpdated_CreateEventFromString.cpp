// src: str "DACEventUnderlordUpdated" (event type client.dll:0x10a8afc; the event registration at client.dll:0xa930 passes this parser)
#include "source2/client_panorama_uievent_factories_ext.h"
#include "source2/dac_event_arg_types.h"
#include "source2/panorama_event_parse.h"

// guess: class shape (event descriptor with MakeEvent); name from the registered event string.
class DACEventUnderlordUpdated {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, UnderlordID_t nOldID, UnderlordID_t nNewID) {
        return CreateUIEvent_DACEventUnderlordUpdated(pTarget, nOldID, nNewID);
    }
};

// client.dll:0x0f6120
panorama::IUIEvent* DACEventUnderlordUpdated::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    return panorama::CreateEvent2FromString<DACEventUnderlordUpdated, UnderlordID_t, UnderlordID_t>(pPanel, pchEvent, ppchEventEnd);
}
