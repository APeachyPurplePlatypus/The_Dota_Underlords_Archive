// src: str "DACTutorialShowInstruction" (event type client.dll:0x10a8dac; the event registration stub passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@PEBDM@panorama@@
// DACTutorialShowInstruction(string, float) event: CreateEventFromString (client.dll:0x18e8c0).
// One parser per TU (a second caller keeps ParseEventEnd out of line).
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACTutorialShowInstruction {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8dac

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, float a1)
    {
        return new panorama::CUIEvent2<const char*, float>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event.
template panorama::IUIEvent* panorama::CreateEvent2FromString<DACTutorialShowInstruction, const char*, float>(panorama::IUIPanel*, const char*, const char**);
