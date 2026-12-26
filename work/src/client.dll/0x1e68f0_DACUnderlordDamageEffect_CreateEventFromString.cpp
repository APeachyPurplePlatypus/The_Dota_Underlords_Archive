// src: str "DACUnderlordDamageEffect" (event type client.dll:0x10a9350; the event registration at client.dll:0x1a8b9 passes this parser);
//      argument types from the list builder client.dll:0x1e6940
#include "../../include/source2/panorama_event_parse5.h"

// guess: class shape (event descriptor with MakeEvent); name from the registered event string.
class DACUnderlordDamageEffect {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, int a1, panorama::CPanelPtr<panorama::CPanel2D> a2, int a3); // never reached from here: a panel pointer has no text form
};

// client.dll:0x1e68f0 (72 B)
panorama::IUIEvent* DACUnderlordDamageEffect::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent4FromString<DACUnderlordDamageEffect, const char*, int, panorama::CPanelPtr<panorama::CPanel2D>, int>(pPanel, pchEvent, ppchEventEnd);
}
