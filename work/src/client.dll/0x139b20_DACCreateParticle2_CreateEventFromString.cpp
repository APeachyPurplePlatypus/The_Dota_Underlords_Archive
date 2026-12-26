// src: str "DACCreateParticle2" (event type client.dll:0x10a8d48; the event registration at client.dll:0x1009b passes this parser);
//      argument types from the list builder client.dll:0x139b70
#include "../../include/source2/panorama_event_parse5.h"

// guess: class shape (event descriptor with MakeEvent); name from the registered event string.
class DACCreateParticle2 {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1, panorama::CPanelPtr<panorama::CPanel2D> a2, const char* a3); // never reached from here: a panel pointer has no text form
};

// client.dll:0x139b20 (72 B)
panorama::IUIEvent* DACCreateParticle2::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent4FromString<DACCreateParticle2, const char*, const char*, panorama::CPanelPtr<panorama::CPanel2D>, const char*>(pPanel, pchEvent, ppchEventEnd);
}
