// src: str "DACShowUnderlordAbilityTooltip" (event type client.dll:0x10a95ac; the event registration at client.dll:0x1dde0 passes this parser)
#include "source2/client_panorama_uievent_factories.h"
#include "source2/dac_event_arg_types.h"
#include "source2/panorama_event_parse.h"

panorama::CUIPanelEvent2<const char*, PlayerSlot_t>* CreateUIEvent_DACShowUnderlordAbilityTooltip(panorama::IUIPanelClient* pTarget, const char* pszAbilityName, PlayerSlot_t nSlot); // src: client.dll:0x13bbb0

// guess: class shape (event descriptor with MakeEvent); name from the registered event string.
class DACShowUnderlordAbilityTooltip {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* pszAbilityName, PlayerSlot_t nSlot) {
        return CreateUIEvent_DACShowUnderlordAbilityTooltip(pTarget, pszAbilityName, nSlot);
    }
};

// client.dll:0x20f9c0
panorama::IUIEvent* DACShowUnderlordAbilityTooltip::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    return panorama::CreatePanelEvent2FromString<DACShowUnderlordAbilityTooltip, const char*, PlayerSlot_t>(pPanel, pchEvent, ppchEventEnd);
}
