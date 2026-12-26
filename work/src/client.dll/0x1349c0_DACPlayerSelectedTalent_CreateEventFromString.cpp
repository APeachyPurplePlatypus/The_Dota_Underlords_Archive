// src: str "DACPlayerSelectedTalent" (event type client.dll:0x10a8c94; the event registration at client.dll:0xec29 passes this parser);
//      argument types from the list builder client.dll:0x134a10 and RTTI .?AV?$CUIEvent3@IVPlayerSlot_t@@Vitem_definition_index_t@@@panorama@@
#include "../../include/source2/client_panorama_uievent_factories_ext.h"
#include "../../include/source2/dac_event_arg_types.h"
#include "../../include/source2/panorama_event_parse5.h"

// guess: class shape (event descriptor with MakeEvent); name from the registered event string.
class DACPlayerSelectedTalent {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, PlayerSlot_t a1, item_definition_index_t a2); // never reached from here: an item_definition_index_t has no text form
};

// client.dll:0x1349c0 (75 B)
panorama::IUIEvent* DACPlayerSelectedTalent::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent3FromString<DACPlayerSelectedTalent, unsigned int, PlayerSlot_t, item_definition_index_t>(pPanel, pchEvent, ppchEventEnd);
}
