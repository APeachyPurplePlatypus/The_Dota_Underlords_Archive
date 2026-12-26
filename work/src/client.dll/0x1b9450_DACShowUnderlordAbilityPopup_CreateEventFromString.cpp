// src: str "DACShowUnderlordAbilityPopup" (event type client.dll:0x10a9164; the event registration at client.dll:0x17f20 passes this parser)
#include "source2/client_panorama_uievent_factories.h"
#include "source2/dac_event_arg_types.h"
#include "source2/panorama_event_parse.h"

panorama::CUIEvent2<const char*, PlayerSlot_t>* CreateUIEvent_DACShowUnderlordAbilityPopup(panorama::IUIPanelClient* pTarget, const char* pszAbilityName, PlayerSlot_t nSlot); // src: client.dll:0x1b9340

// guess: class shape (event descriptor with MakeEvent); name from the registered event string.
class DACShowUnderlordAbilityPopup {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* pszAbilityName, PlayerSlot_t nSlot) {
        return CreateUIEvent_DACShowUnderlordAbilityPopup(pTarget, pszAbilityName, nSlot);
    }
};

// client.dll:0x1b9450
panorama::IUIEvent* DACShowUnderlordAbilityPopup::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    return panorama::CreateEvent2FromString<DACShowUnderlordAbilityPopup, const char*, PlayerSlot_t>(pPanel, pchEvent, ppchEventEnd);
}
