// src: str "SetPopupBackgroundBlur" (event type client.dll:0x10c9c00; the event registration stub client.dll:0x060960 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@_N@panorama@@
// SetPopupBackgroundBlur(bool) event, CreateEventFromString (client.dll:0x93eec0, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"
#include "../../include/source2/client_ui_popup_blur_event.h"

// client.dll:0x93eec0 (224 B)
panorama::IUIEvent* SetPopupBackgroundBlur::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<SetPopupBackgroundBlur, bool>(pPanel, pchEvent, ppchEventEnd);
}
