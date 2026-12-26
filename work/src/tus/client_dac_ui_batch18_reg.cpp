// src: RTTI .?AVCDAC_UI_Hud@@ (client.dll:0x150b87, 0x150bbb) + str "TextEntrySubmit"
//      (client.dll:0x06fd90 -> 0x104cee8; sibling 0x06fac0 -> 0x104cf08).
// Reconstructed Panorama panel event handler registrars (2 x 129 B, client.dll:0x18e390, 0x18e420).
// Built with /GL LTCG: caller passes each global CPanoramaSymbol so MSVC /GL constant-propagates
// the symbol into each registrar while keeping the unused parameter home slot for the by-value copy.
// Area game: --profile valve --toolset 14.29.30148 -- /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stdint.h>
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/panorama_event.h"

// Identity pointer adjustment helper shared across client.dll delegate makers (mov rax, rcx; ret).
extern void* GetEventDelegateTarget(void* pObj); // src: client.dll:0x074420

// Authentic event symbol globals (src: client.dll:0x06fd90, 0x06fac0).
extern panorama::CPanoramaSymbol g_Event_TextEntrySubmit; // src: client.dll:0x104cee8
extern panorama::CPanoramaSymbol g_Event_Unknown_104cf08; // src: client.dll:0x104cf08 (dyninit 0x06fac0)

struct HudMfpRaw {
    void* m_pfn;
    int32_t m_nAdj;
    int32_t m_nPad;
};

using HudPanelEventHandlerFn = bool (CDAC_UI_Hud::*)();

static inline panorama::CUtlAbstractDelegate MakeHudDelegate(CDAC_UI_Hud* pHud, const HudPanelEventHandlerFn& pfn) {
    union { HudPanelEventHandlerFn f; HudMfpRaw r; } u;
    u.f = pfn;
    void* pTarget = GetEventDelegateTarget(reinterpret_cast<char*>(pHud) + u.r.m_nAdj);
    u.f = pfn;
    return panorama::CUtlAbstractDelegate(pTarget, u.r.m_pfn);
}

#define DEFINE_HUD_EVENT_REGISTRAR(EventName) \
    void RegisterEvent_##EventName(const panorama::CPanoramaSymbol& sym, panorama::IUIPanelClient* pClient, CDAC_UI_Hud* pHud, const HudPanelEventHandlerFn& pfn) { \
        panorama::IUIEngine* pEngine = g_pUIEngine; \
        if (pEngine) { \
            pEngine->RegisterEventHandler(sym, pClient, MakeHudDelegate(pHud, pfn)); \
        } \
    }

DEFINE_HUD_EVENT_REGISTRAR(TextEntrySubmit) // src: client.dll:0x18e390
DEFINE_HUD_EVENT_REGISTRAR(Unknown_104cf08) // src: client.dll:0x18e420

// src: client.dll:0x150b87, 0x150bbb (CDAC_UI_Hud registers both panel event handlers below)
void RegisterHudPanelEvents_Batch18(panorama::IUIPanelClient* pClientA, panorama::IUIPanelClient* pClientB, CDAC_UI_Hud* pHud, const HudPanelEventHandlerFn& pfn) {
    RegisterEvent_TextEntrySubmit(g_Event_TextEntrySubmit, pClientA, pHud, pfn);
    RegisterEvent_Unknown_104cf08(g_Event_Unknown_104cf08, pClientB, pHud, pfn);
}
