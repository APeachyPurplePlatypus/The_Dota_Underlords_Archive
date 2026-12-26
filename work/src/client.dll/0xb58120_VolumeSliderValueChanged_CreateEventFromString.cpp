// src: str "VolumeSliderValueChanged" (event type client.dll:0x104cda4; the event registration stub client.dll:0x06f080 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@M@panorama@@
// panorama.lib: VolumeSliderValueChanged(float) event, CreateEventFromString (client.dll:0xb58120, 440 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class VolumeSliderValueChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104cda4

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, float a0) {
        return new CUIEvent1<float>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0xb58120 (440 B)
IUIEvent* VolumeSliderValueChanged::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreateEvent1FromString<VolumeSliderValueChanged, float>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
