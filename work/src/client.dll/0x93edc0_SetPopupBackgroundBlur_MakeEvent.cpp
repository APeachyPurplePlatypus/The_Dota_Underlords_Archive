// src: str "SetPopupBackgroundBlur" (event type client.dll:0x10c9c00); RTTI .?AV?$CUIEvent1@_N@panorama@@
// SetPopupBackgroundBlur(bool) event: the out-of-line event factory (client.dll:0x93edc0, 247 B) that the
// event's CreateEventFromString (client.dll:0x93eec0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"
#include "../../include/source2/client_ui_popup_blur_event.h"

// client.dll:0x93edc0 (247 B)
panorama::IUIEvent* SetPopupBackgroundBlur::MakeEvent(panorama::IUIPanelClient* pTarget, bool hasBlur)
{
    return new panorama::CUIEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, hasBlur);
}
