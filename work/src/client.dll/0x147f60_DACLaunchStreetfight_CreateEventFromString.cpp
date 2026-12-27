// src: str "DACLaunchStreetfight" (its event registration passes this parser to client.dll:0xaf5a50); argument types from the list builder
//      client.dll:0x147ff0
#include "source2/client_dac_streetfight_id.h"
#include "source2/dac_event_arg_types.h"
#include "source2/panorama_event_arglist_types.h"
#include "source2/panorama_event_parse5.h"

namespace panorama {
// Same code as the int overload; the linker kept one copy.
bool ParseEventArg(DACStreetfightID_t* pOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd); // src: client.dll:0xaf4530
}

// guess: class shape (event descriptor with MakeEvent); name from the registered event string.
class DACLaunchStreetfight {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, DACStreetfightID_t nStreetfightID, UnderlordID_t nUnderlordID, unsigned int a2, bool a3, EDACLastGameLaunchOrigin eOrigin); // never reached from here: the enum has no text form
};

// client.dll:0x147f60 (137 B)
panorama::IUIEvent* DACLaunchStreetfight::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    return panorama::CreateEvent5FromString<DACLaunchStreetfight, DACStreetfightID_t, UnderlordID_t, unsigned int, bool, EDACLastGameLaunchOrigin>(pPanel, pchEvent, ppchEventEnd);
}
